#pragma once
#include <math.h>
#include <time.h>
#include <stdint.h>
#include "almanac_moon.local.h"

// Truncated lunar longitude series (Meeus, Astronomical Algorithms ch. 47)
// and solar equation of centre (ch. 25). UTC is sufficient at this resolution.
// Directional elongation, not a constant mean lunar-month clock.
namespace almanac_moon {
inline double wrap(double deg) {
    deg=fmod(deg,360.0);
    return deg<0?deg+360.0:deg;
}
inline double sind(double deg) { return sin(wrap(deg)*0.017453292519943295); }
inline double elongation(time_t now) {
    const double t=(double(now)/86400.0+2440587.5-2451545.0)/36525.0;
    const double d=wrap(297.8501921+445267.1114034*t-0.0018819*t*t);
    const double m=wrap(357.5291092+35999.0502909*t-0.0001536*t*t);
    const double mp=wrap(134.9633964+477198.8675055*t+0.0087414*t*t);
    const double f=wrap(93.2720950+483202.0175233*t-0.0036539*t*t);
    const double moon=6.289*sind(mp)+1.274*sind(2*d-mp)+0.658*sind(2*d)
        +0.214*sind(2*mp)-0.185*sind(m)-0.114*sind(2*f)
        +0.059*sind(2*d-2*mp)+0.057*sind(2*d-m-mp)
        +0.053*sind(2*d+mp)+0.046*sind(2*d-m)
        -0.041*sind(m-mp)-0.035*sind(d)-0.030*sind(m+mp);
    const double sun=(1.914602-0.004817*t-0.000014*t*t)*sind(m)
        +(0.019993-0.000101*t)*sind(2*m)+0.000289*sind(3*m);
    return wrap(d+moon-sun);
}
inline int stage(time_t now) {
    if(now<1704067200LL) return 12; // clock unavailable: blank disc + existing placeholder
    return int(floor((elongation(now)+15.0)/30.0))%12;
}
static_assert(almanac_moon_art::layoutVersion==2,"Incorrect moon artwork layout");
static_assert(sizeof(almanac_moon_art::disc[0])*4==almanac_moon_art::discW*almanac_moon_art::discH,"Invalid lunar tile");
static_assert(sizeof(almanac_moon_art::caption[0])*4==almanac_moon_art::captionW*almanac_moon_art::captionH,"Invalid lunar caption");
inline void tile(const uint8_t* data,int x0,int y0,int w,int h) {
    for(int y=0;y<h;++y) for(int x=0;x<w;++x) {
        const int i=y*w+x;
        almanac_live::pixel(x0+x,y0+y,(data[i/4]>>(6-2*(i%4)))&3);
    }
}
inline void draw(time_t now) {
    const int k=stage(now);
    using namespace almanac_moon_art;
    tile(disc[k],discX,discY,discW,discH);
    tile(caption[k],captionX,captionY,captionW,captionH);
}
} // namespace almanac_moon
