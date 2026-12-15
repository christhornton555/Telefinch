# Forecast panel — artwork work in progress

Updated 15 December 2026. **No live forecast yet.** Pass A is approved and locked. Pass B resumes when the human supplies high-resolution weather illustrations. The accepted fine day with broken cloud (15 April–31 May) is the reference scene. Keep other panels and the existing ten-minute schedule unchanged.

## Design and evidence

- V1: four-state carousel, broken cloud, overcast, rain, sunshine, ten-minute rotation; all four physically photographed. Detailed pastoral engraving too busy at native scale; banner small/off-centre. Source commit `128d4b74197f3b55c5e2473604c776157d5c6307`.
- V2: stationary simplified baseline, larger finch/nest/flowers/stonework, better layout and legibility confirmed by photo. Flat areas too graphic, small ribbon, mismatched cartouche and rule, residual top line.
- V3: stationary baseline uses same simplified composition with more hatching/stippling, revised centred ribbon, original cartouche and matching decorative rule copied from garden panel; prepared/encoding checked, at that checkpoint physical acceptance was not established. Pass A superseded V3 as the reference.
- Fixed composition: blossoming tree, two eggs/nest, finch on wall, two stone gateposts and open path, grass, flowers, river and hills. No additional objects. Right-side whitespace for prose; consistent banner, frame and rule. Aim for engraving-like lines at actual 800×480, not a dense reduction of a large image.
- All previews retain "Forecast not yet available." and ignore date/weather. V1 late-spring weather variants: overcast finch feeding near right gatepost, two eggs visible; rain finch shelters eggs, flowers close, dark rainclouds; sunshine distant flying finch. Reuse concept, not unapproved V1 art, only where consistent with the accepted Pass A reference.

## Telefinch 002 — approved layout and illustration workflow

The human accepted the repaired scaffold on the physical display. Its symmetrical ribbon, frame, rules, type and prose layout are fixed. The fine late-spring scene shown in the accepted layout is the reference for the variants. The supplied Pass A header and deployment revision are recorded below; the installed local bytes were not independently checked.

### Separate the invariant scaffold from variable content

| Invariant after approval | Variable within agreed masks |
|---|---|
| Outer panel/cartouche frame, corner treatment, perimeter hatching and rules | Landscape illustration and seasonal/weather storytelling |
| FORECAST OUTLOOK ribbon shape, position, lettering size/weight and consistent surrounding texture | Forecast prose, using a fixed text region and typography |
| Illustration/text area geometry, spacing, layering and bottom decorative rule | The weather/season selected and the actual forecast values/text |

Use the approved native scaffold and the illustration mask, not a recreation from a screenshot. Confirm the exact local master and mask before compositing. Keep them, the source art and their hashes in private backups. The prose mask is separate and is not writable during illustration work.

### Pass A — complete

Structural cleanup is closed. Do not alter the ribbon, cartouche or other protected pixels unless the human explicitly reopens the layout.

### Pass B — controlled weather variants (active)

Initial generative edits changed fixed landmarks and lost details such as the nest and two eggs. The human will create high-resolution illustrations in a tool with more control. Keep the illustration separate from type and framing, with a consistent canvas, crop, viewpoint and scale. Preserve the tree, nest/two eggs, wall, gateposts, path, river and hills. Start with cloudy: move the finch to the right-hand gatepost and close the flowers slightly. Follow with sunny and rain, one variant at a time. Seasonal work comes after the late-spring set.

For each supplied image, resize and convert to four tones deterministically, then composite inside the illustration mask only. Check exact pixel equality outside the mask, including the existing prose placeholder and the rest of the dashboard. Review the native-size preview for legibility, verify the encoded tile, and use the guarded OTA process for human review on the display. Do not use generative edits for resizing or compositing unless the human asks.

### Pass C — live data

Implement live retrieval, artwork selection and forecast prose separately once the visual baseline and variant workflow are settled. Keep "Forecast not yet available." until real forecast data exists.

### Reuse for final garden/advisory panel

After forecast completion, apply the same scaffold/content separation to the more ambitious garden/advisory panel: identify and approve invariant frame, ribbon, type and layout first, then define variable artwork and seasonal advice/hazard content regions and their selection logic. Do not design or change that panel now. Its detailed brief will be agreed when it becomes active.

## Native tile and source contract

Mode 3 / almanac2; `include/almanac_forecast.h` overlays rectangle x=16, y=348, w=360, h=116 with four packed 2-bit tiles (10,440 bytes each, 41,760 total). Logical shades black=0, dark=1, light=2, white=3; MSB-first four pixels per byte. Existing renderer handles plane encoding. No extra framebuffer. `Rotation` uses sample milliseconds, advances at ten-minute boundaries, wraps after four; early battery redraws don't force advancement. V2/V3 and Pass A duplicate the same tile in every slot; no code changes. Maintain template outside panel pixel-for-pixel. Use native preview, check encoding round-trip and header compilation; inspect actual display before approving. No modifications to existing shared runtime, other panels or partitions.

## Local assets — keep exact bytes and backups

All headers below are ignored in Git. These are hashes of supplied artifacts, not an inspection of the user's PC. Keep files in a private backup outside Git, along with approved source images and preview PNGs; do not expose secrets or firmware binaries. Git alone cannot reconstruct a full build. The historical V3 ZIP contains the header (named almanac_forecast.local.h inside ZIP) and native/full previews. Standalone V3 header is named almanac_forecast_v3.local.h; rename when installed. Retain V1 and V2 backups rather than overwrite without recovery.

| Asset | SHA256 |
|---|---|
| almanac_preview.local.h (mode 1) | 0cdf730c4721b47f47d44500c8487e41ec0e7f0354d5396c21a0379d57a06195 |
| almanac_live.local.h (mode 2) | 67092bea085b5b273b3b1fca130010887897f295ea722bd964e0ed51a8af2343 |
| almanac_v2.local.h (mode 3 base) | d0d7797cf42b8c817b41829b55ffaf51f2fbdd25d09a7d9ff0f9e68f7b3305f6 |
| almanac_moon.local.h (mode 3) | 82e107ea3c72e5ed3ba33ffb14cd56940579745136260c2773c19fa00fc9fd7e |
| almanac_forecast.local.h (V1 carousel) | ee9572732ab9158a431b0f39d22ed8ae15c0344cf34b9aa2a978afdac0a0ae74 |
| almanac_forecast_v2.local.h (stationary) | 47b24c429d136ca75a57823fd886eaf96fc49b68407937748523b155aec14971 |
| almanac_forecast_v3.local.h (stationary) | 88c512d9125585df19a7e2bae47005b32ab699e943cb3dcd94ea661cddfe737a |
| almanac_forecast_pass_a.local.h (approved scaffold; stationary) | a64a3b2a748c75d338afbc010420fd83d99047b7041dc46839d1c26df52bbecf |

Pass A deployment instructions targeted source revision `5c25af2bd62151ba82dac3f5ae9d70dfef73b312`. The hash identifies the supplied header, not an independent read of the device or a hash of the master/masks. Verify and archive the exact approved local assets before the next integration.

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
