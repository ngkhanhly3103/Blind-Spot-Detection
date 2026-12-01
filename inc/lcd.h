#pragma once
#include <stdint.h>

// LCD 16x2 chế độ 4-bit: D4..D7 -> PD4..PD7, RS -> PD0, EN -> PD1
class Lcd {
public:
    void init();
    void command(uint8_t cmd);
    void clear();
    void print(const char *str);
    void setCursor(uint8_t col, uint8_t row);   // col, row bắt đầu từ 1

private:
    void sendNibble(uint8_t nibble, bool isData);
    void sendByte(uint8_t value, bool isData);
};