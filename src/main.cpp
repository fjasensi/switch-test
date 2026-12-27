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

    // 1. Detectar cambios físicos
    if (pressed != previousPressed) {
        lastChangeTime = millis();
    }

    // 2. Comprobar cuánto tiempo lleva estable
    if (millis() - lastChangeTime >= DEBOUNCE_MS) {

        // 3. Detectar cambio estable
        if (stablePressed != pressed) {
            stablePressed = pressed;

            // 4. Actuar solo cuando es una pulsación real
            if (stablePressed) {
                ledOn = !ledOn;
                digitalWrite(LED_PIN, ledOn ? LOW : HIGH);
            }
        }    
    }
    
    // 5. Recordar la lectura física
    previousPressed = pressed;
}