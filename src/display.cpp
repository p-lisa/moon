#include "display.h"
#include <SPI.h>
#include <Adafruit_SSD1351.h>

    //  gems.cpp    halo.cpp    messages.cpp
    //      │           │            │
    //      └───────────┼────────────┘
    //                  ▼
    //        ┌─────────────────┐
    //        │      frame      │
    //        │   128 × 128 px  │
    //        │   RAM of Pico   │
    //        └────────┬────────┘
    //                 │
    //            sendFrame()
    //                 │
    //                 ▼
    //        ┌─────────────────┐
    //        │       oled      │
    //        │  Communication  │
    //        │       SPI       │
    //        └────────┬────────┘
    //                 │
    //                 ▼
    //          physical screen

namespace {
// Pico W physical pins 12 (CS), 14 (SCL), 15 (SDA), 16 (RES), 17 (DC).
constexpr int csPin    = 9;
constexpr int clockPin = 10;
constexpr int dataPin  = 11;
constexpr int resetPin = 12;
constexpr int dcPin    = 13;

Adafruit_SSD1351 oled(128, 128, &SPI1, csPin, dcPin, resetPin);
}

// this is a global obj that drawHalo(), drawCenterGem() and drawMessage() will use
GFXcanvas16 frame(128, 128);

void setupDisplay() {
    SPI1.setRX(NOPIN);
    SPI1.setSCK(clockPin);
    SPI1.setTX(dataPin);

    oled.begin(displayHz);

    uint8_t contrast = 0x0F;

    // sendCommand() fct is like:
    // void sendCommand(
    //     uint8_t commandByte,
    //     uint8_t *data,
    //     uint8_t numDataBytes // cmb d'octets lire à l'adresse data
    // );

    oled.sendCommand(SSD1351_CMD_CONTRASTMASTER, &contrast, 1);

    frame.setTextWrap(false);
}

void sendFrame() {
    uint16_t *pixels = frame.getBuffer(); // returns the memory addr of the 1 pixel of the img in frame

    // Send one continuous 8-bit SPI burst
    // Every pixel is redrawn next frame
    for (int i = 0; i < 128*128; ++i) pixels[i] = __builtin_bswap16(pixels[i]);

    oled.startWrite(); // CS to low, open communication SPI
    
    oled.setAddrWindow(0, 0, 128, 128); // define screen zone to write to: x, y, largeur, hauteur

    // frame.getBuffer(): addr of 1st pixel
    // writePixels(addr 1er pixel, nb of pixels to send, wait for end of transmission, bytes are already in the right order)
    oled.writePixels(frame.getBuffer(), 128*128, true, true);
    
    oled.endWrite(); // CS to high
}
