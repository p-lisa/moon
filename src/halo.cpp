#include "halo.h"
#include "display.h"


void drawHalo() {
    frame.fillScreen(0); // remplit de noir pour effacer image precedente
    const uint32_t now = millis();

    // --- timing and arc positions ---
    const float orbitPhase = (now % 32000u) * (2.f * PI / 32000.f); // angle de rotation du halo

    constexpr uint32_t periods[] = {8700, 11900, 14300, 10200}; // pulsation duration for each arc
    constexpr int starts[] = {18, 106, 198, 286};
    constexpr int lengths[] = {48, 24, 48, 24};

    // --- draw the 4 arcs ---
    for (int i = 0; i < 4; ++i) { // for eahc arc

        // -- pulsation --
        // now % periods[i]: position in the cycle
        // 2.f * PI / periods[i]: convertion to radius/millis
        // 1.7f * i: initial offset to avoid synchronising all arcs
        const float phase = (now % periods[i]) * (2.f * PI / periods[i]) + 1.7f * i;
        float intensity = 1.f + .13f * sinf(phase); // sinus fct for pulsing intensity

        // -- fade one arc out and back over 2,8s every 19s --
        const uint32_t window = now % 19000; // 19s cycle
        // (i == int((now / 19000) % 4): first 19s, it's arc 0, then it will be arc 1... 
        if (i == int((now / 19000) % 4) && window >= 8100 && window < 10900) {
            const float fade = min(1.f, abs(int(window) - 9500) / 1200.f);
            intensity *= fade * fade * (3.f - 2.f * fade); // smoothstep math function
        }

        // -- choose arc colour --
        // depends on pulsating intensity
        uint16_t orbitInk;
        if (i % 2 == 0) {
            orbitInk = rgb565(225 * intensity, 16 * intensity, 139 * intensity);
        } else {
            orbitInk = rgb565(225 * intensity, 14 * intensity, 72 * intensity);
        }

        // -- draw the arc pixel by pixel --
        const float oscillation = .018f * sinf(phase); // small oscill for more organic mov

        for (int d = 0; d <= lengths[i]; ++d) { // fo through the arc degree by degree
            const auto angle = (starts[i] + d) * (PI / 180.f); // angle to radian
            // position of pixel on the arc + global rotation of the halo + oscillation
            const float a = angle + orbitPhase + oscillation; 

            // center in (64,63)
            const int x = 64 + int(roundf(56 * cosf(a)));
            const int y = 63 + int(roundf(56 * sinf(a)));

            frame.drawPixel(x, y, orbitInk);
        }
    }

    // --- star positions and twinkle ---
    struct Star {
        int x, y;
        uint32_t period, offset; // period: duration of a twinling cycle in millis
    };

    constexpr Star stars[] = {{18, 24, 7300, 0},
                              {108, 18, 9100, 2300},
                              {115, 82, 6700, 4100},
                              {26, 108, 11300, 5800},
                              {85, 119, 8500, 1200}};

    // --- draw the stars ---
    for (const Star &s : stars) { // for each of the 5 stars:
        const float phase = ((now + s.offset) % s.period) * (2.f * PI / s.period);
        const float wave = .5f + .5f * cosf(phase);
        const float glow = wave * wave * wave; // wave to cube to have luminus peak shorter and brighter

        if (glow < .10f) continue; // if luminosity under 10%, then continue to next star

        const uint16_t ink = rgb565(int(255 * glow), int(174 * glow), int(224 * glow));
        frame.drawPixel(s.x, s.y, ink);

        // -- add the rays around the star //  
        if (glow > .72f) { // if luminosity over 72%
            const uint16_t edge = rgb565(int(180 * glow), int(49 * glow), int(158 * glow));
            frame.drawFastVLine(s.x, s.y - 2, 5, edge);
            frame.drawFastHLine(s.x - 1, s.y, 3, edge);
            frame.drawPixel(s.x, s.y, ink);
        }
    }
}
