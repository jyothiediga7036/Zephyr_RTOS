#ifndef ADC_STM32F407_H
#define ADC_STM32F407_H

#include <stdint.h>

#define ADC_CH_COAL  1U     //PA1 = ADC1_IN1  (coal pot)  
#define ADC_CH_TEMP  10U    // PC0 = ADC1_IN10 (temp pot) 

void my_adc_init(void);
uint16_t my_adc_read_channel(uint8_t channel);

#endif 
