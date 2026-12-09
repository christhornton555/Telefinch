#pragma once
// Copy to secrets.h (ignored by Git). Set to 1 only for trusted-LAN development.
#define TELEFINCH_OTA_ENABLED 0
#define TELEFINCH_WIFI_SSID ""
#define TELEFINCH_WIFI_PASSWORD ""
#define TELEFINCH_OTA_PASSWORD ""

// Target sensor MAC from Ruuvi app; leave empty to disable external readings.
#define TELEFINCH_RUUVI_MAC ""

// Temporary static four-tone artwork proof; 0 restores live weather.
#define TELEFINCH_ALMANAC_PREVIEW 0
