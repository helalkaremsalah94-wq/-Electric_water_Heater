#ifndef SEG_H
#define SEG_H

#include <stdint.h>

/*SEVEN SEGMENT FUNCTIONS*/
void SEG_Init(void);

void SEG_TurnOff(void);

void SEG_DisplayDigit(uint8_t number , uint8_t digit);

void SEG_DisplayNumber(uint8_t number);

#endif // SEG_H