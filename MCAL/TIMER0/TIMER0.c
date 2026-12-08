#include "TIMER0.h"

volatile uint32_t milliseconds = 0; // Variable to keep track of milliseconds

void TIMER0_Init(void)
{
    // Timer0 initialization code
    TCCR0 |= (1 << WGM01); // Set CTC mode
    OCR0 = 249; // Set compare value for 1ms delay (assuming 16MHz clock and prescaler of 64)
    TCNT0 = 0; // Initialize counter
    TIFR |=(1 << OCF0); // Clear any pending compare match flag
    TIMSK |= (1 << OCIE0); // Enable Timer0 compare interrupt
}

ISR(TIMER0_COMP_vect)
{
        milliseconds++; // Increment milliseconds counter
        // Timer0 compare interrupt service routine
        // This will be called every 1ms
}

uint32_t TIMER0_GetMilliseconds(void)
{
    uint32_t copy;

    uint8_t oldSREG = SREG; // Save the current state of the global interrupt flag
    cli(); // Disable global interrupts

    copy = milliseconds; // Copy the milliseconds counter

    SREG = oldSREG; // Restore the original state of the global interrupt flag

    return copy;
}
void TIMER0_Start(void)
{
    // Timer0 start code
    TCCR0 |= (1 << CS01) | (1 << CS00); // Start Timer0 with prescaler of 64
}

void TIMER0_Stop(void)
{
    // Timer0 stop code
    TCCR0 &= ~((1 << CS02) | (1 << CS01) | (1 << CS00)); // Stop Timer0 by clearing the prescaler bits
}
