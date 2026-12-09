#pragma once
#include <Arduino.h>
// Seeed E1001 battery ADC and published voltage-to-charge curve:
// https://wiki.seeedstudio.com/reterminal_e10xx_with_arduino_peripherals/
// https://wiki.seeedstudio.com/reterminal_e10xx_with_esphome_advanced/
// Approximate voltage-based state of charge, not a precise fuel gauge.
namespace almanac_battery {
inline int percentage(int mv) {
    if(mv<2800||mv>4500) return -1;
    static constexpr int voltages[]={3270,3300,3410,3490,3580,3680,3750,3800,3850,3910,3960,4150};
    static constexpr int percents[]={0,5,10,20,30,40,50,60,70,80,90,100};
    if(mv<=voltages[0]) return 0;
    for(size_t i=1;i<sizeof(voltages)/sizeof(voltages[0]);++i)
        if(mv<=voltages[i]) return percents[i-1]+(mv-voltages[i-1])*(percents[i]-percents[i-1])/(voltages[i]-voltages[i-1]);
    return 100;
}
inline int stage(int pct) {
    if(pct<0||pct>100) return -1;
    return pct>=80?0:pct>=60?1:pct>=40?2:pct>=20?3:pct>=2?4:5;
}
inline int readMillivolts() {
    constexpr int enable=21,adc=1;
    pinMode(enable,OUTPUT);
    digitalWrite(enable,HIGH);
    analogReadResolution(12);
    analogSetPinAttenuation(adc,ADC_11db);
    delay(10);
    int samples[9];
    for(int i=0;i<9;++i) { samples[i]=analogReadMilliVolts(adc);delay(2); }
    digitalWrite(enable,LOW);
    for(int i=1;i<9;++i) {
        int v=samples[i],j=i;
        while(j>0&&samples[j-1]>v) { samples[j]=samples[j-1];--j; }
        samples[j]=v;
    }
    return samples[4]*2;
}
} // namespace almanac_battery
