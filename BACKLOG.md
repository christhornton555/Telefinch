# Telefinch backlog

**Now — MVP (first working weather screen)**
- [x] Identify Windows 10 development tooling and install PlatformIO extension.
- [x] Resolve USB blocker on independent host; verify PlatformIO Core, live serial and availability of factory recovery tool (actual restoration untested).
- [x] Verify PlatformIO firmware build.
- [x] Verify custom E1001 display smoke test builds, flashes and renders on physical device.
- [x] Rebuild pinned dependency configuration and confirm compiler warning cleanup.
- [ ] Decode BLE Ruuvi RAWv2 weather broadcasts (candidate committed; hardware test pending).
- [x] Read SHT4x onboard temperature/humidity: live readings displayed and plausibility checked against another sensor.
- [ ] Explicitly verify repeated 60-second refresh and running slot if not already observed.
- [ ] Render indoor/outdoor conditions and local pressure with ~60-second refresh (candidate committed).

**Completed development infrastructure**
- [x] Basic authenticated, opt-in LAN OTA development updates: offline build, password length enforcement, USB bootstrap, wrong-password rejection, successful OTA and alternate slot boot verified. Retain existing 8 MB profile.
- [ ] Verify offline operation during Wi-Fi failure and reconnection; observe reverse slot transition during next OTA. Automatic rollback not claimed.

**Small workflow improvement**
- [ ] Fail-fast sync/build/deploy wrapper committed; verify on Windows. Never discard local changes automatically.

**After MVP — only when useful**
- [ ] Weather forecasts from a suitable public API.
- [ ] Date/time synchronisation, day summary.
- [ ] Calendar summaries with privacy-preserving authentication.
- [ ] News headlines via RSS.
- [ ] Better visual design; optional multi-page button navigation.
- [ ] Temperature, humidity and pressure history, trends and local SD storage.
- [ ] Battery life optimisation and deep sleep.
- [ ] Sensor discovery, support for multiple RuuviTags.
- [ ] More robust stale data/error handling and reconnect behaviour.
- [ ] Configuration UI.

The backlog is not a commitment to build all of this. Prioritise by observed usefulness.
