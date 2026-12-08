#ifndef DIO_H
#define DIO_H
#include <avr/io.h>

/* ports */
typedef enum
{
    DIO_PORTA,
    DIO_PORTB,
    DIO_PORTC,
    DIO_PORTD
} DIO_Port_t;

/* pins */
typedef enum
{
    DIO_PIN0,
    DIO_PIN1,
    DIO_PIN2,
    DIO_PIN3,
    DIO_PIN4,
    DIO_PIN5,
    DIO_PIN6,
    DIO_PIN7
} DIO_Pin_t;

/*Pin Direction*/
typedef enum
{
    DIO_PIN_INPUT,
    DIO_PIN_OUTPUT

} DIO_Direction_t;

/* pin Level */
typedef enum
{
    DIO_PIN_LOW,
    DIO_PIN_HIGH
} DIO_Level_t;

/* function prototypes */
void DIO_SetPinDirection(DIO_Port_t port, DIO_Pin_t pin, DIO_Direction_t direction);
void DIO_WritePin(DIO_Port_t port, DIO_Pin_t pin, DIO_Level_t level);
void DIO_TogglePin(DIO_Port_t port, DIO_Pin_t pin);
DIO_Level_t DIO_ReadPin(DIO_Port_t port, DIO_Pin_t pin);

#endif // DIO_H