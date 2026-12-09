# Static almanac proof

Temporary artwork experiment, NOT a live weather display. All displayed readings,
forecast, lunar phase and advice are illustrative. The working MVP source remains
7090263920bcb99dff2f3c4cb844af962ed4c86c.

1. Pull main successfully and confirm clean working tree.
2. Save supplied `almanac_preview.local.h` into `include/` (ignored).
   Header SHA256: 0cdf730c4721b47f47d44500c8487e41ec0e7f0354d5396c21a0379d57a06195.
3. In existing ignored `include/secrets.h`, add/set
   `#define TELEFINCH_ALMANAC_PREVIEW 1`. Preserve credentials and sensor settings.
4. Run the guarded deploy with the intended revision:
   `powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\tools\deploy_ota.ps1 -DeviceIP DEVICE_IP -ExpectedRevision COMMIT_SHA -ExpectedMode preview`
5. Inspect orientation, grey shades, text legibility and contrast. Panel refreshes
   once per boot, then sleeps. ESP32 remains awake to service OTA.

Restore live weather: set TELEFINCH_ALMANAC_PREVIEW to 0 and deploy current main
with -ExpectedMode live. If OTA unavailable, use existing USB upload recovery.
No automatic rollback claimed.

## Image preparation

Original 4:3 art stretched to 800 x 480, no cropping; grayscale, mild autocontrast
and sharpening, quantised to four levels 0/85/170/255. Posterised version selected
over extra Floyd–Steinberg dithering. Two planes each 48,000 bytes. E1001 Gray4
encoding: invert logical level (3-level), DTM1 low bit, DTM2 high bit, MSB leftmost.
Physical reflectance may differ from digital preview. No runtime framebuffer.
Driver adaptation uses upstream GPL-3.0 example from pinned Seeed library;
license in licenses/. New code and revised guard not yet hardware tested.

## Live almanac (mode 2)

Static proof visually approved on 9 December 2026. Save the separately supplied `almanac_live.local.h` in include/ (ignored). It contains the exact-size artwork and rasterised serif glyphs, not a font file. In existing secrets.h set TELEFINCH_ALMANAC_PREVIEW to 2, add TELEFINCH_LATITUDE and TELEFINCH_LONGITUDE (decimal degrees, longitude east-positive), and optionally TELEFINCH_TIMEZONE (defaults to UK GMT/BST). Do not commit coordinates or overwrite secrets.

Deploy current main with -ExpectedMode almanac. Screen redraws at boot (bounded wait for initial data) and every ten minutes; BLE scans continue between redraws. NTP via pool.ntp.org when Wi-Fi connects at boot; solar times calculated locally, approximate standard horizon rather than local terrain. Missing clock or sensor readings show dashes; actual lunar phase, forecast, current weather and seasonal notes not implemented. The illustrated barometer needle reflects local pressure, not a prediction. Battery and date deferred. Restore previous dashboard with mode 0/-ExpectedMode live; static image with mode 1/-ExpectedMode preview and original asset. User reported successful live operation on 9 December 2026, including outdoor data appearing at the second (ten-minute) refresh. Initial Ruuvi data was absent. Exact solar-time accuracy and sustained stability not independently verified. Needle antialiasing, battery and date are deferred; leave the installed revision running for observation.
