#include "stm32f10x.h"
#include "bsp_usart.h"
#include "bsp_i2c_gpio.h"
#include "bsp_eeprom_at24c02.h"
#include "bsp_key.h"
#include "bsp_adc_light.h"
#include "bsp_pir.h"
#include "bsp_ext_led.h"
#include "bsp_rgb.h"
#include <stdlib.h> 

/* --- EEPROM 地址分配 --- */
#define EEPROM_ADDR_THRESHOLD  0x05  // 保存亮度阈值 (L)
#define EEPROM_ADDR_TIME       0x06  // 保存定时时长 (T)
#define EEPROM_ADDR_MODE       0x07  // 保存工作模式 (M)

/* --- 默认参数 --- */
#define DEFAULT_THRESHOLD      40    // 默认阈值 40%
#define DEFAULT_KEEP_TIME      1     // 默认延时 5秒
#define LOOP_DELAY_MS          50    // 主循环周期 50ms

/* --- 全局变量 --- */
uint8_t g_current_light_percent = 0;
uint8_t g_light_threshold = 0;      // L: 亮度阈值
uint8_t g_keep_time_sec = 0;        // T: 延时时间(秒)
uint8_t g_work_mode = 0;            // M: 0=自动模式, 1=强制节能(不亮灯)
uint32_t g_light_timer_cnt = 0;     // 倒计时计数器

/* --- 串口接收缓冲区 (stm32f10x_it.c 会用到) --- */
char    g_RxBuffer[20];
uint8_t g_RxCnt = 0;
uint8_t g_RxFlag = 0;

/* 延时辅助函数 */
void SysTick_Init(void) {
    if (SysTick_Config(SystemCoreClock / 1000)) while (1);
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
}
void Delay_ms(uint32_t ms) {
    if (ms == 0) return;
    SysTick->LOAD = (uint32_t)(ms * (SystemCoreClock / 1000) / 8);
    SysTick->VAL = 0; SysTick->CTRL |= SysTick_CTRL_ENABLE_Msk;
    while (!(SysTick->CTRL & SysTick_CTRL_COUNTFLAG_Msk));
    SysTick->CTRL &= ~SysTick_CTRL_ENABLE_Msk;
}

/* --- 系统参数读写函数 --- */
void System_LoadConfig(void) {
    // 1. 读取阈值 (L)
    uint8_t val = EEPROM_ReadByte(EEPROM_ADDR_THRESHOLD);
    if (val > 100) g_light_threshold = DEFAULT_THRESHOLD;
    else g_light_threshold = val;

    // 2. 读取定时时长 (T)
    val = EEPROM_ReadByte(EEPROM_ADDR_TIME);
    if (val == 0xFF || val == 0) g_keep_time_sec = DEFAULT_KEEP_TIME;
    else g_keep_time_sec = val;

    // 3. 读取工作模式 (M)
    val = EEPROM_ReadByte(EEPROM_ADDR_MODE);
    if (val > 1) g_work_mode = 0; // 默认为0
    else g_work_mode = val;

    printf("Config Loaded: L=%d%%, T=%ds, M=%d\r\n",
        g_light_threshold, g_keep_time_sec, g_work_mode);
}

// 通用参数保存函数
void System_SaveParam(uint8_t type, uint8_t value) {
    int i;
    if (type == 'L') {
        if (value > 100) value = 100;
        EEPROM_WriteByte(EEPROM_ADDR_THRESHOLD, value);
        g_light_threshold = value;
        printf("CMD: Set Light Threshold(L) to %d%%\r\n", value);
    }
    else if (type == 'T') {
        if (value > 60) value = 60; // 限制最长60秒
        EEPROM_WriteByte(EEPROM_ADDR_TIME, value);
        g_keep_time_sec = value;
        printf("CMD: Set Timer(T) to %d sec\r\n", value);
    }
    else if (type == 'M') {
        if (value > 1) value = 1;
        EEPROM_WriteByte(EEPROM_ADDR_MODE, value);
        g_work_mode = value;
        printf("CMD: Set Mode(M) to %d (0=Auto, 1=Eco)\r\n", value);
    }

    // 保存成功特效：紫光闪烁
    RGB_Off();
    for (i = 0; i < 2; i++) {
        RGB_SetColor(100, 0, 100); // 紫色
        Delay_ms(100);
        RGB_Off();
        Delay_ms(100);
    }
}

int main(void) {
    uint8_t motion_detected = 0;
    uint8_t is_dark = 0;
    int k; // C89 标准变量定义在最前

    /* 硬件初始化 */
    USART_Config();
    Key_GPIO_Config();
    I2C_GPIO_Config();
    Light_ADC_Init();
    PIR_Init();
    Ext_LED_Init();
    RGB_Init();

    printf("\r\n--- Smart System V2.0 (L/T/M cmds) ---\r\n");
    System_LoadConfig();

    while (1) {
        /* ====================================================
           1. 串口
           ==================================================== */
        if (g_RxFlag == 1) {
            char cmd = g_RxBuffer[0];          // 获取首字母
            int val = atoi(&g_RxBuffer[1]);    // 获取后面的数字

            if (cmd == 'L' || cmd == 'l') {
                System_SaveParam('L', (uint8_t)val);
            }
            else if (cmd == 'T' || cmd == 't') {
                System_SaveParam('T', (uint8_t)val);
            }
            else if (cmd == 'M' || cmd == 'm') {
                System_SaveParam('M', (uint8_t)val);
            }
            else {
                printf("Err: Unknown CMD. Use L/T/M.\r\n");
            }

            // 清除接收状态
            g_RxCnt = 0;
            g_RxFlag = 0;
            for (k = 0; k < 20; k++) g_RxBuffer[k] = 0;
        }

        /* 2.数据采集与状态判断 */
        g_current_light_percent = Light_ADC_GetPercent();
        motion_detected = PIR_GetState();

        // 判断白天黑夜
        if (g_current_light_percent > g_light_threshold) is_dark = 1;
        else is_dark = 0;

        /* 3. 核心控制逻辑 */

        // --- 模式优先级判断 ---
        if (g_work_mode == 1) {
            // [M=1 节能模式]: 无论有没有人，强制关灯，只亮绿灯监控
            Ext_LED_OFF();
            g_light_timer_cnt = 0;
            RGB_SetColor(0, 255, 0); // 纯绿 (强制节能中)
        }
        else {
            // [M=0 自动模式]: 执行标准逻辑
            if (is_dark == 0) {
                // 白天
                Ext_LED_OFF();
                g_light_timer_cnt = 0;
                RGB_SetColor(0, 0, 50); // 蓝色 (白天待机)
            }
            else {
                // 黑夜
                if (motion_detected) {
                    // 有人 -> 开灯，重置倒计时
                    Ext_LED_ON();
                    // 动态计算倒计时: 秒 * (1000ms / 50ms)
                    g_light_timer_cnt = g_keep_time_sec * (1000 / LOOP_DELAY_MS);
                    RGB_SetColor(255, 0, 0); // 红色 (有人)
                }
                else {
                    // 没人 -> 查倒计时
                    if (g_light_timer_cnt > 0) {
                        Ext_LED_ON(); // 保持亮
                        g_light_timer_cnt--;
                        RGB_SetColor(100, 0, 0); // 暗红 (延时中)
                    }
                    else {
                        Ext_LED_OFF(); // 灭灯
                        RGB_SetColor(0, 50, 0); // 绿色 (无人监控)
                    }
                }
            }
        }

        /* 4. 按键功能 (保留: 按下保存当前亮度为阈值) */
        if (Key_Scan(KEY1_GPIO_PORT, KEY1_GPIO_PIN) == KEY_ON) {
            System_SaveParam('L', g_current_light_percent);
        }

        Delay_ms(LOOP_DELAY_MS);
    }
}