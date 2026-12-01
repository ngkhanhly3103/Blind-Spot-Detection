
#ifndef SENSOR_H
#define SENSOR_H

#include <stdint.h>

#define US_ERROR        (-1)
#define US_NO_OBSTACLE  (-2)

void HCSR04Init(void);
void HCSR04Trigger(void);
void HCSR04Trigger2(void);

int16_t GetPulseWidth(void);
int16_t GetPulseWidth2(void);

#endif
