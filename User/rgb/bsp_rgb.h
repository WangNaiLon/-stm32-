/* 文件：./rgb/bsp_rgb.h */

#ifndef __BSP_RGB_H
#define __BSP_RGB_H

#include "stm32f10x.h"

/*-------------------- 硬件连接定义 --------------------*/
/* 使用 TIM3 产生三路 PWM */

#define RGB_TIMx                    TIM3
#define RGB_TIMx_APBxClock_FUN      RCC_APB1PeriphClockCmd
#define RGB_TIMx_CLK                RCC_APB1Periph_TIM3

/* R 通道：PA6 / TIM3_CH1 */
#define RGB_R_GPIO_PORT             GPIOA
#define RGB_R_GPIO_CLK              RCC_APB2Periph_GPIOA
#define RGB_R_GPIO_PIN              GPIO_Pin_6
#define RGB_R_TIM_CHANNEL           TIM_Channel_1

/* G 通道：PA7 / TIM3_CH2 */
#define RGB_G_GPIO_PORT             GPIOA
#define RGB_G_GPIO_CLK              RCC_APB2Periph_GPIOA
#define RGB_G_GPIO_PIN              GPIO_Pin_7
#define RGB_G_TIM_CHANNEL           TIM_Channel_2

/* B 通道：PB0 / TIM3_CH3 */
#define RGB_B_GPIO_PORT             GPIOB
#define RGB_B_GPIO_CLK              RCC_APB2Periph_GPIOB
#define RGB_B_GPIO_PIN              GPIO_Pin_0
#define RGB_B_TIM_CHANNEL           TIM_Channel_3

/* PWM 计数上限（决定分辨率和频率） */
#define RGB_PWM_PERIOD              999    /* ARR = 999，对应 0~999 共 1000 个等级 */

/*-------------------- 对外接口 --------------------*/

/* 初始化 RGB：GPIO + TIM3 三路 PWM */
void RGB_Init(void);

/* 直接设置 3 路 PWM 占空比，范围 0 ~ RGB_PWM_PERIOD */
void RGB_SetDuty(uint16_t duty_r, uint16_t duty_g, uint16_t duty_b);

/* 按 0~255 的 RGB 值设置颜色（内部会换算到 PWM 计数） */
void RGB_SetColor(uint8_t r, uint8_t g, uint8_t b);

/* 关灯（全部通道 0 占空比） */
void RGB_Off(void);

/* 白光，brightness 0~255 控制亮度 */
void RGB_OnWhite(uint8_t brightness);

#endif /* __BSP_RGB_H */
