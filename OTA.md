# Telefinch — local OTA development

Status: first authenticated LAN OTA transfer verified on hardware on 8 December 2026 (test A → B, app0 → app1).

The existing 8 MB partition layout includes two 3264 KiB application slots. No flash layout changes are required. ArduinoOTA is built into Arduino ESP32 3.3.7; use its matching espota.py rather than assuming the platform's uploader uses the same authentication protocol.

## USB bootstrap (Windows PowerShell)

From the repository root, add PlatformIO to PATH if necessary.

```powershell
Copy-Item include/secrets.example.h include/secrets.h
notepad include/secrets.h
git check-ignore include/secrets.h
```

Do not overwrite an existing secrets.h. Set TELEFINCH_OTA_ENABLED to 1, enter the local Wi-Fi SSID/password and a unique, randomly generated OTA password of at least 20 characters. Escape C++ string literals as needed; never paste these values into chat, commits or logs. Keep secrets and built binaries private (credentials are compiled in). Without local opt-in the firmware is offline.

```powershell
pio run -e reterminal_e1001
pio run -e reterminal_e1001 -t upload --upload-port COM4
pio device monitor --port COM4 --baud 115200
```

Build first; only upload after success. Expected screen depends on firmware revision: the verified OTA checkpoint shows test B; the indoor sensor candidate shows live readings or explicit sensor error. Serial should show running and next partitions, followed by the local IP and port 3232. On initial Wi-Fi timeout the screen still works and OTA remains off until reboot. After initial success Wi-Fi auto-reconnect is enabled and the OTA listener is restarted after reconnect. No mDNS: use IP directly.

## Wireless update

Recommended routine workflow on Windows: pull successfully first to obtain the script, configure the existing ignored secrets.h with TELEFINCH_RUUVI_MAC (do not overwrite credentials), then run `tools/deploy_ota.ps1 -DeviceIP DEVICE_IP -ExpectedRevision COMMIT_SHA` using the intended commit hash or at least seven hex characters. On the tested Windows host direct script execution was blocked by policy; the following process-only invocation worked (replace placeholders, inspect script first):

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\tools\deploy_ota.ps1 -DeviceIP DEVICE_IP -ExpectedRevision COMMIT_SHA
```

No permanent execution policy change needed. Wrapper refuses dirty trees, unexpected revisions, failed builds and offline-only binaries; never automatically discards edits. Physical verification remains necessary. The successful deployment path was exercised on 8 December 2026 and repeatedly thereafter. Actual dirty-tree rejection was observed on 10 December after a failed local commit; wrong-revision and failed-build rejection have not been deliberately tested.

Manual alternative:

Use only a trusted LAN; never port-forward. Close any serial monitor before USB flashing. Before building, ensure the intended Git revision is checked out and the tracked working tree is clean. Stop if synchronisation fails; do not upload a previous build. Build a new image containing a distinguishable change, then run the following commands sequentially, stopping if the build fails:

```powershell
pio run -e reterminal_e1001
& "$env:USERPROFILE\.platformio\penv\Scripts\python.exe" tools/upload_ota.py DEVICE_IP
```

Replace DEVICE_IP with the actual IPv4 address. Password is prompted privately (not a shell argument). Only permit any necessary Windows Firewall inbound TCP 3233 for the uploader on the Private network from the device's IP; do not disable the firewall. Device listens on UDP 3232 and connects back to uploader TCP 3233. For initial acceptance testing, deliberately try an incorrect password with a test candidate, confirm rejection and unchanged display, then use correct password. This passed twice during the first OTA test. Routine updates need only the correct password. Confirm upload, visible change and boot in alternate slot (serial if connected). Observe the reverse slot transition on the next update. Keep USB recovery available.

## Security and limits

Opt-in is a local build setting: when enabled, listener is available whenever Wi-Fi is connected, not just during a physical maintenance window. Password challenge-response authentication does not encrypt firmware transport or provide signed firmware verification; the firmware contains local credentials. Use a trusted isolated/private network, strong unique password, no Internet exposure. For deployment without updates set opt-in to 0 and reflash. A successful OTA write is not a guarantee of automatic rollback if the new application fails to boot. A bad upload may require USB recovery. No claim of hardened production OTA.

## Current almanac workflow (10 December 2026)
For mode 3 set TELEFINCH_ALMANAC_PREVIEW to 3 in existing ignored secrets.h, retain base, moon and forecast local headers, and use the expected revision from confirmed current main:

```powershell
powershell.exe -NoProfile -ExecutionPolicy Bypass -File .\tools\deploy_ota.ps1 -DeviceIP DEVICE_IP -ExpectedRevision COMMIT_SHA -ExpectedMode almanac2
if ($LASTEXITCODE -ne 0) { throw "Deployment failed" }
```

The guard checks revision and mode, not ignored artwork or secrets hashes. Before an artwork-only update, back up the old header and verify the supplied SHA256; see HANDOVER.md and FORECAST_PREVIEW.md. A successful transfer is not evidence of appearance; human verifies physical result. Mode mappings: 0/live, 1/preview, 2/almanac, 3/almanac2. Never deploy after a failed prerequisite or silently discard local changes.
