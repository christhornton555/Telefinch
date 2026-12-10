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

## Revised live almanac (mode 3)

Use `include/almanac_v2.local.h` supplied in chat (ignored; SHA256 d0d7797cf42b8c817b41829b55ffaf51f2fbdd25d09a7d9ff0f9e68f7b3305f6). Preserve the prior artwork files. Set TELEFINCH_ALMANAC_PREVIEW to 3 in existing secrets.h, keeping all coordinates and credentials. Deploy current main using -ExpectedMode almanac2 and its expected revision. Normal redraw every ten minutes; battery checks every 15 seconds, early full redraw at critical charge and no regular redraw while the candle is extinguished. Voltage-based charge estimate is approximate; final refresh cannot be guaranteed. Invalid battery reading leaves candle panel blank. Clock-dependent fields require valid time; forecast/moon/seasonal content explicitly deferred. Return to mode 2 with -ExpectedMode almanac and original local header. Hardware build and validation pending.

### Lunar-only increment (mode 3)

The revised almanac was reported working. Keep existing almanac_v2.local.h and all settings. Save the additional ignored include/almanac_moon.local.h (SHA256 82e107ea3c72e5ed3ba33ffb14cd56940579745136260c2773c19fa00fc9fd7e), then deploy current main as almanac2. Only the disc and phase caption are overlaid. Local approximate elongation selects one of 12 tiles, no additional network calls. Invalid clock shows the unavailable caption. Existing ten-minute refresh unchanged. Host phase and header checks passed; device build and visual confirmation pending.

## Current status (10 December 2026)
Mode 3 and lunar panel observed working on hardware, including new-to-waxing transition; no longer awaiting first physical verification. Historical candidate notes above are retained as evidence, not current status. Forecast preview now requires `include/almanac_forecast.local.h` in mode 3. See HANDOVER.md and FORECAST_PREVIEW.md for current asset hashes, V3 experiment, and deployment. Modes 0–2 remain available. Garden/advisory is the final remaining panel after forecast. Preserve working panels.
