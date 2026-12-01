#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include <stdint.h>

#include "lcd.h"
#include "sensor.h"

namespace {

struct Channel {
    Hcsr04  sensor;
    uint8_t lcdRow;
    uint8_t ledBit;     // PORTB
};

Lcd lcd;

Channel channels[2] = {
    { Hcsr04(PC0, PC1), 1, PB1 },
    { Hcsr04(PC2, PC3), 2, PB2 },
};

const int16_t kLedThresholdCm = 300;

void showDistance(uint8_t row, int16_t cm)
{
    char buf[8];
    lcd.setCursor(1, row);

    if (cm == Hcsr04::kError) {
        lcd.print("Error!          ");
    } else if (cm == Hcsr04::kNoObstacle) {
        lcd.print("No obstacle     ");
    } else {
        lcd.print("Distance = ");
        itoa(cm, buf, 10);
        lcd.print(buf);
        // Đệm khoảng trắng thay cho lcd_clear() để không bị nháy màn hình
        uint8_t len = 0; while (buf[len]) ++len;
        for (; len < 3; ++len) lcd.print(" ");
        lcd.print("cm");
    }
}

void updateLed(uint8_t ledBit, int16_t cm)
{
    if (cm >= 0 && cm < kLedThresholdCm) PORTB |=  (1 << ledBit);
    else                                 PORTB &= ~(1 << ledBit);
}

} // namespace

int main()
{
    lcd.init();
    _delay_ms(100);

    DDRB |= (1 << PB1) | (1 << PB2);
    for (auto &ch : channels)
        ch.sensor.begin();

    while (true) {
        for (auto &ch : channels) {
            int16_t cm = ch.sensor.measureCm();
            showDistance(ch.lcdRow, cm);
            updateLed(ch.ledBit, cm);
            _delay_ms(30);      // tránh nhiễu chéo giữa 2 sensor
        }
    }
}