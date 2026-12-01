
#ifndef LCD_H
#define LCD_H

void lcd_init(void);
void lcd_command(unsigned char cmnd);
void lcd_clear(void);
void lcd_print(const char *str);
void lcd_setCursor(unsigned char x, unsigned char y);

#endif
