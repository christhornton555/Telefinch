# Forecast panel — artwork work in progress

Updated 10 December 2026. **No live forecast yet.** Current work: approve the late-spring fine day with broken clouds (15 April–31 May) baseline on hardware. Only then develop weather and seasonal variants. Keep other panels and existing ten-minute schedule unchanged.

## Design and evidence

- V1: four-state carousel, broken cloud, overcast, rain, sunshine, ten-minute rotation; all four physically photographed. Detailed pastoral engraving too busy at native scale; banner small/off-centre. Source commit `128d4b74197f3b55c5e2473604c776157d5c6307`.
- V2: stationary simplified baseline, larger finch/nest/flowers/stonework, better layout and legibility confirmed by photo. Flat areas too graphic, small ribbon, mismatched cartouche and rule, residual top line.
- V3: stationary baseline uses same simplified composition with more hatching/stippling, revised centred ribbon, original cartouche and matching decorative rule copied from garden panel; prepared/encoding checked, physical result not yet reported. Do not infer installation from download or "OK, good".
- Fixed composition: blossoming tree, two eggs/nest, finch on wall, two stone gateposts and open path, grass, flowers, river and hills. No additional objects. Right-side whitespace for prose; consistent banner, frame and rule. Aim for engraving-like lines at actual 800×480, not a dense reduction of a large image.
- All previews retain "Forecast not yet available." and ignore date/weather. V1 late-spring weather variants: overcast finch feeding near right gatepost, two eggs visible; rain finch shelters eggs, flowers close, dark rainclouds; sunshine distant flying finch. Reuse concept, not unapproved V1 art, once V3 or successor approved.

## Native tile and source contract

Mode 3 / almanac2; `include/almanac_forecast.h` overlays rectangle x=16, y=348, w=360, h=116 with four packed 2-bit tiles (10,440 bytes each, 41,760 total). Logical shades black=0, dark=1, light=2, white=3; MSB-first four pixels per byte. Existing renderer handles plane encoding. No extra framebuffer. `Rotation` uses sample milliseconds, advances at ten-minute boundaries, wraps after four; early battery redraws don't force advancement. V2/V3 duplicate identical tile in every slot; no code changes. Maintain template outside panel pixel-for-pixel. Use native preview, check encoding round-trip and header compilation; inspect actual display before approving. No modifications to existing shared runtime, other panels or partitions.

## Local assets — keep exact bytes and backups

All headers below are ignored in Git. These are hashes of supplied artifacts, not an inspection of the user's PC. Keep files in a private backup outside Git, along with approved source images and preview PNGs; do not expose secrets or firmware binaries. Git alone cannot reconstruct a full build. The latest V3 ZIP contains the header (named almanac_forecast.local.h inside ZIP) and native/full previews. Standalone V3 header is named almanac_forecast_v3.local.h; rename when installed. Retain V1 and V2 backups rather than overwrite without recovery.

| Asset | SHA256 |
|---|---|
| almanac_preview.local.h (mode 1) | 0cdf730c4721b47f47d44500c8487e41ec0e7f0354d5396c21a0379d57a06195 |
| almanac_live.local.h (mode 2) | 67092bea085b5b273b3b1fca130010887897f295ea722bd964e0ed51a8af2343 |
| almanac_v2.local.h (mode 3 base) | d0d7797cf42b8c817b41829b55ffaf51f2fbdd25d09a7d9ff0f9e68f7b3305f6 |
| almanac_moon.local.h (mode 3) | 82e107ea3c72e5ed3ba33ffb14cd56940579745136260c2773c19fa00fc9fd7e |
| almanac_forecast.local.h (V1 carousel) | ee9572732ab9158a431b0f39d22ed8ae15c0344cf34b9aa2a978afdac0a0ae74 |
| almanac_forecast_v2.local.h (stationary) | 47b24c429d136ca75a57823fd886eaf96fc49b68407937748523b155aec14971 |
| almanac_forecast_v3.local.h (stationary) | 88c512d9125585df19a7e2bae47005b32ab699e943cb3dcd94ea661cddfe737a |

Mode 3 now requires the base, moon and forecast headers plus ignored secrets.h. Never overwrite secrets or unrelated local artwork. Use the guarded workflow and hash-checked copy example in HANDOVER.md. To restore V1 or V2, copy the matching backup over include/almanac_forecast.local.h, verify hash, use current intended main SHA and -ExpectedMode almanac2. For other modes see ALMANAC_PREVIEW.md.

## Future live forecast (proposed, not implemented)

Open-Meteo preferred initially for personal use; verify current documentation, attribution and licence before coding. Reuse configured coordinates privately, HTTPS certificate validation, fetch hourly, cache timestamped forecast, proposed six-hour expiry with explicit unavailable/stale state. Rolling 12-hour outlook, strongest emphasis next four hours; deterministic weather category and prose (roughly three italic serif lines) grounded in forecast and uncertainty. No LLM. No fabricated forecast. Preserve offline sensor/date/lunar functionality when forecast fails. Consider temperature, precipitation probability, cloud cover, wind/gusts, visibility, snow, UV and dew point for later hazard advisories. Seasonal selection and all weather mappings to be agreed after art baseline.

## Patch fallback (historical successful route)

Connector returned generic internal errors on 10 December; local patch prepared against exact 44e8ce32b1003408846298b5d04c2cb9cdd0692c, checked with git apply --check before application, then committed by human and pushed. Connector recovered. This patch is historical, do NOT apply it again to current main. For any future reviewed patch, use exact expected base SHA, clean tree, git apply --check, git apply, inspect git diff and status, stage only intended files, commit/push; stop on any failure. Do not stage local artwork/secrets. Missing author identity was corrected on rebuilt PC; the wrapper blocked the dirty-tree deployment attempt. Example (future patch path and BASE_SHA are placeholders):

```powershell
git pull --ff-only
if ($LASTEXITCODE -ne 0) { throw "Pull failed" }
if ((git rev-parse HEAD) -ne 'BASE_SHA') { throw "Unexpected revision" }
if (git status --porcelain) { throw "Local changes present" }
git apply --check "PATH_TO_REVIEWED_PATCH"
if ($LASTEXITCODE -ne 0) { throw "Patch check failed" }
git apply "PATH_TO_REVIEWED_PATCH"
if ($LASTEXITCODE -ne 0) { throw "Patch failed" }
git diff
git status --short
# Review and stage only explicitly intended tracked files; commit and push.
# Stop if either command fails; use exact resulting revision for guarded deployment.
```
