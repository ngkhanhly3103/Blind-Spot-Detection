#ifndef F_CPU
#define F_CPU 16000000UL
#endif

#include <avr/io.h>
#include <util/delay.h>
#include <stdint.h>

#include "sensor.h"

#define US_PORT PORTC
#define US_PIN  PINC
#define US_DDR  DDRC

#define US_TRIG_POS_1 PC0
#define US_ECHO_POS_1 PC1

#define US_TRIG_POS_2 PC2
#define US_ECHO_POS_2 PC3

void HCSR04Init()
{
	US_DDR |= (1<<US_TRIG_POS_1);
	US_DDR |= (1<<US_TRIG_POS_2);
}

void HCSR04Trigger()
{
	US_PORT |= (1<<US_TRIG_POS_1);
	_delay_us(15);
	US_PORT &= ~(1<<US_TRIG_POS_1);
}

void HCSR04Trigger2()
{
	US_PORT |= (1<<US_TRIG_POS_2);
	_delay_us(15);
	US_PORT &= ~(1<<US_TRIG_POS_2);
}

int16_t GetPulseWidth()
{
	uint32_t i,result;
	for(i=0;i<600000;i++)
	{
		if(!(US_PIN & (1<<US_ECHO_POS_1)))
		continue;
		else
		break;
	}
	
	if(i==600000)
	return US_ERROR;
	TCCR1A=0X00;
	TCCR1B=(1<<CS11);
	TCNT1=0x00;		

	for(i=0;i<600000;i++)       
	{
		if(US_PIN & (1<<US_ECHO_POS_1))
		{
			if(TCNT1 > 60000) break; else continue;  
		}
		else
		break;
	}
	
	if(i==600000)
	return US_NO_OBSTACLE;
	
	result=TCNT1;
	TCCR1B=0x00;
	
	if(result > 60000)
	return US_NO_OBSTACLE;
	else
	return (result>>1);
}

int16_t GetPulseWidth2()
{
	uint32_t t, result;
	for(t=0;t<600000;t++)
	{
		if(!(US_PIN & (1<<US_ECHO_POS_2)))
		continue;
		else
		break;
	}

	if(t==600000)
	return US_ERROR;
		
	t=0;
	while(US_PIN & (1<<US_ECHO_POS_2))
	t++;

	if(t==600000)
	return US_NO_OBSTACLE;
	
	result=t;
	t=0;
	
	if(result > 60000)
	return US_NO_OBSTACLE;
	else
	return (result>>1);
}