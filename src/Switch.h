#pragma once

#include <stdint.h>


class Switch {
public:
    explicit Switch(uint8_t pin);

    void begin();
    void update();
    bool wasPressed() const;

private:
    uint8_t _pin;
    bool _previousPressed = false;
    bool _stablePressed = false;
    bool _pressedEvent = false;
    unsigned long _lastChangeTime = 0;
};