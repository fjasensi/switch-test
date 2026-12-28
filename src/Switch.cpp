#include "Switch.h"
#include <Arduino.h>


constexpr unsigned long DEBOUNCE_MS = 20;

Switch::Switch(uint8_t pin): _pin(pin) {}

void Switch::begin() {
    pinMode(_pin, INPUT_PULLUP);
}

void Switch::update() {
    bool pressed = digitalRead(_pin) == LOW;
    _pressedEvent = false;

    // 1. Restart the debounce timer when the raw input changes.
    if (pressed != _previousPressed) {
        _lastChangeTime = millis();
    }

    // 2. Wait for the input to stay steady through the debounce interval.
    if (millis() - _lastChangeTime >= DEBOUNCE_MS) {

        // 3. Update the debounced state when it changes.
        if (_stablePressed != pressed) {
            _stablePressed = pressed;
            _pressedEvent = _stablePressed;
        }    
    }
    
    // 4. Save the raw reading for the next iteration.
    _previousPressed = pressed;
}

bool Switch::wasPressed() const {
    return _pressedEvent;
}