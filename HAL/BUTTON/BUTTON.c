#include "BUTTON.h"


void BUTTON_Init(DIO_Port_t port, DIO_Pin_t pin)
{
    DIO_SetPinDirection(port, pin, DIO_PIN_INPUT);
    DIO_WritePin(port, pin, DIO_PIN_LOW); // Disable internal pull-up resistor
}

DIO_Level_t BUTTON_Read(DIO_Port_t port, DIO_Pin_t pin)
{
    return DIO_ReadPin(port, pin);
}