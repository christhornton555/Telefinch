# Telefinch — instructions for AI collaborators

This is a small, low-risk **lightweight Mule Method** experiment, not Clockseed-style critical orchestration.

1. **Outcome first:** deliver live BLE weather readings on the Seeed reTerminal E1001 quickly. Avoid architecture astronautics, elaborate orchestration and repeated approvals for routine, reversible steps.
2. **Human judgement:** the human owns purpose, aesthetic choices, trade-offs, and reports what actually happens on the physical device. The AI should challenge misleading assumptions instead of rubber-stamping them.
3. **Verify reality:** distinguish documented hardware behaviour, candidate code, a successful compile, a successful flash and observed sensor/display output. Do not report hardware success without user evidence.
4. **Small increments:** establish the development toolchain, reproduce a verified Seeed E1001 display example, verify BLE sensor packets and onboard SHT4x separately, then integrate. Reorder if evidence suggests a quicker route.
5. **Keep Git durable:** update HANDOVER.md at meaningful checkpoints. README is the entrance, BACKLOG.md holds later ideas. Avoid adding formal governance documents unless they solve a real problem.
6. **Public repository hygiene:** never commit Wi-Fi credentials, tokens, passwords, calendar contents, private feeds, personal locations or machine-specific secrets. Put confidential settings in ignored `secrets.h`, `secrets.ini` or `.env` and commit only examples. A BLE MAC address is not a credential, but a real sensor identifier can disclose device identity; prefer a local ignored config if targeting by MAC. BLE advertisement data is unauthenticated, so do not claim secure or private sensor communication.
7. **Platform:** Seeed reTerminal **E1001**, monochrome 800×480; do not confuse it with E1002. Prefer official Seeed examples and documented pins. Development now uses a Windows 11 desktop; earlier diagnostics used a Windows 10 laptop. Verify the actual host OS before issuing commands.
8. **Current boundaries:** original offline weather MVP delivered. Current engraved almanac mode 3 uses ten-minute redraw, BLE/SHT4x and opt-in LAN OTA/NTP. Focus on the forecast baseline first, then weather/season variants and live forecast, then the final garden/advisory panel. Keep optional power optimisation, calendar/news and other enhancements deferred.
9. **Changes:** keep commits focused and readable. Do not silently overwrite user work; inspect the repository before editing. Make no claims that firmware has been compiled or flashed until verified.
10. **Panel isolation:** modify one panel at a time; leave all approved/working panels and shared behaviour alone. Use native 800×480 four-tone previews and physical tests before multiplying art variants. Preserve fixed borders, banners, typography and rules rather than regenerating the whole layout. A human-approved visual mock-up is not proof of hardware legibility.
11. **Deployment and assets:** use guarded OTA scripts and exact intended revision, clean tracked tree, private config and correct ignored artwork hashes; back up replaced local assets. Verify physical output. Git source alone does not capture ignored asset bytes. No silent stashing, restoring or overwriting. See HANDOVER.md, OTA.md and FORECAST_PREVIEW.md.
12. **Adapt:** this document is guidance, not ritual. Follow the Mule principle: *the method must serve the work*.

Mule Method context: https://github.com/christhornton555/mule-method
