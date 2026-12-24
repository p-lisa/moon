#pragma once
#include <Arduino.h>
#include <Adafruit_GFX.h>

extern GFXcanvas16 frame;

constexpr uint32_t displayHz = 4000000;

void setupDisplay();
void sendFrame();

// Used to convert from rgb888 to rgb565:
constexpr uint16_t rgb565(uint8_t r, uint8_t g, uint8_t b) {
    return ((r & 0xF8) << 8) | ((g & 0xFC) << 3) | (b >> 3);
}
