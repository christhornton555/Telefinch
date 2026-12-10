# Telefinch — handover

**Updated:** 10 December 2026
**Stage:** Weather MVP delivered; engraved four-tone almanac running on hardware. Date, indoor/outdoor sensors, barometer, solar times, battery candle and lunar phase implemented and visually observed. Forecast artwork is work in progress; garden/advisory panel is the one remaining panel after forecast. 
**State:** Last verified source revision before this documentation-only checkpoint: `128d4b74197f3b55c5e2473604c776157d5c6307` (forecast preview carousel). V1 four-state rotation and V2 stationary artwork physically tested; V3 stationary artwork supplied; in Telefinch 002 the human confirmed the supplied latest full-dashboard preview accurately represents the uploaded display, but the installed header hash has not been independently checked. Scaffold defects remain; V3 is not approved. Git source revision alone does not identify the ignored artwork or private configuration actually built. See local asset inventory below. No firmware changes in this handover update.

## Cold-start summary — read this first
Read AGENTS.md, the current next action below, and FORECAST_PREVIEW.md. Earlier dated entries are historical checkpoints, not current instructions; later evidence supersedes earlier "pending" statements. Human owns aesthetic acceptance and hardware validation; AI supplies narrowly scoped code/assets and evidence. Do not repeat completed setup or generate new seasonal artwork before the baseline is approved.

## Completed work and remaining panels

| Area | Delivered and evidence | Outstanding limits |
|---|---|---|
| Development environment | Windows 11 desktop, PlatformIO Core 6.2.0, CH340 COM4 identified; live serial logs; pinned build verified | Original laptop USB enumeration failure unexplained |
| Display / recovery | First custom USB firmware and photo verified; factory recovery utility recognised device; four-tone 800×480 rendering subsequently verified | Factory restoration not exercised |
| OTA | Opt-in authenticated LAN OTA, rejected wrong passwords, successful transfer and alternate slot boot; reverse transition observed; repeated deployment successful | No automatic rollback, encrypted/signed firmware or production hardening claimed |
| Deployment workflow | Fail-fast PowerShell wrapper plus Python password-prompt uploader; successful happy path; actual dirty-tree rejection demonstrated | Wrong-revision/failed-build guards not deliberately exercised |
| Indoor readings | SHT4x temperature and RH, CRC checks; physical readings broadly match separate sensor | Not calibrated |
| Outdoor readings | RuuviTag RAWv2 temperature/RH/local station pressure, private MAC filtering, freshness check; sample 337 and BLE age 6 s photographed in original MVP | Startup delay observed once; 20 s initial acquisition window added, full resilience tests pending |
| Almanac design | Original static proof, live mode 2 and revised mode 3 physically observed; engraved antique register selected after abstract Pennine/Japanese exploration rejected | Preserve approved design; future frame human-led |
| Date | Roman month left, Arabic day right; photograph shows XII / 10 on 10 Dec | Weekday not required for current completion; RTC/offline cold-start time not yet implemented |
| Within doors / Without doors | Live readings rendered with serif type and missing-data dashes | No unrelated redesign |
| Barometer | Live local hPa, tapered four-tone antialiased needle; changing readings and pointer photographed | Not sea-level pressure or a standalone forecast |
| Sunrise / sunset | Local calculation using configured coordinates and NTP time, AM/PM text; photos show live times | Approximate standard horizon, not independently accuracy-checked |
| Candle | Six illustrations of finger-ring chamberstick, voltage-based charge estimate, no label; photographs show different candle heights | Exact percentage, critical cutoff/final refresh, long-term battery behaviour not independently verified |
| Moon | Twelve illustrated phases, eight conventional captions; local astronomical calculation; host validation and actual new moon to thin waxing crescent transition photographed | All twelve hardware states not yet observed; approximate phase bins |
| Forecast | Four V1 artworks deployed and photographed; V2 simplified fine-weather artwork deployed and photographed; V3 more engraved baseline prepared | **Current work in progress**; no live data, baseline not final |
| Garden / hazard | Existing panel and explicit placeholder preserved | **Only remaining panel after forecast**; implement seasonal advice and forecast-derived hazards separately |



## Project and intent
- A pleasant, passive e-paper information display named **Telefinch**.
- Device: **Seeed Studio reTerminal E1001** (800×480 monochrome e-paper, ESP32-S3 with BLE and Wi-Fi). Factory screen seen: SenseCraft HMI Wi-Fi setup prompt.
- External sensor: RuuviTag with firmware reported as **Ruuvi FW v3.31.1+default**; BLE readings previously observed from an Android phone. Format 5/RAWv2 decoding implemented; combined display success reported by user.
- Sensor identity/target: store local identifier privately if needed; do not embed its real MAC in public repository.
- Internal sensor: E1001 SHT4x temperature/humidity over I²C, documented by Seeed; live readings verified on display.
- Development: rebuilt Windows 11 desktop; previous Windows 10 laptop diagnostics retained below.
- Original MVP goal: visible live outdoor temperature/humidity/pressure and indoor temperature/humidity, ~60-second update, USB-powered and offline. Delivered; current mode 3 uses a ten-minute redraw, opt-in Wi-Fi for OTA/NTP and locally computed astronomy. No internet forecast yet.

## M0 evidence (24–25 November 2026)
- Windows 10 laptop, VS Code 1.136.0, Python 3.14.7, Git 2.45.0.windows.1.
- PlatformIO IDE extension 3.3.4 and C/C++ extension 1.35.6 installed successfully; PlatformIO core and compiler not yet verified.
- Local clone was clean and synchronised at a541717 before this checkpoint.
- E1001 boots, charges via USB, connects to Wi-Fi and successfully installs a SenseCraft gallery dashboard (user reports).
- USB: no COM ports returned by Get-PnpDevice or [System.IO.Ports.SerialPort]::GetPortNames(); before/after PnP comparison returned no new devices. Device Manager showed no visible tree change and no Windows connection sound.
- Supplied cable and known working laser-cutter data cable tested; both laptop USB ports tested. Boot, refresh and long-press refresh tested. WCH CH340 driver installation made no difference.
- Root cause remains unknown. Charging and working factory firmware do not exclude a fault in the separate USB data path; Windows/driver issues are also not excluded.
- No supported initial arbitrary-firmware OTA route was identified in the Seeed documentation reviewed during discussion. SenseCraft dashboard deployment is not equivalent to custom firmware flashing. Do not assume undocumented methods are impossible.

## M0 evidence (8 December 2026)
- Windows 11 desktop: Python 3.15.2, Git 2.56.1.windows.2, VS Code 1.149.0; fresh clone.
- PlatformIO extension installed; after activation/reload, Core 6.2.0 and its managed Python environment verified. The executable is at $env:USERPROFILE\.platformio\penv\Scripts\pio.exe; add its directory to session PATH if desired.
- Windows and PlatformIO both detect CH340 on COM4 (VID 1A86, PID 7523). Serial monitor at 115200 receives intelligible factory logs after an initial access-denied disconnect and automatic reconnect. Cause of transient disconnect unknown; investigate only if it blocks uploads.
- Factory HMI 1.2.2 logs show successful dashboard download, LittleFS storage, 800x480 four-level greyscale and ~4.57 s display refresh. No private network identifiers or raw logs retained here.
- Recovery utility: https://sensecraft.seeed.cc/hmi (Chrome/Edge). User verified COM4 and live logs; offered firmware versions Seeedash 2.0.1, HMI 1.2.2 and TRMNL 1.6.7. HMI 1.2.2 matches installed firmware. Actual restore not tested; full flash may wipe settings.
- Original laptop enumeration failure remains unexplained, but no longer blocks development.

## Next action — current priority

1. Follow Pass A of the Telefinch 002 execution brief in FORECAST_PREVIEW.md: repair only the forecast scaffold (match banner and lettering scale; remove blank rectangles either side; remove cropped cartouche remnants above/below). The human confirmed the latest preview represents the physical display. Preserve current scene, placeholder, decorative rule and all other panels; verify exact local asset before editing. Review native preview, validate protected pixels and deploy/test with human acceptance before locking scaffold and masks.
2. Only after scaffold acceptance, follow Pass B: refine the scene within the illustration mask for engraved texture, restrained tonal density, legibility of finch, two eggs, flowers, gateposts, path, river, hills and clouds, and unity with the prose area. Do not add objects or revert to dense V1 detail.
3. Only when the human approves this late-spring (15 April–31 May) broken-cloud/fine-day baseline on hardware, develop the matching sunny, overcast and rainy/stormy variants; then extend across seasons. V1 variants are useful references, not the final library.
4. Implement live forecast data and concise in-theme text after the visual baseline is settled. No forecast API currently connected. See FORECAST_PREVIEW.md for agreed direction and local asset workflow.
5. After the forecast, the only remaining functional panel in the current almanac design is the garden/seasonal advice and hazard cartouche. Complete it separately, applying the same scaffold-first approach before variable content; detailed brief deferred until forecast is finished. Other optional future enhancements are backlog, not prerequisites for completing the almanac.

**Standing scope rule:** change one panel at a time. Once a panel works and its appearance is approved, preserve it, its frame and its behaviour. Do not regenerate the full almanac or refactor unrelated working code to make a small visual change. Shared changes require a specific reason and human agreement. Verify the actual display, not merely a successful build or a large source mock-up.

## MVP stages
1. **M0:** environment and device serial port identified, factory recovery route noted.
2. **M1:** Ruuvi format-5 payload received and decoded; onboard SHT4x read (serial output acceptable).
3. **M2:** real values rendered on E1001; basic 60-second refresh. *MVP complete when visually confirmed on device.*

Sequence can change if official examples make another route faster.

## References and constraints
- Seeed E1001-specific GxEPD2 display example: https://github.com/Seeed-Projects/Seeed_GxEPD2/tree/master/examples/GxEPD2_reTerminal_E1001
- Seeed display guide: https://wiki.seeedstudio.com/reterminal_e10xx_with_arduino/
- Seeed onboard peripherals: https://wiki.seeedstudio.com/reterminal_e10xx_with_arduino_peripherals/
- Seeed PlatformIO: https://wiki.seeedstudio.com/epaper_work_with_platformio/
- Ruuvi RAWv2: https://docs.ruuvi.com/communication/bluetooth-advertisements/data-format-5-rawv2
- Minimal features now; future features in BACKLOG.md. Treat untested code as untested.
- Do not store secrets or identifying sensor addresses in this public repository.

## Mule Method observation (provisional)
This is a **low-risk lightweight variant** of the current collaboration baseline, not a new standard. The planning conversation and physical testing guide development; Git preserves concise context. Evaluate whether this small documentation footprint actually helps rather than turning the method itself into the deliverable.

### Observation — responding to a blocker (25 November 2026)
The human chose to pause rather than spend disproportionate effort on a low-risk project while another priority needs attention. The AI initially assumed Ubuntu and issued incompatible commands; the human corrected the OS, and subsequent diagnostics used PowerShell. Human testing established useful positive and negative evidence, but the cause was not resolved. Preserve the distinction between failure to achieve MVP and failure of the collaboration process. The human suggested that examining responses to failure may yield more insight for Mule Method than a frictionless success. Review later whether the lightweight handover enables efficient restart, whether the diagnostic effort was proportionate, and whether the initial environment assumption could have been avoided. This is an observation, not a validated general rule.

### Observation — resuming after a blocker (8 December 2026)
After a deliberate pause, the first independent host test detected the USB bridge, and subsequent tests confirmed live serial data. The preserved checkpoint helped resume without repeating the laptop investigation. Root cause was not established. This supports evaluating proportionate pauses and evidence-based restart criteria in the next Mule Method review; it is not proof that pausing is always optimal.

## First custom display — PASS (8 December 2026)

- Exact source/configuration flashed: commit `59b0520b58e748c69d49ca76ff96e58a548e15b0`, preserved on branch `baseline/first-display-20261208`. This is the hardware-tested baseline, not the subsequent configuration cleanup.
- PlatformIO build passed; 38,164 / 327,680 bytes RAM (11.6%), 331,601 / 3,342,336 bytes application flash (9.9%).
- Upload via `pio run -e reterminal_e1001 -t upload --upload-port COM4` succeeded in 56.82 seconds; all four written regions hash-verified; RTS hard reset succeeded.
- Serial at 115200 showed normal SPI flash boot, Initialising E1001, Display drawing completed, and recurring Alive messages.
- User confirmed expected physical output and supplied a photograph showing correct orientation, title, border, divider, text, solid and outlined rectangles. Raw photo and identifying device/network details not published.
- esptool reported ESP32-S3 revision 0.2, 240 MHz, dual core plus low-power core, BLE 5, 8 MB embedded PSRAM, 40 MHz crystal and auto-detected 32 MB physical flash. Board profile reports 8 MB; actual configured partition layout is not yet audited. Do not change flash geometry solely on this evidence.
- No OTA, sensor acquisition or grayscale functionality in this build. Factory recovery availability verified previously, actual restoration not tested.

### Observed dependency versions
- PlatformIO Core 6.2.0; Seeed platform 1.1.2, commit b791542c0c85ba67ba434df11d0612fe92fe0a2d.
- Arduino ESP32 3.3.7; framework libraries 5.5.0+sha.87912cd291; Xtensa toolchain 14.2.0+20251107; esptool 5.1.2.
- Seeed GxEPD2 1.6.9, commit 1100ea37c16b910fd79152f4250c13d802b9c20b; Adafruit GFX 2.0.0; BusIO 1.17.4.
- Main now pins the two Git dependencies by full commit and the two Adafruit libraries by exact version. Removes redundant ARDUINO_USB_CDC_ON_BOOT override (Serial0 is explicit). No source changes or flash layout changes. Rebuild passed on 8 December 2026 (see below); transitive platform packages are not independently locked.
- esptool reset option deprecation warnings are upstream, non-blocking. No binary archive on GitHub; the tested source and observed versions are preserved.

### Mule Method observation — successful increment
The first candidate compiled, uploaded and rendered correctly without firmware-debugging iterations. The user supplied build/flash/serial evidence and a photograph. The earlier pause enabled progress on a different host, but the initial USB failure's root cause remains unknown. Record success separately from the pending OTA and sensor work.

## Pinned build and partition audit — PASS (8 December 2026)
- User's manual README change at ef8e44d preserved. Pinned configuration rebuilt successfully in 219.03 seconds, RAM 38,276 / 327,680, flash 336,769 / 3,342,336. USB CDC redefinition warnings absent. Cleaned build not separately flashed.
- Generated partitions.bin decoded with framework gen_esp32part.py: nvs 0x9000 20K; otadata 0xe000 8K; app0 ota_0 0x10000 3264K; app1 ota_1 0x340000 3264K; spiffs 0x670000 1536K; coredump 0x7f0000 64K.
- Retain existing 8 MB profile/partition geometry, despite 32 MB detected physical flash. Both OTA slots have sufficient space. Runtime partition check and first OTA transfer passed (see below).
- OTA candidate uses ArduinoOTA 3.3.7 with explicit local opt-in, password, no mDNS, bounded initial Wi-Fi connection and independent display output. Matching framework espota.py used via local password prompt. Trusted LAN only; not signed/encrypted firmware, not an automatic rollback guarantee. See OTA.md. Build and initial hardware validation passed (see below).

## Authenticated LAN OTA smoke test — PASS (8 December 2026)
- Candidate base: 5b62ac79116263b8345ff21f3a26cf1a1ef68ed7. Test B is the same source with only the visible A-to-B label change, as reported by the user. Private configuration is not part of Git.
- Offline-default build passed; binary contained offline diagnostic and not test A. Enabling OTA with a too-short password triggered the intended static assertion. After correcting configuration, enabled build passed in 20.29 seconds, RAM 66,640 / 327,680 (20.3%), flash 989,506 / 3,342,336 (29.6%). Binary string checks confirmed intended enabled path.
- USB bootstrap: initial COM4 not-found errors before flash writes resolved by using correct USB port. Subsequent upload passed (77.83 seconds), all regions hash verified, reboot and recurring serial heartbeat confirmed. Runtime app0, next app1 (3,342,336 bytes). Wi-Fi connected and 4/4 local pings returned.
- User built test B by changing the display label locally. Two deliberately incorrect password attempts were rejected; uploader tried modern authentication then legacy fallback, and device logged OTA_AUTH_ERROR (0) and continued its heartbeat.
- Correct password succeeded using PBKDF2-HMAC-SHA256; user reported correct physical display update. Serial recorded OTA start, completion, software reset, successful display draw, running app1, next app0 (3,342,336 bytes), OTA listener restart and recurring heartbeat. First wireless transfer passed.
- No credentials, IP addresses, device MACs, binary images or raw logs published. OTA is opt-in trusted-LAN development only; encrypted transport, signed firmware, automatic rollback, Wi-Fi timeout/reconnect paths and reverse slot transition not verified by this test. USB recovery remains available; actual factory restoration not exercised.
- Next increment is real sensor acquisition (SHT4x first, then BLE). Preserve current OTA workflow; no change to flash geometry.

## M1a indoor sensor candidate (8 December 2026)
- User explicitly deferred artistic display design in favour of basic live readings. Display is the primary test output, so USB serial is optional.
- Seeed peripheral cookbook confirms I2C SDA GPIO19, SCL GPIO20, address 0x44. Direct Wire transaction (100 kHz, 50 ms timeout) uses SHT4x high precision command 0xFD, 10 ms wait, six bytes and CRC-8 polynomial 0x31/init 0xff for each word. Convert per Sensirion protocol; clamp RH to 0–100%. No new library dependencies or partition changes.
- Read once at boot and every 60 seconds. On failure show explicit error, no fabricated or stale value. Screen includes sample number, running slot and local IP when connected (not committed). Serial logs retained.
- OTA service logic unchanged; display refresh can temporarily block the main loop for several seconds, so retry a timed-out upload between refreshes. Panel powerOff after each draw; repeat-refresh behaviour pending hardware verification.
- Initial Wi-Fi connection may delay first draw by up to 15 seconds, but sensor operation does not require Wi-Fi. No BLE yet. Compare readings for plausibility; onboard sensor can be affected by enclosure/charging heat. Not yet built or deployed.

## M1a indoor sensor verification — PASS (8 December 2026)
- Firmware source: 6fef3698bc61f218b3e790cab00ed5e16a3e55b3. Following correction of the local Git state, user reports correct live display output and temperature/humidity readings broadly consistent with another sensor.
- This is a plausibility comparison, not calibration. Exact readings, sample counter progression and running partition were not separately reported; do not claim those individual checks independently verified. Wi-Fi failure/reconnection and automatic rollback remain untested.
- No changes to firmware in this checkpoint; next step is external RuuviTag acquisition.

### Mule Method observation — local correctness versus end-to-end correctness (8 December 2026)
The user had locally changed test A to test B to demonstrate OTA. The same change was committed remotely by the AI, but the local working tree was not synchronised before the next feature commit. Git correctly aborted the subsequent pull because the local modification would be overwritten. The human continued with the build and upload commands; both succeeded, but deployed the old test B firmware again. The AI's command sequence did not enforce successful completion of each prerequisite. The unchanged build size and failed pull in the supplied terminal output revealed the cause; comparing against the preserved OTA checkpoint, restoring the already-recorded local edit and pulling the intended revision resolved the issue. User confirmed the indoor sensor firmware then worked.
- No individual tool malfunctioned: the integration/workflow failed. A successful build or transfer does not prove that the intended revision was deployed.
- Proportionate mitigation: require successful sync and build before upload, show/check the intended revision, and stop on dirty tracked files rather than silently overwriting them. Consider a small fail-fast deployment script and visible firmware revision identifier. Do not automate away meaningful human decisions about local edits.
- User agreed this is useful evidence for the next Mule Method review. Record here only; no changes to the separate Mule Method repository.

## Combined weather MVP candidate (8 December 2026)
- Uses the pinned Arduino ESP32 3.3.7 BLE API (asynchronous 5-second passive scans about every 10 seconds); results passed by one-element FreeRTOS queue to the main loop. No new external library or flash layout changes.
- RAWv2 manufacturer data must be 26 bytes (company 99 04, format 05, 24-byte format payload including embedded MAC). Filter exact configured embedded MAC; reject invalid temperature, humidity outside 0–100% and unavailable pressure. Convert pressure to local hPa, not sea-level corrected. BLE broadcasts are unauthenticated. Do not publish actual identifier.
- Existing SHT4x reader and OTA logic retained. Combined basic display refreshes every 60 seconds; initial screen may wait until next refresh for outdoor reading. Suppress readings after 180 seconds without a valid packet. No artistic design work.
- Small fail-fast PowerShell wrapper addresses stale-source incident: clean main, fast-forward pull, expected revision matching origin/main, remove previous binary, check build exit and OTA marker, recheck source and invoke existing uploader. No automatic restore/stash. User still verifies screen. Wrapper and BLE firmware not yet tested on Windows/device; coexistence, memory and timing need verification.

## Functional weather MVP — user-reported PASS (8 December 2026)
- Tested source revision: 7090263920bcb99dff2f3c4cb844af962ed4c86c. User reports combined weather display worked after wireless deployment. Exact displayed values, sample count progression, BLE age and running slot not supplied separately. Do not claim those individual checks or long-duration resilience independently verified.
- Initial direct PowerShell invocation blocked by local execution policy, before script ran. Process-only powershell.exe -NoProfile -ExecutionPolicy Bypass -File invocation succeeded; no persistent policy change needed.
- Local main clean, fast-forward pull succeeded; wrapper printed full intended revision. Build completed in 282.29 seconds. ArduinoOTA, BLE, WiFi, Wire and pinned display dependencies present. Static RAM 69,760 / 327,680 (21.3%); application flash 1,245,466 / 3,342,336 (37.3%). Runtime heap headroom not measured.
- PBKDF2-HMAC-SHA256 authentication and uploader successful return confirmed; user reports successful physical result. No private network identifiers, credentials or raw logs retained. No firmware modifications in this checkpoint.
- The guarded deployment happy path passed. Deliberate dirty-tree, mismatched-revision and failed-build rejection tests not yet performed. Offline-only operation, stale-data transition, reconnect and extended stability remain follow-up checks.
- Mule Method observation: after the previous coordination failure, a small deterministic wrapper combined Git/source checks, build and OTA into one workflow. It verified the intended revision during this successful run and reduced manual sequencing. The PowerShell policy blocker was resolved with a scoped invocation. This supports evaluating the mitigation, not claiming every guard has been exercised. Keep observations in Telefinch pending separate Mule Method review.

## Sustained weather MVP observation (8 December 2026)
User photograph shows sample 337, app0, BLE age 6 s and plausible indoor/outdoor readings. At a 60 s sample period this implies approximately 5 h 36 min since boot, not a full endurance trace. Reverse slot transition observed. Photo contains private network information; not published.

## Static almanac proof (9 December 2026)
Human selected Natural Philosopher's Almanac: engraved household register with dynamic forecast/weather art, lunar phase, sunrise/sunset and instrument details planned. General advisory cartouche supersedes frost-only panel: significant weather hazards (frost/ice, intense sun, rain, fog etc.) take precedence over seasonal almanac advice. No car-cover imperative.
Static proof uses 800 x 480 artwork, four levels 0/85/170/255, resized non-proportionally to fit screen; no added dithering selected for legibility. Local two-plane header (96,000 bytes payload) supplied outside Git, verified roundtrip. Driver adapts pinned Seeed Gray4 example; bounded BUSY waits, one refresh, panel sleep, no BLE/sensor sampling in preview. OTA starts before rendering and remains serviced after the attempt. Default live path retained. New deployment guard checks expected mode (default live). No new libraries or partition changes. Firmware and revised guard not yet tested. All mock-up content is static, not live data. See ALMANAC_PREVIEW.md.

## Live almanac candidate — 9 December 2026
User photo confirms static grayscale artwork correctly oriented, visibly detailed and legible; user approves style. No exact refresh timings or static mode runtime heap measured. Retain design, defer battery indicator and day/date. Live fields: indoor/outdoor temperature, humidity, local pressure, approximate sunrise/sunset using local NOAA solar equations and NTP time, ten-minute redraw. Render values over a locally supplied blanked four-tone template with native-size serif glyphs. Decorative needle follows local pressure (970–1050 hPa scale), not a weather forecast. Forecast and lunar art explicitly non-live, seasonal panel placeholder. Missing/stale values shown as dashes. No personal coordinates in Git. Requires 96 KB PSRAM for two working planes; no internal RAM framebuffer. BLE and OTA preserved. Repeated grayscale wake/render/sleep and coexistence still untested. No new external library or partition layout changes. Static mode 1 and original live mode 0 retained; mode 2 is guarded as almanac.

## Live almanac hardware observation — 9 December 2026
- Running firmware source: 886ddd0b1178d71ffd20e2ae8d712a18e0186754. User reports Ruuvi readings absent initially but loaded correctly at the next ten-minute refresh; no diagnosis of the startup acquisition delay yet. This verifies at least one repeat greyscale refresh with live data, not a long-duration test.
- User approves the rendered typography and overall antique-print aesthetic. Barometer needle should be antialiased using the available four tones (deferred). Exact sunrise/sunset readings and independent solar accuracy check not reported.
- User intends to build a wooden frame and wall-mount the display eventually, aiming for an object that visitors may initially mistake for a physical print. Battery indicator and current day/date are requested future refinements, not for immediate implementation.
- Leave the working firmware untouched while user lives with it and explores Quietly Organic alternatives. No art direction switch or implementation decision has been made.

## Revised almanac candidate — 9 December 2026
- Human decided to return to the engraved almanac after exploring increasingly abstract Pennine and Japanese ink landscapes. Approved date cartouches (Roman month on left, Arabic day on right), unlabeled candle in lower-right panel, AM/PM solar times and antialiased pressure needle.
- Source implementation: c85b73a2e88628834a0759542f1161f247809e88. Mode 3 requires separate ignored almanac_v2.local.h, SHA256 d0d7797cf42b8c817b41829b55ffaf51f2fbdd25d09a7d9ff0f9e68f7b3305f6. Native 800x480 image, four discrete levels, two 48 KB base planes and six packed candle tiles. Representative and wide glyph fit and base plane roundtrip checked locally. Local asset supplied to user; no private data in Git. Forecast and lunar captions and seasonal notes explicitly marked unavailable/deferred rather than presenting the illustrative sample text as real information.
- Date and solar times share local NTP-derived time and existing location settings. Missing clock/sensor data shown as dashes. Needle 4x4 coverage composited to four levels. Normal display refresh 10 minutes; existing BLE/OTA preserved. Initial acquisition window in mode 3 increased to 20 seconds to allow a second BLE scan.
- Battery uses documented E1001 GPIO21 enable, GPIO1 ADC, 2x divider, 10 ms settle and median of nine calibrated samples; Seeed published calibration curve, voltage-derived estimated charge rather than precise fuel gauge. Six states: 80–100, 60–79, 40–59, 20–39, 2–19, 0–1 percent. Invalid measurement leaves candle area blank. Read every 15 seconds, early full refresh for critical state with at least 30 seconds between draw attempts, suppress normal redraw while extinguished. Hysteresis: keep extinguished until estimated charge recovers to >=5%. Cannot guarantee final image before cutoff; battery curve and shutdown behavior unverified on this hardware. No deliberate deep discharge required. Partial four-grey refresh remains unimplemented, and its feasibility needs verification.
- Mode 3 candidate not yet compiled or flashed; original modes 0–2 and guarded OTA recovery retained. No new library dependencies or partition changes. Date weekday, dynamic astronomy/forecast and seasonal/hazard guidance still deferred.

## Revised almanac and lunar-only increment — 9 December 2026
- User reports revised mode 3 working and looking good; monitoring continues. Individual field checks and critical candle behaviour not separately verified.
- User approved a more realistic engraved moon based on their reference image, with original surrounding frame retained and 12 phase states using eight conventional captions. Same approved full-disc texture across all phases, with geometric terminator at 30-degree centres and subdued illustrated earthshine. Northern-hemisphere convention, not local limb tilt or libration.
- Separate ignored almanac_moon.local.h SHA256 82e107ea3c72e5ed3ba33ffb14cd56940579745136260c2773c19fa00fc9fd7e. 32,175 bytes packed tiles including invalid-clock state. Existing v2 header decoded and compared pixel-for-pixel to its template; outside the disc and caption rectangles the template is unchanged in all variants. No change to any previous artwork file, rendering routine, battery, sensors, refresh, solar/date, OTA, partitions or configuration.
- Approximate lunar elongation calculated from UTC using truncated Meeus lunar longitude terms and solar equation of centre. Nearest 30-degree bucket with wraparound. Host C++11 build and test of new header with stub pixel renderer passed all 60 USNO primary-phase reference timestamps Jan 2026–Mar 2027; max residual about 0.076 degrees at these sample instants. Hourly sweep 31 days exercised all 12 stages in order. Invalid clock selects blank disc with existing unavailable caption. Not a high-precision ephemeris or proof of exact boundary times. Source: https://aa.usno.navy.mil/calculated/moon/phases?date=2026-01-01&format=p&nump=60&submit=Get+Data and USNO December 2026 table.
- No lunar API calls; uses existing clock sync. Full ESP32 build and physical deployment pending. User explicitly requested no changes beyond moon; forecast and garden still placeholders.


## Hardware evidence and forecast design checkpoint — 10 December 2026

- User photos show revised almanac with live date (XII / 10), indoor/outdoor readings, local pressure and smooth pointer, sunrise/sunset AM/PM, unlabeled candle and thin waxing crescent. New Moon was photographed earlier on the same date; the natural progression to Waxing Crescent is observed. Do not imply every lunar/candle state or astronomical boundary is tested.
- Candle intent: tall candle at 80–100%, then 60–79%, 40–59%, 20–39%, 2–19%, extinguished stub/smoke at 0–1%. E-paper retains last image without power if successfully drawn. Separate 15 s battery checks and early critical redraw; no partial four-tone refresh or deep sleep yet. No deliberate deep discharge.
- Forecast artwork direction: English pastoral landscape, left-side illustration with ample right-side prose space, same viewpoint across weather/season variants. Foreground blossoming tree with nest/two eggs in appropriate season, finch, stone wall and two stone gateposts with open path (no wooden gate), grasses/flowers, winding path, river and distant hills. Fine late spring with broken clouds is the canonical baseline (15 April–31 May). V1 rain: finch shelters eggs, flowers partly close, dark sky/rain; overcast: finch feeding by right gatepost, two visible eggs, intermediate flower closure; sun: clear sky, distant flying finch. Do not treat bird/flower behaviour as scientifically predictive; artistic storytelling.
- V1 carousel: user successfully applied the AI-supplied patch locally after connector failures, configured Git author identity, committed and pushed `128d4b74197f3b55c5e2473604c776157d5c6307`; four physical photos verify all four images and unchanged surrounding panels. Art too busy at native scale; banner too small and off-centre. V2 simplified, larger recognisable elements, fewer objects, more whitespace; all four slots repeat one image. Photo confirms improved legibility, but flat greys break the engraved illusion, banner still small, cartouche mismatch/duplicate line, decorative rule mismatch. V3 uses V2 composition with hatching/stippling, revised centred banner, original cartouche and garden-derived rule; supplied as an ignored local replacement header, encoding checked. Human has not yet reported V3 hardware result. No new objects, no live forecast, no firmware edits for V2/V3.
- Design direction: make permanent frame, ribbon, decorative rule and text area independent of changing artwork; use actual pixel bounds and four shades, not repeated AI generation of frame. Keep baseline stable, validate it on device before multiplying variants. Retain "Forecast not yet available." until actual forecast data exists.
- Forecast future: Open-Meteo preferred provisionally (no key for personal use; confirm terms/attribution and current API before implementation). Proposed rolling 12 h outlook with emphasis on first 4 h; hourly HTTPS fetch with certificate validation, cached results and expiry (proposed six hours), deterministic concise italic prose grounded in conditions, uncertainty-aware language, no LLM or fabricated data. Existing local sensors and astronomy continue independently if network/API fails. Weather/season mapping and data implementation remain design work.
- Last panel: seasonal garden/natural-history advice when no hazard; use same cartouche for relevant forecast-derived frost/ice, high UV, heavy rain, fog, high wind or thunder risk. No imperative "cover car", no battery label, keep historical fiction. Do not present derived advisories as official severe-weather warnings. No need to implement calendar/news or other optional backlog items to finish current almanac.

## Repeatable display update workflow

See OTA.md and FORECAST_PREVIEW.md for detailed commands and asset-specific instructions. Development on Windows PowerShell from local repo root; no private paths, network identifiers or coordinates in public Git.

1. Read current main, confirm intended commit and clean tracked tree. For source change, commit focused changes (AI via connector normally, or human via reviewed patch if connector unavailable). Pull fast-forward only and stop on failure.
2. For artwork-only experiment, back up the exact ignored header, copy new local header, verify its SHA256, preserve secrets and every other local asset. No Git commit needed for ignored art only. Keep the source commit and artwork hash together in the handover; Git cleanliness does not prove which artwork was built.
3. Use `tools/deploy_ota.ps1` (process-scoped execution-policy override), expected revision and expected mode. It checks clean main, pull result, origin/main equality and expected SHA, removes old binary, builds using pinned PlatformIO, checks OTA and display mode markers, rechecks tracked state and calls `tools/upload_ota.py`. The Python wrapper prompts for password and invokes matching Arduino espota.py in-process. Check physical outcome; no claims of deployment from a connector commit.
4. Human photographs/reports actual screen and any regressions. Update handover at meaningful checkpoints, not every micro-iteration.

Example, after downloading the V3 header into Downloads (replace DEVICE_IP and COMMIT_SHA with actual local IPv4 and intended source commit; never publish private values):

```powershell
git pull --ff-only
if ($LASTEXITCODE -ne 0) { throw "Pull failed" }
if (git status --porcelain) { throw "Local changes present" }
$expected = '88c512d9125585df19a7e2bae47005b32ab699e943cb3dcd94ea661cddfe737a'
$src = Join-Path $HOME 'Downloads\almanac_forecast_v3.local.h'
if ((Get-FileHash $src -Algorithm SHA256).Hash -ne $expected) { throw "Unexpected artwork" }
$backup = Join-Path $HOME ("Downloads\almanac_forecast_" + (Get-Date -Format 'yyyyMMdd_HHmmss') + ".backup.h")
Copy-Item include\almanac_forecast.local.h $backup -ErrorAction Stop
Copy-Item $src include\almanac_forecast.local.h -Force -ErrorAction Stop
git check-ignore include/almanac_forecast.local.h
git status --short
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\tools\deploy_ota.ps1 -DeviceIP DEVICE_IP -ExpectedRevision COMMIT_SHA -ExpectedMode almanac2
if ($LASTEXITCODE -ne 0) { throw "Deployment failed" }
```

Use a revision from the current confirmed remote main (including documentation-only changes), not blindly the historical 128d4b7. Actual device IP is private; find from serial output or router. If a Git commit fails due to missing identity after Windows rebuild, configure `git config --global user.name "YOUR NAME"` and `git config --global user.email "YOUR GITHUB NOREPLY EMAIL"` (or repo-only without --global); use GitHub's email settings for the exact address. Do not proceed after failure. See FORECAST_PREVIEW.md for patch fallback, asset inventory and restore procedure.

## Mule Method observations — 10 December 2026
- Connector transient failure returned generic internal errors, not a demonstrated permissions failure. Human retained GitHub access; connector subsequently recovered and read the pushed commit. Exact cause unknown. A small guarded patch allowed progress without waiting for the connector. The local commit initially failed because rebuilt PC lacked Git author identity; deploy wrapper independently blocked dirty tracked tree, protecting existing firmware. Human corrected identity, pushed and deployed. This demonstrates a real guard rejection, not comprehensive guard testing.
- Artistic collaboration: AI offered almanac as an unexpected concept; human selected, refined and evaluated it in physical context. Abstract landscape experiments rejected. Generative image editing drifted when asked for multiple seasonal variants, altering viewpoint/frame; tighter human-specified constraints helped. Hardware evaluation revealed excessive fine detail despite appealing large previews; simplified V2 improved readability but lost engraving texture. V3 is a controlled revision, not an accepted final product. Test baseline at actual resolution before multiplying variants. Distinguish artistically pleasing mock-up from usable physical artifact.
- Context growth itself is a reason for durable handover. Maintain current summary, historical evidence and single active next action; preserve the one-panel boundary. Local ignored assets are a reproducibility gap: backup exact bytes and hash, not just source SHA; no public upload of private configuration or artwork without agreement. Record these observations here for later separate Mule Method review, not as validated universal rules.

## Mule Method observation — scaffold-first visual iteration (Telefinch 002, 10 December 2026)
- The human identified three persistent structural defects in the latest deployed-layout preview: undersized banner/lettering, blank shoulder rectangles, and cropped former cartouche fragments. AI review initially missed these while identifying tonal density, engraving texture, motif legibility and visual unity issues. Human markup supplied the precise correction targets.
- Agreed experiment: distinguish fixed geometry and variable content; resolve and approve scaffold first, then lock exact pixels/masks and refine only the illustration. Use deterministic composition/pixel comparisons for fixed structure rather than expecting whole-image generation to preserve it. Scale variants only after a native-size and hardware-approved baseline. This extends one-panel-at-a-time to stable subregions and is intended to reduce drift, repeated prompts and context pressure.
- Reuse this pattern for the later garden/advisory panel. This is a proposed mitigation, not a demonstrated success or a ratified Mule Method principle; evaluate actual iterations, regressions, review burden and reusability in the next review. Detailed active brief is in FORECAST_PREVIEW.md; no other repository updated.
