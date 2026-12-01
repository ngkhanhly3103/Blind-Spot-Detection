#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdlib.h>
#include <stdint.h>

#include "inc/lcd.h"
#include "inc/sensor.h"

#define led1 PB1
#define led2 PB2

int distance, previous_distance;
int distance2, previous_distance2;


int main()
{
	initialize();
	char numberString[4];
	while(1) 
	{
		uint16_t r,r2;
		_delay_ms(100);
		HCSR04Init();
		DDRB |= (1 << led1) | (1 << led2);
		while(1)
		{
			HCSR04Trigger();
			r= GetPulseWidth();
			if(r==US_ERROR)
			{
				lcd_setCursor(1, 1);
				lcd_print("Error!");
			}
			else
			{
				distance=(r*0.034/2.0);	
				if (distance != previous_distance)
				{
					lcd_clear();
				}
				lcd_setCursor(1, 1);
				lcd_print("Distance = ");
				lcd_setCursor(12, 1);
				itoa(distance, numberString, 10);
				lcd_print(numberString);
				lcd_setCursor(15, 1);
				lcd_print("cm");
				if(distance<300)
				PORTB |= (1<<led1);
				else
				PORTB &= ~(1<<led1);
				previous_distance = distance;
			}
			
			HCSR04Trigger2();
			r2 = GetPulseWidth2();
			if(r2==US_ERROR)               
			{
				lcd_setCursor(1, 2);
				lcd_print("Error!");
			}
			else
			{
				distance2=(r2*0.034/2.0);
				if (distance2 != previous_distance2)
				{
					lcd_clear();
				}
				lcd_setCursor(1, 2);
				lcd_print("Distance = ");
				lcd_setCursor(12, 2); 
				itoa(distance2, numberString, 10);
				lcd_print(numberString);
				lcd_setCursor(15, 2);
				lcd_print("cm");
				if(distance2<300)
				PORTB |= (1<<led2);
				else
				PORTB &= ~(1<<led2);
				previous_distance2 = distance2;
			}
		}	
	}
}