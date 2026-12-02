#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include "sensor.h"

#define US_PORT PORTC
#define US_PIN  PINC
#define US_DDR  DDRC

// Timer1, prescaler 8 @ 16 MHz -> 1 tick = 0.5 µs; 60000 tick = 30 ms
static const uint16_t kTimeoutTicks = 60000;

void Hcsr04::begin()
{
    US_DDR |=  (1 << _trig);   // TRIG: output
    US_DDR &= ~(1 << _echo);   // ECHO: input
}

int16_t Hcsr04::measureUs()
{
    // Xung trigger 15 µs
    US_PORT |=  (1 << _trig);
    _delay_us(15);
    US_PORT &= ~(1 << _trig);

    TCCR1A = 0x00;
    TCCR1B = (1 << CS11);
    TCNT1  = 0;

    // Chờ echo lên mức cao
    while (!(US_PIN & (1 << _echo))) {
        if (TCNT1 > kTimeoutTicks) { TCCR1B = 0; return kError; }
    }

    // Đo độ rộng xung echo
    TCNT1 = 0;
    while (US_PIN & (1 << _echo)) {
        if (TCNT1 > kTimeoutTicks) { TCCR1B = 0; return kNoObstacle; }
    }

    uint16_t ticks = TCNT1;
    TCCR1B = 0;
    return static_cast<int16_t>(ticks / (F_CPU / 8000000UL));   // 1 tick = 8/F_CPU s -> µs
}
int16_t Hcsr04::measureCm()
{
    int16_t us = measureUs();
    if (us < 0) return us;          // kError / kNoObstacle
    return us / 58;                 // ~ us * 0.034 / 2
}