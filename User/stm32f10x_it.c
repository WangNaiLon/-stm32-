#include "stm32f10x_it.h"
#include "bsp_adc.h"
#include "bsp_usart.h" 

/* main.c 里定义的变量 */
extern char    g_RxBuffer[20];
extern uint8_t g_RxCnt;
extern uint8_t g_RxFlag;
extern __IO uint16_t ADC_ConvertedValue;

/* 系统异常处理函数 */
void NMI_Handler(void) {}
void HardFault_Handler(void) { while (1); }
void MemManage_Handler(void) { while (1); }
void BusFault_Handler(void) { while (1); }
void UsageFault_Handler(void) { while (1); }
void SVC_Handler(void) {}
void DebugMon_Handler(void) {}
void PendSV_Handler(void) {}
void SysTick_Handler(void) {}

/* ADC 中断 */
void ADC_IRQHandler(void)
{
    if (ADC_GetITStatus(ADCx, ADC_IT_EOC) == SET)
    {
        ADC_ConvertedValue = ADC_GetConversionValue(ADCx);
    }
    ADC_ClearITPendingBit(ADCx, ADC_IT_EOC);
}

/* ====================================================
   串口中断服务函数
   ==================================================== */
void USART1_IRQHandler(void)
{
    uint8_t ch;

    // 检查是否是接收中断
    if (USART_GetITStatus(DEBUG_USARTx, USART_IT_RXNE) != RESET)
    {
        // 读取数据 (这会自动清除 RXNE 标志)
        ch = USART_ReceiveData(DEBUG_USARTx);

        // 
        if (g_RxFlag == 0)
        {
            // 收到回车(0x0D) 或 换行(0x0A) 或 感叹号，认为指令结束
            if (ch == '\n' || ch == '!' || g_RxCnt >= 19)
            {
                g_RxBuffer[g_RxCnt] = '\0'; // 添加字符串结束符
                g_RxFlag = 1;               // 通知 main 循环处理
            }
            else if (ch != '\r') // 忽略回车符，只存有效字符
            {
                g_RxBuffer[g_RxCnt++] = ch;
            }
        }
    }
}