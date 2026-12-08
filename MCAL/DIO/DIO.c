#include "DIO.h"

void DIO_SetPinDirection(DIO_Port_t port, DIO_Pin_t pin, DIO_Direction_t direction)
{
   switch(port)
   {
       case DIO_PORTA:
           if(direction == DIO_PIN_OUTPUT)
               DDRA |= (1 << pin);
           else
               DDRA &= ~(1 << pin);
           break;
       case DIO_PORTB:
           if(direction == DIO_PIN_OUTPUT)
               DDRB |= (1 << pin);
           else
               DDRB &= ~(1 << pin);
           break;
       case DIO_PORTC:
           if(direction == DIO_PIN_OUTPUT)
               DDRC |= (1 << pin);
           else
               DDRC &= ~(1 << pin);
           break;
       case DIO_PORTD:
           if(direction == DIO_PIN_OUTPUT)
               DDRD |= (1 << pin);
           else
               DDRD &= ~(1 << pin);
           break;
   }
}
void DIO_WritePin(DIO_Port_t port, DIO_Pin_t pin, DIO_Level_t level)
{
    switch(port)
    {
        case DIO_PORTA:
            if(level == DIO_PIN_HIGH)
                PORTA |= (1 << pin);
            else
                PORTA &= ~(1 << pin);
            break;
        case DIO_PORTB:
            if(level == DIO_PIN_HIGH)
                PORTB |= (1 << pin);
            else
                PORTB &= ~(1 << pin);
            break;
        case DIO_PORTC:
            if(level == DIO_PIN_HIGH)
                PORTC |= (1 << pin);
            else
                PORTC &= ~(1 << pin);
            break;
        case DIO_PORTD:
            if(level == DIO_PIN_HIGH)
                PORTD |= (1 << pin);
            else
                PORTD &= ~(1 << pin);
            break;        
    }
}
void DIO_TogglePin(DIO_Port_t port, DIO_Pin_t pin)
{
    switch(port)
   {

       case DIO_PORTA:
           PORTA ^= (1 << pin);
           break;
       case DIO_PORTB:
           PORTB ^= (1 << pin);
           break;
        case DIO_PORTC:
           PORTC ^= (1 << pin);
           break;
        case DIO_PORTD:
           PORTD ^= (1 << pin);
           break;    
    }
}
DIO_Level_t DIO_ReadPin(DIO_Port_t port, DIO_Pin_t pin)
{
    switch(port)
    {
        case DIO_PORTA:
            return (PINA & (1 << pin)) ? DIO_PIN_HIGH : DIO_PIN_LOW;
        case DIO_PORTB:
            return (PINB & (1 << pin)) ? DIO_PIN_HIGH : DIO_PIN_LOW;
        case DIO_PORTC:
            return (PINC & (1 << pin)) ? DIO_PIN_HIGH : DIO_PIN_LOW;
        case DIO_PORTD:
            return (PIND & (1 << pin)) ? DIO_PIN_HIGH : DIO_PIN_LOW;
        default:
            return DIO_PIN_LOW; // Default case, should not happen
    }
}