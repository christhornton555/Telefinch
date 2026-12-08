// Telefinch display smoke test. Hardware configuration follows Seeed's
// E1001 Arduino cookbook: https://wiki.seeedstudio.com/reterminal_e10xx_with_arduino/
#include <Arduino.h>
#include <SPI.h>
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
    display.setFullWindow();
    display.firstPage();
    do {
        display.fillScreen(GxEPD_WHITE);
        display.setTextColor(GxEPD_BLACK);
        display.drawRect(24, 24, 752, 432, GxEPD_BLACK);
        display.setFont(&FreeSansBold24pt7b);
        display.setCursor(60, 130);
        display.print("Telefinch");
        display.drawFastHLine(60, 160, 680, GxEPD_BLACK);
        display.setFont(&FreeSans12pt7b);
        display.setCursor(60, 215);
        #if TELEFINCH_OTA_ENABLED
        display.print("OTA development test A");
#else
        display.print("First display test");
#endif
        display.setCursor(60, 255);
        #if TELEFINCH_OTA_ENABLED
        display.print("E1001 / 800 x 480 / OTA configured");
#else
        display.print("E1001 / 800 x 480 / offline");
#endif
        display.fillRect(60, 310, 120, 80, GxEPD_BLACK);
        display.drawRect(200, 310, 120, 80, GxEPD_BLACK);
    } while (display.nextPage());
    display.hibernate();
    Serial0.println("[Telefinch] Display drawing completed");
#if TELEFINCH_OTA_ENABLED
    startNetwork();
#else
    Serial0.println("[Telefinch] OTA disabled; offline build");
#endif
}

void loop() {
#if TELEFINCH_OTA_ENABLED
    serviceOTA();
#endif
    static unsigned long lastAlive = millis();
    if (millis() - lastAlive >= 5000UL) {
        lastAlive = millis();
        Serial0.println("[Telefinch] Alive");
    }
    delay(10);
}
