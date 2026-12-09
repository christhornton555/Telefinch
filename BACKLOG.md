# Telefinch backlog

**Functional MVP — delivered; follow-up verification pending**
- [x] Identify Windows 10 development tooling and install PlatformIO extension.
- [x] Resolve USB blocker on independent host; verify PlatformIO Core, live serial and availability of factory recovery tool (actual restoration untested).
- [x] Verify PlatformIO firmware build.
- [x] Verify custom E1001 display smoke test builds, flashes and renders on physical device.
- [x] Rebuild pinned dependency configuration and confirm compiler warning cleanup.
- [x] Decode BLE Ruuvi RAWv2 weather broadcasts (combined display success reported by user).
- [x] Read SHT4x onboard temperature/humidity: live readings displayed and plausibility checked against another sensor.
- [ ] Explicitly verify repeated 60-second refresh and running slot if not already observed.
- [x] Render indoor/outdoor conditions and local pressure (combined display success reported; sustained refresh remains to be observed).

**Completed development infrastructure**
- [x] Basic authenticated, opt-in LAN OTA development updates: offline build, password length enforcement, USB bootstrap, wrong-password rejection, successful OTA and alternate slot boot verified. Retain existing 8 MB profile.
- [ ] Verify offline operation during Wi-Fi failure and reconnection; observe reverse slot transition during next OTA. Automatic rollback not claimed.

**Small workflow improvement**
- [x] Fail-fast sync/build/deploy wrapper happy path verified on Windows using process-only execution policy override.
- [ ] Exercise deliberate guard rejection cases (dirty tree, wrong revision, failed build) without uploading.

**After MVP — only when useful**
- [ ] Weather forecasts from a suitable public API.
- [ ] Date/time synchronisation, day summary.
- [ ] Calendar summaries with privacy-preserving authentication.
- [ ] News headlines via RSS.
- [x] Static engraved four-tone almanac proof and initial live almanac with ten-minute redraw, reported working on hardware.
- [ ] Explore alternative Quietly Organic art concepts without modifying working almanac.
- [ ] Verify needle antialiasing and extended first BLE acquisition window.
- [x] Revised live almanac reported working and looking good; individual field/critical battery checks remain under observation. Weekday deferred.
- [ ] Verify lunar-only increment on hardware (12 states, local calculation, eight captions; host checks passed).
- [ ] Current weather/forecast illustrations and hazard/seasonal advisory cartouche (deferred).
- [ ] Future wooden frame and wall mounting (human-led).
- [ ] Optional multi-page button navigation.
- [ ] Temperature, humidity and pressure history, trends and local SD storage.
- [ ] Battery life optimisation, four-tone partial update feasibility, RTC and deep sleep. Validate voltage-derived battery estimate and critical candle without deliberately deep discharging.
- [ ] Sensor discovery, support for multiple RuuviTags.
- [ ] More robust stale data/error handling and reconnect behaviour.
- [ ] Configuration UI.

The backlog is not a commitment to build all of this. Prioritise by observed usefulness.
