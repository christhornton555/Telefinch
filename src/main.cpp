// Telefinch display smoke test. Hardware configuration follows Seeed's
// E1001 Arduino cookbook: https://wiki.seeedstudio.com/reterminal_e10xx_with_arduino/
#include <Arduino.h>
#include <SPI.h>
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
        display.print("First display test");
        display.setCursor(60, 255);
        display.print("E1001 / 800 x 480 / offline");
        display.fillRect(60, 310, 120, 80, GxEPD_BLACK);
        display.drawRect(200, 310, 120, 80, GxEPD_BLACK);
    } while (display.nextPage());
    display.hibernate();
    Serial0.println("[Telefinch] Display drawing completed");
}

void loop() {
    delay(5000);
    Serial0.println("[Telefinch] Alive");
}
