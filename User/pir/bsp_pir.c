#include "bsp_pir.h"

/* 中断触发标志：在中断里置 1，主循环里读完后记得清 0 */
static volatile uint8_t s_ucPIR_TrigFlag = 0;

/*-------------------- 静态函数声明 --------------------*/
static void PIR_GPIO_Config(void);
static void PIR_EXTI_NVIC_Config(void);

/**
  * @brief  PIR GPIO 初始化（输入引脚）
  */
static void PIR_GPIO_Config(void)
{
    GPIO_InitTypeDef GPIO_InitStructure;

    /* 开启 GPIO 和 AFIO 时钟 */
    RCC_APB2PeriphClockCmd(PIR_INT_GPIO_CLK | RCC_APB2Periph_AFIO, ENABLE);

    /* 输入引脚配置：
       大多数 PIR 模块输出推挽，高电平表示检测到人。
       这里用下拉输入，默认读到 0，有人时变成 1。*/
    GPIO_InitStructure.GPIO_Pin  = PIR_INT_GPIO_PIN;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_IPD;   /* 也可以用 GPIO_Mode_IN_FLOATING */
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_Init(PIR_INT_GPIO_PORT, &GPIO_InitStructure);
}

/**
  * @brief  EXTI 和 NVIC 配置（上升沿触发）
  */
static void PIR_EXTI_NVIC_Config(void)
{
    EXTI_InitTypeDef EXTI_InitStructure;
    NVIC_InitTypeDef NVIC_InitStructure;

    /* 将 GPIO 映射到 EXTI 线路 */
    GPIO_EXTILineConfig(PIR_INT_EXTI_PORTSOURCE, PIR_INT_EXTI_PINSOURCE);

    /* 配置 EXTI 线：中断模式，上升沿触发 */
    EXTI_InitStructure.EXTI_Line = PIR_INT_EXTI_LINE;
    EXTI_InitStructure.EXTI_Mode = EXTI_Mode_Interrupt;
    EXTI_InitStructure.EXTI_Trigger = EXTI_Trigger_Rising;  /* 检测到人时信号从低跳到高 */
    EXTI_InitStructure.EXTI_LineCmd = ENABLE;
    EXTI_Init(&EXTI_InitStructure);

    /* 配置 NVIC */
    NVIC_InitStructure.NVIC_IRQChannel = PIR_INT_EXTI_IRQ;
    NVIC_InitStructure.NVIC_IRQChannelPreemptionPriority = 1;  
    NVIC_InitStructure.NVIC_IRQChannelSubPriority = 1;
    NVIC_InitStructure.NVIC_IRQChannelCmd = ENABLE;
    NVIC_Init(&NVIC_InitStructure);
}

/**
  * @brief  PIR 初始化（对外接口）
  */
void PIR_Init(void)
{
    PIR_GPIO_Config();
    PIR_EXTI_NVIC_Config();
}

/**
  * @brief  读取当前 PIR 引脚电平
  * @retval 1: 高电平（一般表示检测到人体）
  *         0: 低电平（一般表示没有检测到人体）
  */
uint8_t PIR_GetState(void)
{
    return (GPIO_ReadInputDataBit(PIR_INT_GPIO_PORT, PIR_INT_GPIO_PIN) ? 1 : 0);
}

/**
  * @brief  读取中断触发标志
  * @note   在 EXTI 中断里会把这个标志位置 1
  */
uint8_t PIR_GetTrigFlag(void)
{
    return s_ucPIR_TrigFlag;
}

/**
  * @brief  清除中断触发标志
  */
void PIR_ClearTrigFlag(void)
{
    s_ucPIR_TrigFlag = 0;
}

/**
  * @brief  PIR 对应的 EXTI 中断服务函数
  * @note   函数名通过宏 PIR_INT_IRQHandler 映射到具体 EXTIx_IRQHandler
  */
void PIR_INT_IRQHandler(void)
{
    /* 判断是否此 EXTI 线中断 */
    if (EXTI_GetITStatus(PIR_INT_EXTI_LINE) != RESET)
    {
        /* 简单做法：置标志位，具体处理放在主循环里 */
        s_ucPIR_TrigFlag = 1;

        /* 清除中断挂起标志 */
        EXTI_ClearITPendingBit(PIR_INT_EXTI_LINE);
    }
}

