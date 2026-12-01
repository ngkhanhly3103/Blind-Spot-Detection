#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include "lcd.h"

#define LCD_PORT PORTD
#define LCD_DDR  DDRD
#define LCD_RS   PD0
#define LCD_EN   PD1

void Lcd::sendNibble(uint8_t nibble, bool isData)
{
    LCD_PORT = (LCD_PORT & 0x0F) | (nibble & 0xF0);
    if (isData) LCD_PORT |=  (1 << LCD_RS);
    else        LCD_PORT &= ~(1 << LCD_RS);

    LCD_PORT |=  (1 << LCD_EN);
    _delay_us(1);
    LCD_PORT &= ~(1 << LCD_EN);
}

void Lcd::sendByte(uint8_t value, bool isData)
{
    sendNibble(value & 0xF0, isData);
    _delay_us(200);
    sendNibble(value << 4, isData);
    _delay_ms(2);
}

void Lcd::init()
{
    LCD_DDR = 0xFF;
    _delay_ms(15);
    command(0x02);   // 4-bit mode
    command(0x28);   // 2 dòng, 5x8
    command(0x0C);   // bật display, tắt con trỏ
    command(0x06);   // tự tăng địa chỉ
    command(0x01);   // clear
    _delay_ms(2);
}

void Lcd::command(uint8_t cmd)
{
    sendByte(cmd, false);
}

void Lcd::clear()
{
    command(0x01);
    _delay_ms(2);
    command(0x80);
}

void Lcd::print(const char *str)
{
    while (*str)
        sendByte(static_cast<uint8_t>(*str++), true);
}

void Lcd::setCursor(uint8_t col, uint8_t row)
{
    static const uint8_t base[] = {0x80, 0xC0};
    if (row < 1 || row > 2 || col < 1) return;
    command(base[row - 1] + col - 1);
    _delay_us(100);
}