# Telefinch backlog

Current status and evidence are authoritative in HANDOVER.md. This is a lightweight list, not a commitment to deliver every idea.

## Delivered
- [x] Development toolchain, independent-host USB detection, serial and factory recovery route (actual restore untested).
- [x] First custom display, pinned rebuild and partition audit.
- [x] Opt-in authenticated LAN OTA; wrong password rejection, alternate/reverse slot transitions and repeated successful updates.
- [x] Guarded PowerShell sync/build/deploy workflow; happy path and real dirty-tree rejection verified.
- [x] SHT4x indoor and Ruuvi RAWv2 outdoor temperature/RH/local pressure; sustained original 60-second weather MVP.
- [x] Static four-tone engraved almanac, live mode 2, ten-minute refresh and revised mode 3.
- [x] Roman month/Arabic day, live serif readings, antialiased pressure needle, approximate local sunrise/sunset AM/PM.
- [x] Six-state battery candle (working display observed; critical behaviour and charge accuracy still pending).
- [x] Twelve-state locally calculated moon phase and eight captions; physical new-to-waxing transition observed.
- [x] Explore Quietly Organic alternatives; human chose engraved almanac instead.
- [x] V1 four-image forecast carousel and simplified V2 hardware evaluation; V3 prepared.

## Active — forecast panel only
- [ ] Pass A: repair forecast scaffold (banner/title scale, blank shoulder rectangles, cropped top/bottom cartouche remnants); verify native protected pixels and hardware, approve and lock master/masks. See FORECAST_PREVIEW.md execution brief.
- [ ] Pass B: refine fine late-spring broken-cloud illustration only within its mask; improve engraved texture, legibility, tonal balance and panel unity. Approve native/hardware baseline before additional variants.
- [ ] Build matching sun, overcast and rain/storm variants, then other seasons (late spring = 15 Apr–31 May). Keep same viewpoint and invariant frame; test native four-tone output.
- [ ] Implement real forecast retrieval/caching/expiry and concise deterministic prose, with appropriate artwork selection, data attribution and truthful unavailable state. See FORECAST_PREVIEW.md.
- [ ] Verify forecast end to end without regressions in any completed panel.

## Next — final remaining almanac panel
- [ ] Garden/seasonal advice and hazard cartouche: seasonal planting/natural history in ordinary conditions, forecast-derived frost/ice, UV, fog, heavy rain, wind/thunder advisories when relevant; no imperative modern alert language. Complete separately, after forecast; approve and lock invariant scaffold before varying artwork and prose.

## Deferred verification and optional enhancements
- [ ] Verify offline Wi-Fi failure/reconnection, stale data transition, extended stability and first BLE acquisition; no automatic rollback claim.
- [ ] Deliberately exercise wrong-revision and failed-build guard rejection without upload.
- [ ] Independent solar-time accuracy checks, battery voltage estimate and critical candle behaviour without deliberate deep discharge.
- [ ] Local asset retention/reproducibility improvements by agreement; preserve exact artwork versions and hashes.
- [ ] Four-tone partial refresh feasibility, RTC/offline cold-start time, power optimisation/deep sleep.
- [ ] Weekday, history/trends/SD storage, more sensors, configuration UI.
- [ ] Human-led wooden frame and wall mounting.
- [ ] Optional page navigation, calendar summaries with privacy-preserving authentication, RSS/news.

Do not reopen completed panels for unrelated feature development. Prioritise the active panel and actual hardware evidence.
