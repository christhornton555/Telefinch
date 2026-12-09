#pragma once
// Copy to secrets.h (ignored by Git). Set to 1 only for trusted-LAN development.
#define TELEFINCH_OTA_ENABLED 0
#define TELEFINCH_WIFI_SSID ""
#define TELEFINCH_WIFI_PASSWORD ""
#define TELEFINCH_OTA_PASSWORD ""

// Target sensor MAC from Ruuvi app; leave empty to disable external readings.
#define TELEFINCH_RUUVI_MAC ""

// 0 = original weather dashboard, 1 = static proof, 2 = original live almanac, 3 = revised live almanac.
#define TELEFINCH_ALMANAC_PREVIEW 0

// Set locally for live almanac; latitude/longitude in decimal degrees.
// #define TELEFINCH_LATITUDE 0.0
// #define TELEFINCH_LONGITUDE 0.0
#define TELEFINCH_TIMEZONE "GMT0BST,M3.5.0/1,M10.5.0/2"
