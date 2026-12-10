#pragma once
#include <stdint.h>
#include "almanac_forecast.local.h"

// Temporary late-spring artwork carousel. No network or weather interpretation.
namespace almanac_forecast {
using namespace almanac_forecast_art;
static_assert(layoutVersion == 2, "Incorrect forecast artwork layout");
static_assert(x >= 0 && y >= 0 && x+w <= 800 && y+h <= 480, "Forecast tile outside display");
static_assert(w*h % 4 == 0 && sizeof(panels[0])*4 == w*h, "Incorrect forecast tile size");
static_assert(sizeof(panels)/sizeof(panels[0]) == 4, "Expected four forecast panels");

struct Rotation {
    uint32_t previous = 0;
    uint32_t offset = 0;
    bool started = false;
    unsigned stage(uint32_t sampleMs) {
        constexpr uint32_t interval = 600000UL;
        constexpr uint32_t cycle = 4*interval;
        if (!started) {
            started = true;
            previous = sampleMs;
        }
        // Unsigned difference handles millis() rollover. Early redraws do not
        // advance the artwork until the next ten-minute boundary.
        offset = (offset + (sampleMs-previous)%cycle)%cycle;
        previous = sampleMs;
        return offset/interval;
    }
};
inline void draw(uint32_t sampleMs) {
    static Rotation rotation;
    const auto* tile = panels[rotation.stage(sampleMs)];
    for (int yy=0; yy<h; ++yy) for (int xx=0; xx<w; ++xx) {
        const int i = yy*w+xx;
        almanac_live::pixel(x+xx,y+yy,(tile[i/4]>>(6-2*(i%4)))&3);
    }
}
} // namespace almanac_forecast
