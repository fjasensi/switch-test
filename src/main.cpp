#include <Arduino.h>
#include "Switch.h"

constexpr uint8_t SWITCH_PIN = 4;
constexpr uint8_t LED_PIN = 17;

bool ledOn = false;

Switch button(SWITCH_PIN);


void setup() {
    button.begin();
    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, HIGH);
}

void loop() {
    button.update();

    if (button.wasPressed()) {
        ledOn = !ledOn;
        digitalWrite(LED_PIN, ledOn ? LOW : HIGH);
    }
}