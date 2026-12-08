#ifndef BUTTON_H
#define BUTTON_H

#include "../../MCAL/DIO/DIO.h"

void BUTTON_Init(DIO_Port_t port, DIO_Pin_t pin);

DIO_Level_t BUTTON_Read(DIO_Port_t port, DIO_Pin_t pin);

#endif // BUTTON_H