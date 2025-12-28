#ifndef __BSP_EXT_LED_H
#define __BSP_EXT_LED_H

#include "stm32f10x.h"

void Ext_LED_Init(void);
void Ext_LED_ON(void);
void Ext_LED_OFF(void);
void Ext_LED_Toggle(void);

#endif /* __BSP_EXT_LED_H */