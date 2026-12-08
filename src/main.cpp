// Telefinch indoor sensor smoke test. Hardware configuration follows Seeed's
// E1001 Arduino cookbook: https://wiki.seeedstudio.com/reterminal_e10xx_with_arduino/
#include <Arduino.h>
#include <SPI.h>
#include <Wire.h>
#include <WiFi.h>
#include <ArduinoOTA.h>
#include <esp_ota_ops.h>

#if __has_include("secrets.h")
#include "secrets.h"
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
static constexpr unsigned long REFRESH_MS = 60000UL;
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
    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        display.setTextColor(GxEPD_BLACK);
        display.drawRect(24, 24, 752, 432, GxEPD_BLACK);
        display.setFont(&FreeSansBold24pt7b);
        display.setCursor(60, 105);
        display.print("Telefinch");
        display.drawFastHLine(60, 130, 680, GxEPD_BLACK);
        display.setFont(&FreeSans12pt7b);
        display.setCursor(60, 177);
        display.print("Indoor sensor test");
        display.setFont(&FreeSansBold24pt7b);
        display.setCursor(60, 250);
        if (reading.error) {
            display.print("Sensor unavailable");
            display.setFont(&FreeSans12pt7b);
            display.setCursor(60, 300);
            display.print(reading.error);
        } else {
            display.print(reading.temperature, 1);
            display.print(" C");
            display.setCursor(60, 325);
            display.print(reading.humidity, 1);
            display.print(" % RH");
        }
        display.setFont(&FreeSans12pt7b);
        display.setCursor(60, 385);
        display.print("Sample ");
        display.print(sampleNumber);
        display.print(" / 60 s refresh / ");
        display.print(running ? running->label : "unknown slot");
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
}

void setup() {
    Serial0.begin(115200, SERIAL_8N1, 44, 43);
    delay(500);
    Serial0.println("[Telefinch] Initialising E1001");
    pinMode(12, OUTPUT);
    pinMode(11, OUTPUT);
    pinMode(10, OUTPUT);
    epdSPI.begin(7, -1, 9, -1);
    display.epd2.selectSPI(epdSPI, SPISettings(2000000, MSBFIRST, SPI_MODE0));
    display.init(0);
    display.setRotation(0);
#if TELEFINCH_OTA_ENABLED
    startNetwork();
    serviceOTA();
#else
    Serial0.println("[Telefinch] OTA disabled; offline build");
#endif
    lastSample = millis();
    sampleAndDraw();
}

void loop() {
#if TELEFINCH_OTA_ENABLED
    serviceOTA();
#endif
    if (millis() - lastSample >= REFRESH_MS) {
        lastSample = millis();
        sampleAndDraw();
    }
    static unsigned long lastAlive = millis();
    if (millis() - lastAlive >= 5000UL) {
        lastAlive = millis();
        Serial0.println("[Telefinch] Alive");
    }
    delay(10);
}
