#include "bsp_i2c_gpio.h"

// 微秒级延时，用于控制 I2C 速率
static void I2C_Delay(void) {
    volatile int i = 10; 
    while (i--);
}

// 初始化 I2C GPIO 为开漏输出
void I2C_GPIO_Config(void) {
    GPIO_InitTypeDef GPIO_InitStructure;
    RCC_APB2PeriphClockCmd(I2C_GPIO_CLK, ENABLE);

    GPIO_InitStructure.GPIO_Pin = I2C_SCL_PIN | I2C_SDA_PIN;
    GPIO_InitStructure.GPIO_Speed = GPIO_Speed_50MHz;
    GPIO_InitStructure.GPIO_Mode = GPIO_Mode_Out_OD; // 开漏输出，关键配置
    GPIO_Init(I2C_GPIO_PORT, &GPIO_InitStructure);

    I2C_SCL_H(); // 默认拉高
    I2C_SDA_H();
}

void I2C_Start(void) {
    I2C_SDA_H();
    I2C_SCL_H();
    I2C_Delay();
    I2C_SDA_L();
    I2C_Delay();
    I2C_SCL_L(); // 钳住总线，准备发送
}

void I2C_Stop(void) {
    I2C_SDA_L();
    I2C_SCL_H();
    I2C_Delay();
    I2C_SDA_H();
}

void I2C_SendByte(uint8_t _ucByte) {
    uint8_t i;
    for (i = 0; i < 8; i++) {
        if (_ucByte & 0x80) I2C_SDA_H();
        else I2C_SDA_L();
        I2C_Delay();
        I2C_SCL_H();
        I2C_Delay();
        I2C_SCL_L();
        if (i == 7) I2C_SDA_H(); // 释放总线
        _ucByte <<= 1;
        I2C_Delay();
    }
}

uint8_t I2C_ReadByte(uint8_t ack) {
    uint8_t i, value = 0;
    I2C_SDA_H(); // 读之前先拉高（释放总线）
    for (i = 0; i < 8; i++) {
        value <<= 1;
        I2C_SCL_H();
        I2C_Delay();
        if (I2C_SDA_READ()) value++;
        I2C_SCL_L();
        I2C_Delay();
    }
    if (ack) I2C_Ack();
    else I2C_NAck();
    return value;
}

uint8_t I2C_WaitAck(void) {
    uint8_t re;
    I2C_SDA_H(); 
    I2C_Delay();
    I2C_SCL_H();
    I2C_Delay();
    if (I2C_SDA_READ()) re = 1; // NACK
    else re = 0; // ACK
    I2C_SCL_L();
    return re;
}

void I2C_Ack(void) {
    I2C_SDA_L();
    I2C_Delay();
    I2C_SCL_H();
    I2C_Delay();
    I2C_SCL_L();
    I2C_SDA_H();
}

void I2C_NAck(void) {
    I2C_SDA_H();
    I2C_Delay();
    I2C_SCL_H();
    I2C_Delay();
    I2C_SCL_L();
}
