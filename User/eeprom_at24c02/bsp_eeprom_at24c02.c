#include "bsp_eeprom_at24c02.h"
#include "bsp_i2c_gpio.h"

// 写入一个字节（带应答查询，确保写入完成）
void EEPROM_WriteByte(uint8_t addr, uint8_t data) {
    volatile int i = 72000; // 移动到最开头

    I2C_Start();
    I2C_SendByte(EEPROM_ADDR);
    I2C_WaitAck();
    I2C_SendByte(data); // 写入数据内容
    I2C_WaitAck();
    I2C_Stop();
    while(i--);
}

uint8_t EEPROM_ReadByte(uint8_t addr) {
    uint8_t data;
    
    // 伪写操作：设置读取地址指针
    I2C_Start();
    I2C_SendByte(EEPROM_ADDR);
    I2C_WaitAck();
    I2C_SendByte(addr);
    I2C_WaitAck();
    
    // 重复起始信号，进入读模式
    I2C_Start();
    I2C_SendByte(EEPROM_ADDR + 1); // 读地址
    I2C_WaitAck();
    data = I2C_ReadByte(0); // 读1字节，NACK结束
    I2C_Stop();
    
    return data;
}
