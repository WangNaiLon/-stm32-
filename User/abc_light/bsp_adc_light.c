#include "stm32f10x.h"
#include "./adc/bsp_adc.h"           // 里面有 ADCx_1 的引脚/通道定义 + ADCx_Init
#include "./abc_light/bsp_adc_light.h" // 自己新建的头文件，声明下面这些函数

/* 这个变量在 bsp_adc.c 里定义，这里只需要 extern 声明 */
extern __IO uint16_t ADC_ConvertedValue;

/**
  * @brief  光照 ADC 初始化
  * @note   实际上就是调用你原来的 ADCx_Init()
  */
void Light_ADC_Init(void)
{
    ADCx_Init();   // 启动 ADC（PC1 / 通道 11），具体配置在 bsp_adc.c 里
}

/**
  * @brief  读取光照原始 ADC 数值
  * @retval 0~4095 的 12 位 ADC 原始值
  */
uint16_t Light_ADC_GetRaw(void)
{
    return (uint16_t)ADC_ConvertedValue;
}

/**
  * @brief  将光照 ADC 数值换算成电压值 (单位: V)
  * @retval 电压值，范围约 0.0f ~ 3.3f
  */
float Light_ADC_GetVoltage(void)
{
    uint16_t raw = Light_ADC_GetRaw();

    /* 12 位 ADC，满量程 4095，对应 3.3V */
    return (float)raw * 3.3f / 4095.0f;
}

/**
  * @brief  将光照强度粗略归一化成 0~100%
  * @note   数值越大代表电压越高（明/暗关系看你分压接法）
  * @retval 0~100，方便后续做百分比阈值比较
  */
uint8_t Light_ADC_GetPercent(void)
{
    uint16_t raw = Light_ADC_GetRaw();

    if (raw > 4095) raw = 4095;

    return (uint8_t)((raw * 100U) / 4095U);
}
