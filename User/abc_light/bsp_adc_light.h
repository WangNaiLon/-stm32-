#ifndef __BSP_ADC_LIGHT_H
#define __BSP_ADC_LIGHT_H

#include "stm32f10x.h"

void     Light_ADC_Init(void);
uint16_t Light_ADC_GetRaw(void);
float    Light_ADC_GetVoltage(void);
uint8_t  Light_ADC_GetPercent(void);

#endif /* __BSP_ADC_LIGHT_H */
