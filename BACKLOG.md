# Telefinch backlog

**Now — MVP (first working weather screen)**
- [x] Identify Windows 10 development tooling and install PlatformIO extension.
- [x] Resolve USB blocker on independent host; verify PlatformIO Core, live serial and availability of factory recovery tool (actual restoration untested).
- [ ] Verify PlatformIO firmware build.
- [ ] Confirm Seeed E1001 display example builds and flashes.
- [ ] Decode BLE Ruuvi RAWv2 weather broadcasts.
- [ ] Read SHT4x onboard temperature/humidity.
- [ ] Render indoor/outdoor conditions and local pressure with ~60-second refresh.

**High priority after first successful USB flash**
- [ ] Basic authenticated, opt-in OTA firmware updates; keep offline weather operation independent of Wi-Fi.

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
