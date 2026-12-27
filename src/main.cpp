#include <Arduino.h>

constexpr uint8_t SWITCH_PIN = 4;
constexpr uint8_t LED_PIN = 17;
constexpr unsigned long DEBOUNCE_MS = 20;

bool previousPressed = false;
bool ledOn = false;
bool stablePressed = false;

unsigned long lastChangeTime = 0;


void setup() {
    pinMode(SWITCH_PIN, INPUT_PULLUP);
    pinMode(LED_PIN, OUTPUT);

    digitalWrite(LED_PIN, HIGH);
}

void loop() {
    bool pressed = digitalRead(SWITCH_PIN) == LOW;

    // 1. Restart the debounce timer when the raw input changes.
    if (pressed != previousPressed) {
        lastChangeTime = millis();
    }

    // 2. Wait for the input to stay steady through the debounce interval.
    if (millis() - lastChangeTime >= DEBOUNCE_MS) {

        // 3. Update the debounced state when it changes.
        if (stablePressed != pressed) {
            stablePressed = pressed;

            // 4. Toggle the LED only on a press.
            if (stablePressed) {
                ledOn = !ledOn;
                digitalWrite(LED_PIN, ledOn ? LOW : HIGH);
            }
        }    
    }
    
    // 5. Save the raw reading for the next iteration.
    previousPressed = pressed;
}