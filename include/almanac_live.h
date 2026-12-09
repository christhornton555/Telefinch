#pragma once
#include <Arduino.h>
#include <esp_heap_caps.h>
#include <math.h>
#include <time.h>
#include <string.h>
#if TELEFINCH_ALMANAC_PREVIEW == 3
#include "almanac_v2.local.h"
#else
#include "almanac_live.local.h"
#endif

// Approximate standard-horizon solar events, NOAA general solar equations.
// https://gml.noaa.gov/grad/solcalc/solareqns.PDF
// Longitude east-positive. Date is the configured local calendar date.
namespace almanac_live {
static constexpr size_t planeSize=48000;
static uint8_t* frame=nullptr;

inline bool beginFrame() {
    if(!frame) frame=(uint8_t*)heap_caps_malloc(2*planeSize,MALLOC_CAP_SPIRAM|MALLOC_CAP_8BIT);
    if(!frame) return false;
    memcpy(frame,almanac_art::base0,planeSize);
    memcpy(frame+planeSize,almanac_art::base1,planeSize);
    return true;
}
inline void pixel(int x,int y,uint8_t level) {
    if(x<0||x>=800||y<0||y>=480) return;
    size_t i=y*100+x/8;
    uint8_t mask=0x80>>(x%8), enc=3-level;
    for(int b=0;b<2;++b) {
        uint8_t& dest=frame[i+b*planeSize];
        if(enc&(1<<b)) dest|=mask; else dest&=~mask;
    }
}
inline const almanac_art::Glyph* glyph(const almanac_art::Glyph* font,char c) {
    const char* p=strchr(almanac_art::alphabet,c);
    return p?font+(p-almanac_art::alphabet):nullptr;
}
inline bool text(const char* str,int x0,int y0,int x1,int y1) {
    const almanac_art::Glyph* fonts[]={almanac_art::font27,almanac_art::font23,
        almanac_art::font19,almanac_art::font17,almanac_art::font15};
    for(auto font:fonts) {
        int w=0,h=0;
        for(const char* c=str;*c;++c) {
            const auto* g=glyph(font,*c);
            if(!g) return false;
            w+=g->w; if(g->h>h) h=g->h;
        }
        if(w>x1-x0||h>y1-y0) continue;
        int x=x0+(x1-x0-w)/2,y=y0+(y1-y0-h)/2;
        for(const char* c=str;*c;++c) {
            const auto* g=glyph(font,*c);
            for(int yy=0;yy<g->h;++yy) for(int xx=0;xx<g->w;++xx) {
                uint8_t v=g->pixels[yy*g->w+xx];
                if(v) pixel(x+xx,y+yy,3-v);
            }
            x+=g->w;
        }
        return true;
    }
    return false;
}
inline void field(const char* str,int x0,int y0,int x1,int y1) {
    if(!text(str,x0,y0,x1,y1)) text("--",x0,y0,x1,y1);
}
inline void pointer(float pressure) {
    // Decorative local-pressure dial, not a weather prediction.
    double a=(-155.0+130.0*constrain((pressure-970.0f)/80.0f,0.0f,1.0f))*PI/180.0;
    for(int i=3;i<=30;++i) {
        int x=lround(338+i*cos(a)),y=lround(224+i*sin(a));
        pixel(x,y,0);pixel(x+1,y,0);
    }
}
inline bool solarTimes(time_t now,double lat,double lon,char (&rise)[6],char (&set)[6]) {
    strcpy(rise,"--:--");strcpy(set,"--:--");
    if(now<1704067200LL||!isfinite(lat)||!isfinite(lon)||fabs(lat)>=90||fabs(lon)>180) return false;
    struct tm local{},utc{};
    if(!localtime_r(&now,&local)||!gmtime_r(&now,&utc)) return false;
    const int year=local.tm_year+1900;
    const int days=(year%4==0&&(year%100!=0||year%400==0))?366:365;
    double g=2.0*PI*local.tm_yday/days;
    double e=229.18*(0.000075+0.001868*cos(g)-0.032077*sin(g)-0.014615*cos(2*g)-0.040849*sin(2*g));
    double d=0.006918-0.399912*cos(g)+0.070257*sin(g)-0.006758*cos(2*g)+0.000907*sin(2*g)-0.002697*cos(3*g)+0.00148*sin(3*g);
    double phi=lat*PI/180.0;
    double c=cos(90.833*PI/180.0)/(cos(phi)*cos(d))-tan(phi)*tan(d);
    if(c<-1||c>1) return false;
    double ha=acos(c)*180.0/PI;
    double noon=720.0-4.0*lon-e;
    time_t midnight=now-now%86400;
    if(local.tm_year>utc.tm_year||(local.tm_year==utc.tm_year&&local.tm_yday>utc.tm_yday)) midnight+=86400;
    if(local.tm_year<utc.tm_year||(local.tm_year==utc.tm_year&&local.tm_yday<utc.tm_yday)) midnight-=86400;
    time_t events[]={midnight+(time_t)llround((noon-4*ha)*60.0),
                     midnight+(time_t)llround((noon+4*ha)*60.0)};
    char* out[]={rise,set};
    for(int i=0;i<2;++i) {
        time_t rounded=events[i]+30;
        struct tm t{};
        if(!localtime_r(&rounded,&t)||strftime(out[i],6,"%H:%M",&t)!=5) {
            strcpy(rise,"--:--");strcpy(set,"--:--");return false;
        }
    }
    return true;
}

#if TELEFINCH_ALMANAC_PREVIEW == 3
static_assert(almanac_art::layoutVersion==2,"Incorrect artwork header");
static_assert(sizeof(almanac_art::base0)==planeSize&&sizeof(almanac_art::base1)==planeSize,"Invalid artwork planes");
inline uint8_t levelAt(int x,int y) {
    const size_t i=y*100+x/8;
    const uint8_t m=0x80>>(x%8);
    return 3-(((frame[i]&m)?1:0)+((frame[i+planeSize]&m)?2:0));
}
inline void smoothPointer(float pressure) {
    const double angle=(-165.0+150.0*constrain((pressure-970.0f)/80.0f,0.0f,1.0f))*PI/180.0;
    const double ux=cos(angle),uy=sin(angle);
    for(int y=190;y<240;++y) for(int x=295;x<380;++x) {
        int coverage=0;
        for(int j=0;j<4;++j) for(int i=0;i<4;++i) {
            const double dx=x+(i+0.5)/4.0-337.5,dy=y+(j+0.5)/4.0-231.5;
            const double t=dx*ux+dy*uy,v=fabs(-dx*uy+dy*ux);
            if(t>=6&&t<=36&&v<=1.35*(36-t)/30+0.15) ++coverage;
        }
        if(coverage) pixel(x,y,(levelAt(x,y)*(16-coverage)+8)/16);
    }
}
inline void candle(int stage) {
    if(stage<0||stage>5) return;
    const uint8_t* tile=almanac_art::candles[stage];
    for(int y=0;y<almanac_art::candleH;++y) for(int x=0;x<almanac_art::candleW;++x) {
        const int i=y*almanac_art::candleW+x;
        pixel(almanac_art::candleX+x,almanac_art::candleY+y,(tile[i/4]>>(6-2*(i%4)))&3);
    }
}
inline void dateFields(time_t now) {
    const char* months[]={"I","II","III","IV","V","VI","VII","VIII","IX","X","XI","XII"};
    struct tm local{};
    char day[4]="--";
    const char* month="--";
    if(now>=1704067200LL&&localtime_r(&now,&local)&&local.tm_mon>=0&&local.tm_mon<12&&local.tm_mday>=1&&local.tm_mday<=31) {
        month=months[local.tm_mon];snprintf(day,sizeof(day),"%d",local.tm_mday);
    }
    field(month,129,27,188,60);field(day,619,27,661,60);
}
inline void clock12(const char* raw,char (&result)[10]) {
    int hour=-1,minute=-1;
    if(sscanf(raw,"%d:%d",&hour,&minute)!=2||hour<0||hour>23||minute<0||minute>59) {
        strcpy(result,"--:--");return;
    }
    snprintf(result,sizeof(result),"%d:%02d %s",hour%12?hour%12:12,minute,hour<12?"AM":"PM");
}
#endif

} // namespace almanac_live
