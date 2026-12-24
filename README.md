# Queer Moon

Animation of a sun, heart and moon
On RPI Pico with 128x128 full colour OLED (SSD1351)

## Pins

| OLED | Pico GPIO |
| --- | --- |
| CS | GP9 |
| SCL / SCK | GP10 |
| SDA / MOSI | GP11 |
| RES | GP12 |
| DC | GP13 |

## Structure

| File | Role |
| --- | --- |
| `main.cpp` | Loop |
| `display.cpp` | Init and pin of OLED |
| `halo.cpp` | Animation background |
| `gems.cpp` | Sun, heart and moon animation |
| `catalog.h` | Text catalog |
| `messages.cpp` | Texts animations |
| `effects.cpp` | Interference effects |