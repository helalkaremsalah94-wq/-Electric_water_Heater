#ifndef LED_H
#define LED_H
#include "../../MCAL/DIO/DIO.h"

/* LED function prototypes */
void LED_Init(DIO_Port_t port, DIO_Pin_t pin);

void LED_On(DIO_Port_t port, DIO_Pin_t pin);

void LED_Off(DIO_Port_t port, DIO_Pin_t pin);

void LED_Toggle(DIO_Port_t port, DIO_Pin_t pin);



#endif // LED_H