#ifndef TIMER0_H
#define TIMER0_H
#include <avr/io.h>
#include <avr/interrupt.h>
#include <stdint.h>

/* Timer0 functions */
void TIMER0_Init(void);

void TIMER0_Start(void);

void TIMER0_Stop(void);

uint32_t TIMER0_GetMilliseconds(void);

#endif // TIMER0_H