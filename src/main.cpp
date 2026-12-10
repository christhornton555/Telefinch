// Telefinch combined weather MVP candidate. Hardware configuration follows Seeed's
// E1001 Arduino cookbook: https://wiki.seeedstudio.com/reterminal_e10xx_with_arduino/
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <BLEDevice.h>
#include <BLEScan.h>
#include <freertos/FreeRTOS.h>
#include <freertos/queue.h>
#include <string.h>
#include "ruuvi_decode.h"
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <esp_ota_ops.h>

#if __has_include("secrets.h")
#include "secrets.h"
#endif
#ifndef TELEFINCH_ALMANAC_PREVIEW
#define TELEFINCH_ALMANAC_PREVIEW 0
#endif
#if TELEFINCH_ALMANAC_PREVIEW == 1
#if !__has_include("almanac_preview.local.h")
#error "Preview enabled but include/almanac_preview.local.h is missing"
#endif
#include "almanac_preview.local.h"
#endif
#if TELEFINCH_ALMANAC_PREVIEW == 2 || TELEFINCH_ALMANAC_PREVIEW == 3
#if TELEFINCH_ALMANAC_PREVIEW == 3
#if !__has_include("almanac_v2.local.h")
#error "Revised almanac needs include/almanac_v2.local.h"
#endif
#include "almanac_battery.h"
#else
#if !__has_include("almanac_live.local.h")
#error "Live almanac needs include/almanac_live.local.h"
#endif
#endif
#include "almanac_live.h"
#if TELEFINCH_ALMANAC_PREVIEW == 3
#if !__has_include("almanac_moon.local.h")
#error "Save include/almanac_moon.local.h before building revised almanac"
#endif
#include "almanac_moon.h"
#include "almanac_forecast.h"
#endif
#ifndef TELEFINCH_LATITUDE
#error "Set TELEFINCH_LATITUDE in secrets.h"
#endif
#ifndef TELEFINCH_LONGITUDE
#error "Set TELEFINCH_LONGITUDE in secrets.h"
#endif
#ifndef TELEFINCH_TIMEZONE
#define TELEFINCH_TIMEZONE "GMT0BST,M3.5.0/1,M10.5.0/2"
#endif
#endif
#if TELEFINCH_ALMANAC_PREVIEW != 0 && TELEFINCH_ALMANAC_PREVIEW != 1 && TELEFINCH_ALMANAC_PREVIEW != 2 && TELEFINCH_ALMANAC_PREVIEW != 3
#error "Invalid almanac mode"
#endif
#if TELEFINCH_ALMANAC_PREVIEW
#include "almanac_gray4.h"
#endif

#ifndef TELEFINCH_OTA_ENABLED
#define TELEFINCH_OTA_ENABLED 0
#endif

#if TELEFINCH_OTA_ENABLED
static_assert(sizeof(TELEFINCH_WIFI_SSID) > 1, "Set your Wi-Fi SSID");
static_assert(sizeof(TELEFINCH_OTA_PASSWORD) >= 21, "Use an OTA password of at least 20 characters");
static bool otaRequested = false;
static bool otaReady = false;

static void startNetwork() {
    const esp_partition_t* running = esp_ota_get_running_partition();
    const esp_partition_t* next = esp_ota_get_next_update_partition(nullptr);
    if (running) Serial0.printf("[Telefinch] Running partition: %s\n", running->label);
    if (!next || next == running) {
        Serial0.println("[Telefinch] No alternate OTA partition; staying offline");
        return;
    }
    Serial0.printf("[Telefinch] Next OTA partition: %s (%lu bytes)\n",
                   next->label, (unsigned long)next->size);
    ArduinoOTA.setHostname("telefinch");
    ArduinoOTA.setPort(3232);
    ArduinoOTA.setMdnsEnabled(false);
    ArduinoOTA.setPassword(TELEFINCH_OTA_PASSWORD);
    ArduinoOTA.onStart([]() { Serial0.println("[Telefinch] OTA started"); });
    ArduinoOTA.onEnd([]() { Serial0.println("[Telefinch] OTA complete; rebooting"); });
    ArduinoOTA.onError([](ota_error_t error) {
        Serial0.printf("[Telefinch] OTA error: %u\n", (unsigned)error);
    });
    WiFi.mode(WIFI_STA);
    WiFi.setAutoReconnect(true);
    WiFi.begin(TELEFINCH_WIFI_SSID, TELEFINCH_WIFI_PASSWORD);
    const unsigned long started = millis();
    while (WiFi.status() != WL_CONNECTED && millis() - started < 15000UL) {
        delay(100);
    }
    if (WiFi.status() != WL_CONNECTED) {
        WiFi.disconnect(true);
        WiFi.mode(WIFI_OFF);
        Serial0.println("[Telefinch] Wi-Fi timeout; staying offline until restart");
        return;
    }
    otaRequested = true;
}

static void serviceOTA() {
    if (!otaRequested) return;
    if (WiFi.status() != WL_CONNECTED) {
        if (otaReady) {
            ArduinoOTA.end();
            otaReady = false;
            Serial0.println("[Telefinch] Wi-Fi lost; OTA stopped");
        }
        return;
    }
    if (!otaReady) {
        ArduinoOTA.begin();
        otaReady = true;
        Serial0.print("[Telefinch] OTA listening requested at ");
        Serial0.print(WiFi.localIP());
        Serial0.println(":3232");
    }
    ArduinoOTA.handle();
}
#endif

#include <GxEPD2_BW.h>
#include <Fonts/FreeSansBold24pt7b.h>
#include <Fonts/FreeSans12pt7b.h>

SPIClass epdSPI(HSPI);
GxEPD2_BW<GxEPD2_750_GDEY075T7, 160> display(
    GxEPD2_750_GDEY075T7(10, 11, 12, 13));

// E1001 onboard SHT4x: Seeed peripheral cookbook, Sensirion SHT4x protocol.
// https://wiki.seeedstudio.com/reterminal_e10xx_with_arduino_peripherals/
// High-precision measurement (0xFD), two big-endian words with CRC-8.
static constexpr uint8_t SHT_ADDRESS = 0x44;
static constexpr unsigned long REFRESH_MS = TELEFINCH_ALMANAC_PREVIEW >= 2 ? 600000UL : 60000UL;
static bool busReady = false;
static unsigned long lastSample = 0;
static unsigned long sampleNumber = 0;

struct IndoorReading {
    float temperature = 0;
    float humidity = 0;
    const char* error = nullptr;
};

static uint8_t shtCrc(uint8_t a, uint8_t b) {
    uint8_t crc = 0xff;
    const uint8_t bytes[] = {a, b};
    for (uint8_t value : bytes) {
        crc ^= value;
        for (int i = 0; i < 8; ++i) {
            crc = (crc & 0x80) ? uint8_t((crc << 1) ^ 0x31) : uint8_t(crc << 1);
        }
    }
    return crc;
}

static IndoorReading readIndoor() {
    IndoorReading reading;
    if (!busReady) {
        busReady = Wire.begin(19, 20, 100000);
        Wire.setTimeOut(50);
    }
    if (!busReady) {
        reading.error = "I2C initialisation failed";
        return reading;
    }
    Wire.beginTransmission(SHT_ADDRESS);
    Wire.write(uint8_t(0xFD));
    if (Wire.endTransmission() != 0) {
        reading.error = "SHT4x command failed";
        return reading;
    }
    delay(10);
    if (Wire.requestFrom(SHT_ADDRESS, size_t(6)) != 6) {
        while (Wire.available()) Wire.read();
        reading.error = "SHT4x short response";
        return reading;
    }
    uint8_t data[6];
    for (uint8_t& value : data) value = uint8_t(Wire.read());
    if (shtCrc(data[0], data[1]) != data[2] ||
        shtCrc(data[3], data[4]) != data[5]) {
        reading.error = "SHT4x CRC failed";
        return reading;
    }
    const uint16_t t = (uint16_t(data[0]) << 8) | data[1];
    const uint16_t rh = (uint16_t(data[3]) << 8) | data[4];
    reading.temperature = -45.0f + 175.0f * t / 65535.0f;
    reading.humidity = constrain(-6.0f + 125.0f * rh / 65535.0f, 0.0f, 100.0f);
    return reading;
}

// Passive, time-bounded BLE scans. No pairing, network or cloud required.
#ifndef TELEFINCH_RUUVI_MAC
#define TELEFINCH_RUUVI_MAC ""
#endif
static uint8_t targetMac[6];
static QueueHandle_t outdoorQueue = nullptr;
static BLEScan* scanner = nullptr;
static bool ruuviConfigured = false;
static bool ruuviSeen = false;
static RuuviReading outdoor{};
static unsigned long lastScan = 0;
static constexpr unsigned long STALE_MS = 180000UL;

static int hexDigit(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

static bool parseTarget() {
    const char* mac = TELEFINCH_RUUVI_MAC;
    if (strlen(mac) != 17) return false;
    for (int i = 0; i < 6; ++i) {
        int hi = hexDigit(mac[3*i]);
        int lo = hexDigit(mac[3*i+1]);
        if (hi < 0 || lo < 0 || (i < 5 && mac[3*i+2] != ':')) return false;
        targetMac[i] = uint8_t((hi << 4) | lo);
    }
    return true;
}

class RuuviCallbacks : public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice device) override {
        if (!device.haveManufacturerData()) return;
        const String data = device.getManufacturerData();
        RuuviReading reading{};
        if (!decodeRuuvi(reinterpret_cast<const uint8_t*>(data.c_str()),
                         data.length(), targetMac, reading)) return;
        reading.receivedMs = millis();
        // Callback runs in BLE task; queue copies the complete sample safely.
        xQueueOverwrite(outdoorQueue, &reading);
    }
};
static RuuviCallbacks ruuviCallbacks;

static void startRuuvi() {
    ruuviConfigured = parseTarget();
    if (!ruuviConfigured) {
        Serial0.println("[Telefinch] Ruuvi MAC missing or invalid");
        return;
    }
    outdoorQueue = xQueueCreate(1, sizeof(RuuviReading));
    if (!outdoorQueue) {
        Serial0.println("[Telefinch] BLE queue allocation failed");
        return;
    }
    BLEDevice::init("");
    scanner = BLEDevice::getScan();
    if (!scanner) return;
    scanner->setActiveScan(false);
    scanner->setAdvertisedDeviceCallbacks(&ruuviCallbacks, false);
    scanner->setInterval(100);
    scanner->setWindow(50);
    lastScan = millis() - 10000UL;
}

static void serviceRuuvi() {
    if (!scanner) return;
    RuuviReading reading{};
    if (xQueueReceive(outdoorQueue, &reading, 0) == pdTRUE) {
        outdoor = reading;
        ruuviSeen = true;
    }
    if (millis() - lastScan >= 10000UL && !scanner->isScanning()) {
        lastScan = millis();
        // Three-argument overload is asynchronous; clears prior scan results.
        if (!scanner->start(5, nullptr, false)) {
            Serial0.println("[Telefinch] BLE scan start failed");
        }
    }
}

#if TELEFINCH_ALMANAC_PREVIEW == 3
static int batteryStage=-1;
static int renderedBatteryStage=-2;
static unsigned long lastBatteryCheck=0;
static constexpr unsigned long BATTERY_CHECK_MS=15000UL;
static void checkBattery() {
    lastBatteryCheck=millis();
    const int mv=almanac_battery::readMillivolts();
    const int pct=almanac_battery::percentage(mv);
    // Keep extinguished state through minor voltage rebound; recover at >=5%.
    if(batteryStage!=5||pct>=5) batteryStage=almanac_battery::stage(pct);
    Serial0.printf("[Telefinch] Battery %d mV, estimated %d%%, candle %d\n",mv,pct,batteryStage);
}
#endif

static void sampleAndDraw() {
    ++sampleNumber;
    const IndoorReading reading = readIndoor();
    const esp_partition_t* running = esp_ota_get_running_partition();
    if (reading.error) {
        Serial0.printf("[Telefinch] Indoor sample %lu: %s\n", sampleNumber, reading.error);
    } else {
        Serial0.printf("[Telefinch] Indoor sample %lu: %.2f C, %.2f %% RH\n",
                       sampleNumber, reading.temperature, reading.humidity);
    }
    const unsigned long age = ruuviSeen ? (millis() - outdoor.receivedMs) : 0;
    const bool fresh = ruuviSeen && age < STALE_MS;
    if (fresh) {
        Serial0.printf("[Telefinch] Ruuvi: %.2f C, %.2f %% RH, %.2f hPa\n",
                       outdoor.temperature, outdoor.humidity, outdoor.pressureHpa);
    }
#if TELEFINCH_ALMANAC_PREVIEW >= 2
    if(!almanac_live::beginFrame()) {
        Serial0.println("[Telefinch] Almanac PSRAM allocation failed");
        return;
    }
    char value[32],rise[6],set[6];
#if TELEFINCH_ALMANAC_PREVIEW == 3
    snprintf(value,sizeof(value),reading.error?"--":"%.1f ~C",reading.temperature);
    almanac_live::field(value,118,179,225,213);
    snprintf(value,sizeof(value),reading.error?"--":"%.1f %% RH",reading.humidity);
    almanac_live::field(value,123,236,230,266);
    snprintf(value,sizeof(value),fresh?"%.1f ~C":"--",outdoor.temperature);
    almanac_live::field(value,470,180,593,214);
    snprintf(value,sizeof(value),fresh?"%.1f %% RH":"--",outdoor.humidity);
    almanac_live::field(value,469,237,595,267);
    snprintf(value,sizeof(value),fresh?"%.1f":"--",outdoor.pressureHpa);
    almanac_live::field(value,294,240,382,264);
    if(fresh) almanac_live::smoothPointer(outdoor.pressureHpa);
    const time_t now=time(nullptr);
    almanac_live::dateFields(now);
    almanac_live::solarTimes(now,TELEFINCH_LATITUDE,TELEFINCH_LONGITUDE,rise,set);
    char rise12[10],set12[10];
    almanac_live::clock12(rise,rise12);
    almanac_live::clock12(set,set12);
    almanac_live::field(rise12,210,310,317,333);
    almanac_live::field(set12,348,310,465,333);
    almanac_live::candle(batteryStage);
    almanac_moon::draw(now);
    almanac_forecast::draw(lastSample);
#else
    snprintf(value,sizeof(value),reading.error?"--":"%.1f ~C",reading.temperature);
    almanac_live::field(value,128,177,230,205);
    snprintf(value,sizeof(value),reading.error?"--":"%.1f %% RH",reading.humidity);
    almanac_live::field(value,130,232,232,258);
    snprintf(value,sizeof(value),fresh?"%.1f ~C":"--",outdoor.temperature);
    almanac_live::field(value,456,177,588,206);
    snprintf(value,sizeof(value),fresh?"%.1f %% RH":"--",outdoor.humidity);
    almanac_live::field(value,456,232,588,258);
    snprintf(value,sizeof(value),fresh?"%.1f":"--",outdoor.pressureHpa);
    almanac_live::field(value,298,236,378,258);
    if(fresh) almanac_live::pointer(outdoor.pressureHpa);
    almanac_live::solarTimes(time(nullptr),TELEFINCH_LATITUDE,TELEFINCH_LONGITUDE,rise,set);
    almanac_live::field(rise,217,304,306,327);
    almanac_live::field(set,358,304,445,327);
#endif
    Serial0.printf("[Telefinch] Almanac sample %lu, sunrise %s, sunset %s\n",sampleNumber,rise,set);
    almanac_gray4::Panel panel(epdSPI);
    const bool drawn=panel.show(almanac_live::frame,almanac_live::frame+almanac_live::planeSize);
#if TELEFINCH_ALMANAC_PREVIEW == 3
    if(drawn) renderedBatteryStage=batteryStage;
#endif
    (void)drawn;
#else
    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        display.setTextColor(GxEPD_BLACK);
        display.drawRect(24, 24, 752, 432, GxEPD_BLACK);
        display.setFont(&FreeSansBold24pt7b);
        display.setCursor(60, 90);
        display.print("Telefinch");
        display.drawFastHLine(60, 112, 680, GxEPD_BLACK);
        display.drawFastVLine(400, 130, 220, GxEPD_BLACK);
        display.setFont(&FreeSans12pt7b);
        display.setCursor(60, 155);
        display.print("Indoor / SHT4x");
        display.setCursor(430, 155);
        display.print("Outdoor / Ruuvi");
        display.setFont(&FreeSansBold24pt7b);
        if (!reading.error) {
            display.setCursor(60, 220);
            display.print(reading.temperature, 1);
            display.print(" C");
            display.setCursor(60, 280);
            display.print(reading.humidity, 1);
            display.print(" %");
        } else {
            display.setFont(&FreeSans12pt7b);
            display.setCursor(60, 220);
            display.print("Sensor unavailable");
        }
        if (fresh) {
            display.setFont(&FreeSansBold24pt7b);
            display.setCursor(430, 220);
            display.print(outdoor.temperature, 1);
            display.print(" C");
            display.setCursor(430, 280);
            display.print(outdoor.humidity, 1);
            display.print(" %");
            display.setFont(&FreeSans12pt7b);
            display.setCursor(430, 322);
            display.print(outdoor.pressureHpa, 1);
            display.print(" hPa (local)");
        } else {
            display.setFont(&FreeSans12pt7b);
            display.setCursor(430, 220);
            display.print(!ruuviConfigured ? "Set Ruuvi MAC" :
                          !scanner ? "BLE unavailable" :
                          ruuviSeen ? "Reading stale" : "Waiting for Ruuvi");
        }
        display.setFont(&FreeSans12pt7b);
        display.drawFastHLine(60, 350, 680, GxEPD_BLACK);
        display.setCursor(60, 385);
        display.print("Sample ");
        display.print(sampleNumber);
        display.print(" / 60 s / ");
        display.print(running ? running->label : "unknown slot");
        if (ruuviSeen) {
            display.print(" / BLE age ");
            display.print(age / 1000UL);
            display.print("s");
        }
        display.setCursor(60, 425);
#if TELEFINCH_OTA_ENABLED
        display.print("OTA configured");
        if (WiFi.status() == WL_CONNECTED) {
            display.print(" / ");
            display.print(WiFi.localIP());
        }
#else
        display.print("Offline build");
#endif
    } while (display.nextPage());
    // Keep the controller available for the next refresh; turn off panel power.
    display.powerOff();
    Serial0.println("[Telefinch] Display drawing completed");
#endif
}

void setup() {
    Serial0.begin(115200, SERIAL_8N1, 44, 43);
    delay(500);
    Serial0.println("[Telefinch] Initialising E1001");
#if TELEFINCH_ALMANAC_PREVIEW == 1
#if TELEFINCH_OTA_ENABLED
    startNetwork();
    serviceOTA();
#else
    Serial0.println("[Telefinch] OTA disabled; offline build");
#endif
    Serial0.println("[Telefinch] Static almanac preview");
    almanac_gray4::Panel panel(epdSPI);
    panel.show(almanacDtm1,almanacDtm2);
    return;
#endif
#if TELEFINCH_ALMANAC_PREVIEW == 0
    pinMode(12, OUTPUT);
    pinMode(11, OUTPUT);
    pinMode(10, OUTPUT);
    epdSPI.begin(7, -1, 9, -1);
    display.epd2.selectSPI(epdSPI, SPISettings(2000000, MSBFIRST, SPI_MODE0));
    display.init(0);
    display.setRotation(0);
#endif
#if TELEFINCH_OTA_ENABLED
    startNetwork();
    serviceOTA();
#else
    Serial0.println("[Telefinch] OTA disabled; offline build");
#endif
    startRuuvi();
    serviceRuuvi();
#if TELEFINCH_ALMANAC_PREVIEW >= 2
#if TELEFINCH_ALMANAC_PREVIEW == 3
    Serial0.println("[Telefinch] Revised almanac mode");
#else
    Serial0.println("[Telefinch] Live almanac mode");
#endif
    setenv("TZ",TELEFINCH_TIMEZONE,1);
    tzset();
#if TELEFINCH_OTA_ENABLED
    if(WiFi.status()==WL_CONNECTED)
        configTzTime(TELEFINCH_TIMEZONE,"pool.ntp.org");
#endif
    // Bounded first sample acquisition; keep OTA and BLE serviced.
    const unsigned long waitStart=millis();
    while(millis()-waitStart<(TELEFINCH_ALMANAC_PREVIEW==3?20000UL:10000UL) && (!ruuviSeen || time(nullptr)<1704067200LL)) {
#if TELEFINCH_OTA_ENABLED
        serviceOTA();
#endif
        serviceRuuvi();
        delay(20);
    }
#endif
#if TELEFINCH_ALMANAC_PREVIEW == 3
    checkBattery();
#endif
    lastSample = millis();
    sampleAndDraw();
}

void loop() {
#if TELEFINCH_OTA_ENABLED
    serviceOTA();
#endif
#if TELEFINCH_ALMANAC_PREVIEW != 1
    serviceRuuvi();
#if TELEFINCH_ALMANAC_PREVIEW == 3
    if(millis()-lastBatteryCheck>=BATTERY_CHECK_MS) checkBattery();
    const bool critical=batteryStage==5;
    const bool criticalTransition=(critical&&renderedBatteryStage!=5)||
        (!critical&&batteryStage>=0&&renderedBatteryStage==5);
    if ((criticalTransition&&millis()-lastSample>=30000UL)||
        (!critical&&renderedBatteryStage!=5&&millis()-lastSample>=REFRESH_MS)) {
#else
    if (millis() - lastSample >= REFRESH_MS) {
#endif
        lastSample = millis();
        sampleAndDraw();
    }
#endif
    static unsigned long lastAlive = millis();
    if (millis() - lastAlive >= 5000UL) {
        lastAlive = millis();
        Serial0.println("[Telefinch] Alive");
    }
    delay(10);
}
