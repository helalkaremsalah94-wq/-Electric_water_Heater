#ifndef ADC_H
#define ADC_H

#include <avr/io.h>
#include "stdint.h"

/*ADC Channels*/
typedef enum
{
    ADC_CHANNEL_0,
    ADC_CHANNEL_1,
    ADC_CHANNEL_2,
    ADC_CHANNEL_3,
    ADC_CHANNEL_4,
    ADC_CHANNEL_5,
    ADC_CHANNEL_6,
    ADC_CHANNEL_7
} ADC_Channel_t;

void ADC_Init(void);

uint16_t ADC_Read(ADC_Channel_t channel);

#endif // ADC_H