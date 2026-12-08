# Telefinch — handover

**Updated:** 8 December 2026
**Stage:** M0 and first custom display smoke test passed.
**State:** Windows 11 desktop detects CH340 on COM4; PlatformIO Core and live serial logs verified. Browser recovery tool recognises COM4 and offers matching HMI firmware; restoration not exercised. First custom firmware built, uploaded and confirmed by serial output and a photograph of the physical display. Sensor acquisition and OTA remain unimplemented.

## Project and intent
- A pleasant, passive e-paper information display named **Telefinch**.
- Device: **Seeed Studio reTerminal E1001** (800×480 monochrome e-paper, ESP32-S3 with BLE and Wi-Fi). Factory screen seen: SenseCraft HMI Wi-Fi setup prompt.
- External sensor: RuuviTag with firmware reported as **Ruuvi FW v3.31.1+default**; BLE readings previously observed from an Android phone. Format 5/RAWv2 expected, not yet confirmed by this ESP32.
- Sensor identity/target: store local identifier privately if needed; do not embed its real MAC in public repository.
- Internal sensor: E1001 SHT4x temperature/humidity over I²C, documented by Seeed; not yet read.
- Development: rebuilt Windows 11 desktop; previous Windows 10 laptop diagnostics retained below.
- Goal: visible live outdoor temperature/humidity/pressure and indoor temperature/humidity; periodic ~60-second display update; USB-powered and offline.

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

## Next action
1. Pull latest main (git pull --ff-only).
2. Build the pinned configuration using `pio run -e reterminal_e1001`; check that the USB CDC redefinition warning is gone. No upload needed solely for this check.
3. Design and test opt-in authenticated OTA on the local network, without making offline operation dependent on Wi-Fi. Confirm partition layout and capacity before relying on OTA.
4. Proceed to M1/M2. Close any serial monitor or browser serial connection before USB upload.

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
- Main now pins the two Git dependencies by full commit and the two Adafruit libraries by exact version. Removes redundant ARDUINO_USB_CDC_ON_BOOT override (Serial0 is explicit). No source changes or flash layout changes. Rebuild of this cleanup is pending; transitive platform packages are not independently locked.
- esptool reset option deprecation warnings are upstream, non-blocking. No binary archive on GitHub; the tested source and observed versions are preserved.

### Mule Method observation — successful increment
The first candidate compiled, uploaded and rendered correctly without firmware-debugging iterations. The user supplied build/flash/serial evidence and a photograph. The earlier pause enabled progress on a different host, but the initial USB failure's root cause remains unknown. Record success separately from the pending OTA and sensor work.
