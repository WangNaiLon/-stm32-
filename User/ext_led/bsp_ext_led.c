#include "bsp_ext_led.h"

/**
  * @brief  初始化外接 LED (PB5)
  * @note   【修正版】推挽输出
  * 根据测试：输出高电平(1) = 亮
  * 输出低电平(0) = 灭
  */
void Ext_LED_Init(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    RCC_APB2PeriphClockCmd(RCC_APB2Periph_GPIOB, ENABLE);

    GPIO_InitStructure.GPIO_Pin = GPIO_Pin_5;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_PP;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(GPIOB, &GPIO_InitStructure);

    /* 初始化后先关灯 (给低电平) */
    Ext_LED_OFF();
}

/**
  * @brief  开灯
  * @note   【修正】改为置位 (高电平 ON)
  */
void Ext_LED_ON(void)
{
    GPIO_SetBits(GPIOB, GPIO_Pin_5);
}

/**
  * @brief  关灯
  * @note   【修正】改为复位 (低电平 OFF)
  */
void Ext_LED_OFF(void)
{
    GPIO_ResetBits(GPIOB, GPIO_Pin_5);
}

void Ext_LED_Toggle(void)
{
    uint8_t status = GPIO_ReadOutputDataBit(GPIOB, GPIO_Pin_5);
    if (status == 1) { // 如果当前是 1(亮)
        Ext_LED_OFF(); // 关
    }
    else {
        Ext_LED_ON();  // 开
    }
}
