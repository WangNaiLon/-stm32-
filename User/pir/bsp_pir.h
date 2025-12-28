#ifndef __BSP_PIR_H
#define __BSP_PIR_H

#include "stm32f10x.h"

/* * 硬件引脚定义: PB12
 * AM312 模块 OUT 引脚 -> STM32 PB12
 */
#define PIR_INT_GPIO_PORT           GPIOB
#define PIR_INT_GPIO_CLK            RCC_APB2Periph_GPIOB
#define PIR_INT_GPIO_PIN            GPIO_Pin_12

 /* 中断相关定义 (虽然我们在main里轮询，但这部分配置了也不影响) */
#define PIR_INT_EXTI_PORTSOURCE     GPIO_PortSourceGPIOB
#define PIR_INT_EXTI_PINSOURCE      GPIO_PinSource12
#define PIR_INT_EXTI_LINE           EXTI_Line12
#define PIR_INT_EXTI_IRQ            EXTI15_10_IRQn

/* * 重要: 将驱动文件中的中断处理函数名映射到标准库的 ISR 名称
 * bsp_pir.c 中定义了 PIR_INT_IRQHandler
 * 这里将其宏定义为 STM32 标准的 EXTI15_10_IRQHandler
 */
#define PIR_INT_IRQHandler          EXTI15_10_IRQHandler

 /* 函数声明 */
void PIR_Init(void);
uint8_t PIR_GetState(void);      // 读取当前状态 (0:无人, 1:有人)
uint8_t PIR_GetTrigFlag(void);   // 读取中断标志
void PIR_ClearTrigFlag(void);    // 清除中断标志

#endif /* __BSP_PIR_H */