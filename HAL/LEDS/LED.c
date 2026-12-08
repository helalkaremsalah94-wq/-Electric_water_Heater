#include "LED.h"


void LED_Init(DIO_Port_t port, DIO_Pin_t pin)
{
    DIO_SetPinDirection(port, pin, DIO_PIN_OUTPUT);
}

void LED_On(DIO_Port_t port, DIO_Pin_t pin)
{
    DIO_WritePin(port, pin, DIO_PIN_HIGH);
}

void LED_Off(DIO_Port_t port, DIO_Pin_t pin)
{
    DIO_WritePin(port, pin, DIO_PIN_LOW);
}

void LED_Toggle(DIO_Port_t port, DIO_Pin_t pin)
{
    DIO_TogglePin(port, pin);
}

