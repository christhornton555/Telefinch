#pragma once
#include <stdint.h>
#include <stddef.h>

// Manufacturer field includes the little-endian company ID, then RAWv2.
struct RuuviReading {
    float temperature;
    float humidity;
    float pressureHpa;
    uint32_t receivedMs;
};

inline uint16_t ruuviWord(const uint8_t* p) {
    return (uint16_t(p[0]) << 8) | p[1];
}

inline bool decodeRuuvi(const uint8_t* data, size_t length,
                        const uint8_t* target, RuuviReading& reading) {
    if (!data || !target || length != 26 ||
        data[0] != 0x99 || data[1] != 0x04 || data[2] != 5) return false;
    for (size_t i = 0; i < 6; ++i) {
        if (data[20+i] != target[i]) return false;
    }
    const uint16_t t = ruuviWord(data+3);
    const uint16_t h = ruuviWord(data+5);
    const uint16_t p = ruuviWord(data+7);
    if (t == 0x8000 || h > 40000 || p == 0xffff) return false;
    const int32_t signedT = t >= 0x8000 ? int32_t(t)-65536 : int32_t(t);
    reading.temperature = signedT * 0.005f;
    reading.humidity = h * 0.0025f;
    reading.pressureHpa = (uint32_t(p)+50000U) / 100.0f;
    return true;
}
