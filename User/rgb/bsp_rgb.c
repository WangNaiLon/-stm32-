/* 文件：./rgb/bsp_rgb.c */

#include "./rgb/bsp_rgb.h"
#include "stm32f10x_rcc.h"
#include "stm32f10x_gpio.h"
#include "stm32f10x_tim.h"

// ... (保留你原有的 RGB_GPIO_Config 和 RGB_TIM_Config 函数，此处省略以节省空间，不需要修改它们) ...

static void RGB_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(RGB_R_GPIO_CLK | RGB_G_GPIO_CLK | RGB_B_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);
    GPIO_InitStructure.GPIO_Pin = RGB_R_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_AF_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(RGB_R_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = RGB_G_GPIO_PIN;
    GPIO_Init(RGB_G_GPIO_PORT, &GPIO_InitStructure);
    GPIO_InitStructure.GPIO_Pin = RGB_B_GPIO_PIN;
    GPIO_Init(RGB_B_GPIO_PORT, &GPIO_InitStructure);
}

static void RGB_TIM_Config(void)
{
    TIM_TimeBaseInitTypeDef TIM_TimeBaseStructure;
    TIM_OCInitTypeDef       TIM_OCInitStructure;
    RGB_TIMx_APBxClock_FUN(RGB_TIMx_CLK, ENABLE);
    TIM_TimeBaseStructure.TIM_Period = RGB_PWM_PERIOD;
    TIM_TimeBaseStructure.TIM_Prescaler = 71;
    TIM_TimeBaseStructure.TIM_ClockDivision = TIM_CKD_DIV1;
    TIM_TimeBaseStructure.TIM_CounterMode = TIM_CounterMode_Up;
    TIM_TimeBaseInit(RGB_TIMx, &TIM_TimeBaseStructure);
    TIM_OCInitStructure.TIM_OCMode = TIM_OCMode_PWM1;
    TIM_OCInitStructure.TIM_OutputState = TIM_OutputState_Enable;
    TIM_OCInitStructure.TIM_OCPolarity = TIM_OCPolarity_Low;
    TIM_OCInitStructure.TIM_Pulse = 0;
    TIM_OC1Init(RGB_TIMx, &TIM_OCInitStructure);
    TIM_OC1PreloadConfig(RGB_TIMx, TIM_OCPreload_Enable);
    TIM_OC2Init(RGB_TIMx, &TIM_OCInitStructure);
    TIM_OC2PreloadConfig(RGB_TIMx, TIM_OCPreload_Enable);
    TIM_OC3Init(RGB_TIMx, &TIM_OCInitStructure);
    TIM_OC3PreloadConfig(RGB_TIMx, TIM_OCPreload_Enable);
    TIM_ARRPreloadConfig(RGB_TIMx, ENABLE);
    TIM_Cmd(RGB_TIMx, ENABLE);
}

void RGB_Init(void)
{
    RGB_GPIO_Config();
    RGB_TIM_Config();
    RGB_Off();
}

void RGB_SetDuty(uint16_t duty_r, uint16_t duty_g, uint16_t duty_b)
{
    if (duty_r > RGB_PWM_PERIOD) duty_r = RGB_PWM_PERIOD;
    if (duty_g > RGB_PWM_PERIOD) duty_g = RGB_PWM_PERIOD;
    if (duty_b > RGB_PWM_PERIOD) duty_b = RGB_PWM_PERIOD;
    TIM_SetCompare1(RGB_TIMx, duty_r);
    TIM_SetCompare2(RGB_TIMx, duty_g);
    TIM_SetCompare3(RGB_TIMx, duty_b);
}

void RGB_SetColor(uint8_t r, uint8_t g, uint8_t b)
{
    uint16_t duty_r = (uint16_t)r * RGB_PWM_PERIOD / 255;
    uint16_t duty_g = (uint16_t)g * RGB_PWM_PERIOD / 255;
    uint16_t duty_b = (uint16_t)b * RGB_PWM_PERIOD / 255;
    RGB_SetDuty(duty_r, duty_g, duty_b);
}

void RGB_Off(void)
{
    RGB_SetDuty(0, 0, 0);
}

void RGB_OnWhite(uint8_t brightness)
{
    uint16_t duty = (uint16_t)brightness * RGB_PWM_PERIOD / 255;
    RGB_SetDuty(duty, duty, duty);
}

/* -----------------------------------------------------
   新增以下函数以解决 "Undefined symbol" 报错
   -----------------------------------------------------
*/

// 对应 main.c 中的 LED_RGB_OFF()
void LED_RGB_OFF(void)
{
    RGB_Off();
}

// 对应 main.c 中的 LED_YELLOW_ON()
void LED_YELLOW_ON(void)
{
    // 黄色 = 红 + 绿
    RGB_SetColor(255, 200, 0);
}
