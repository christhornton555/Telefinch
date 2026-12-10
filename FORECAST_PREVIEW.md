# Late-spring forecast artwork preview

Temporary visual test only, not a live forecast. The four images are selected
late-spring (15 April–31 May) illustrations, but the preview ignores season and
weather. Mode 3 / almanac2 remains unchanged. The panel advances through broken
cloud, overcast, rain, sunshine, then repeats, starting at the first redraw and
using the existing ten-minute schedule. Early battery redraws do not force a
stage advance. Existing critical-battery refresh suppression remains unchanged.

Keep existing secrets and all previous artwork headers. Save the separately
supplied ignored `include/almanac_forecast.local.h` (SHA256 `ee9572732ab9158a431b0f39d22ed8ae15c0344cf34b9aa2a978afdac0a0ae74`).
Existing artwork template SHA256: d0d7797cf42b8c817b41829b55ffaf51f2fbdd25d09a7d9ff0f9e68f7b3305f6 (local header).
The four packed 360x116 tiles use 41,760 bytes of binary image data; no extra
framebuffer. Outer frame and placeholder text are retained from the existing
almanac; the approved fine-weather banner and text area are identical across
states. Source images cropped, resampled, sharpened and quantised to four grey
levels, with increased contrast for faint sun rays. Only the forecast panel is
written; the existing date, sensors, battery, lunar panel, solar calculations,
refresh cadence and OTA code are unchanged. No API calls or new libraries.

Current lunar build reported working by user (10 December 2026 photograph).
Preview assets checked against original base planes and round-trip decoded;
rotation and tile drawing tested in a host C++11 harness. Full ESP32 compile,
OTA deployment and physical legibility remain to be verified. This patch was
prepared against known lunar commit 44e8ce32b1003408846298b5d04c2cb9cdd0692c
because the GitHub connector was unavailable; verify the local revision before
applying. Do not overwrite unrelated user work.
