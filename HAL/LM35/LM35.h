#ifndef LM35_H
#define LM35_H

#include "../../MCAL/ADC/ADC.h"
 
/* LM35 Functions */
void LM35_Init(void);

uint16_t LM35_ReadTemperature(ADC_Channel_t channel);





#endif // LM35_H