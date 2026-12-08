#include "SEG.h"
#define F_CPU 16000000UL
#include <util/delay.h>
#include "../../MCAL/DIO/DIO.h"

/*Seven Segment Number Patterns*/
static const uint8_t SevenSegmentNumbers[10] =
{
    0x3F, /*Binary = 00111111 , Decimal =0*/
    0x06, /*Binary = 00000110 , Decimal =1*/
    0x5B, /*Binary = 01011011 , Decimal =2*/
    0x4F, /*Binary = 01001111 , Decimal =3*/
    0x66, /*Binary = 01100110 , Decimal =4*/
    0x6D, /*Binary = 01101101 , Decimal =5*/
    0x7D, /*Binary = 01111101 , Decimal =6*/
    0x07, /*Binary = 00000111 , Decimal =7*/
    0x7F, /*Binary = 01111111 , Decimal =8*/
    0x6F  /*Binary = 01101111 , Decimal =9*/

};

/*Seven Segment Initialization*/

void SEG_Init(void)
{
    /*Configure Segment Pins as Output*/
   for(uint8_t pin = 0; pin < 8; pin++)
   {
       DIO_SetPinDirection(DIO_PORTB, pin, DIO_PIN_OUTPUT);
   }
   /*Configure Digit Select Pins as Output*/
   DIO_SetPinDirection(DIO_PORTD, DIO_PIN0, DIO_PIN_OUTPUT); // Configure PD0 as output for segment enable
   DIO_SetPinDirection(DIO_PORTD, DIO_PIN1, DIO_PIN_OUTPUT); // Configure PD1 as output for segment enable

   DIO_WritePin(DIO_PORTD, DIO_PIN0, DIO_PIN_LOW); // Set PD0 LOW to disable the first digit
   DIO_WritePin(DIO_PORTD, DIO_PIN1, DIO_PIN_LOW);
}

/*Turn OFF Both Seven Segment Digits */
void SEG_TurnOff(void)
{
    DIO_WritePin(DIO_PORTD, DIO_PIN0 ,DIO_PIN_LOW); // Disable the firest digit
    DIO_WritePin(DIO_PORTD, DIO_PIN1 ,DIO_PIN_LOW); // Disable the second digit
}

/*Seven Segment Display Digit Function*/
void SEG_DisplayDigit(uint8_t number , uint8_t digit)
{
    if (number > 9 || digit > 1) // Check if the number is valid (0-9) and digit is valid (0-1)
    {
        return; // Invalid input, do nothing
    }

    uint8_t segment = SevenSegmentNumbers[number]; // Get the segment pattern for the specified number

   /*Display Both Digits*/
    DIO_WritePin (DIO_PORTD, DIO_PIN0, DIO_PIN_LOW); // Clear the previous segment data
    DIO_WritePin (DIO_PORTD, DIO_PIN1, DIO_PIN_LOW); // Clear the previous segment data

  /*Send Number to Segment*/

    for(uint8_t pin = 0; pin < 8 ; pin++)
    {
        if(segment & (1 << pin))
        {
            DIO_WritePin(DIO_PORTB,(DIO_Pin_t) pin , DIO_PIN_LOW); // Set the corresponding segment pin LOW
        }
        else
        {
            DIO_WritePin(DIO_PORTB, (DIO_Pin_t) pin, DIO_PIN_HIGH); // Set the corresponding segment pin HIGH
        }
    }

    /*Select Required Digit*/
  if(digit == 0)
  {
      DIO_WritePin(DIO_PORTD, DIO_PIN0, DIO_PIN_HIGH); // Enable the first digit 
  }
  else 
  {
      DIO_WritePin(DIO_PORTD, DIO_PIN1, DIO_PIN_HIGH); // Enable the second digit
  }


    
}

void SEG_DisplayNumber(uint8_t number)
{
    if (number > 99) // Check if the number is valid (0-99)
    {
        return; // Invalid input, do nothing
    }

    uint8_t tens = number / 10; // Get the tens digit
    uint8_t units = number % 10; // Get the units digit

    /*Display Tens Digit*/
    SEG_DisplayDigit(tens, 0); // Display the tens digit on the first digit
    _delay_ms(5); 

    /*Display Units Digit*/
    SEG_DisplayDigit(units, 1); // Display the units digit on the second digit
    _delay_ms(5);
}