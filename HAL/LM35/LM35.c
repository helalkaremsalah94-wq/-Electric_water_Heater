#include "LM35.h"

void LM35_Init(void)
{
    ADC_Init(); // Initialize the ADC module
}

uint16_t LM35_ReadTemperature(ADC_Channel_t channel)
{
    uint16_t adc_value;
    uint16_t temperature;

    adc_value = ADC_Read(channel); // Read the ADC value from the specified channel

    temperature = (adc_value * 500UL) / 1024; // Convert ADC value
    
    return temperature;
}