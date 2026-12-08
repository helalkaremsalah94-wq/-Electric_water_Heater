#include "ADC.h"


void ADC_Init(void)
{
    ADMUX = (1 << REFS0); // Set reference voltage to AVCC

    ADCSRA = (1 << ADEN) | (1 << ADPS2) | (1 << ADPS1) | (1 << ADPS0); // Enable ADC and set prescaler to 128
}

uint16_t ADC_Read(ADC_Channel_t channel)
{
    // Select the ADC channel
    ADMUX = (ADMUX & 0xE0) | (channel & 0x07);

    // Start the conversion
    ADCSRA |= (1 << ADSC);
    while (ADCSRA & (1 << ADSC)); // Wait for conversion to complete
    {

    }
    return ADC; // Return the ADC value
    
}