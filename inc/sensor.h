#pragma once
#include <stdint.h>

// Cảm biến siêu âm HC-SR04 trên PORTC
class Hcsr04 {
public:
    enum : int16_t { kError = -1, kNoObstacle = -2 };

    Hcsr04(uint8_t trigBit, uint8_t echoBit)
        : _trig(trigBit), _echo(echoBit) {}

    void begin();

    // Độ rộng xung echo tính bằng µs, hoặc kError / kNoObstacle
    int16_t measureUs();

    // Khoảng cách tính bằng cm, hoặc kError / kNoObstacle
    int16_t measureCm();

private:
    uint8_t _trig;
    uint8_t _echo;
};