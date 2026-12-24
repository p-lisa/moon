#include "display.h"
#include "gems.h"
#include "halo.h"
#include "messages.h"

static void drawFrame(float gemAngle) {
    drawHalo();
    drawCenterGem(gemAngle);
    drawMessage();
    sendFrame();
}

void setup() {
    setupDisplay();
    frame.setTextColor(textPink);
}

void loop() {
    constexpr float fullTurn = 2 * PI; // 2 pi = 360 degrés
    constexpr float radiansPerFrame = 0.066366145f; // rotation speed
    static float angle = 0; // static: keep in memory the rotation position between calls

    drawFrame(angle);

    angle += radiansPerFrame;

    if (angle >= fullTurn) angle -= fullTurn; // substract full turn to keep angle between 0 and 2Pi

    delay(1);
}
