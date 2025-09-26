#include "soft_i2c.h"

void I2C_Init(void)
{
    SDA_SET_OUTPUT_MODE();
    SCL_SET_OUTPUT_MODE();
    SDA_OUT_H();
    SCL_OUT_H();
}

void I2C_Start(void)
{
    SDA_OUT_H();      // 释放SDA
    SCL_OUT_H();      // 释放SCL
    I2C_DELAY_US(10); // 延时10us，准备产生起始条件
    SDA_OUT_L();      // 在SCL高电平期间SDA出现下降沿，视为I2C开始
    I2C_DELAY_US(10);
    SCL_OUT_L(); // 起始条件发生后把SCL拉低，提前占用总线，同时准备开始拼接总线时序(数据有效性是SCL为高电平时，所以以后先稳定SDA再拉高SCL即可)
    I2C_DELAY_US(10);
}

void I2C_Stop(void)
{
    SDA_OUT_L();
    I2C_DELAY_US(10);
    SCL_OUT_H();
    I2C_DELAY_US(10);
    SDA_OUT_H(); // SCL高电平期间释放SDA，产生终止条件
    I2C_DELAY_US(10);
}

void I2C_SendByte(uint8_t byte)
{
    for (uint8_t i = 0; i < 8; i++)
    {
        if ((byte & 0x80) != 0)
        {
            SDA_OUT_H();
            I2C_DELAY_US(10);
            SCL_OUT_H();
            I2C_DELAY_US(10);
            SCL_OUT_L();
            I2C_DELAY_US(5);
        }
        else
        {
            SDA_OUT_L();
            I2C_DELAY_US(10);
            SCL_OUT_H();
            I2C_DELAY_US(10);
            SCL_OUT_L();
            I2C_DELAY_US(5);
        }
        byte = byte << 1;
    }
}

uint8_t I2C_ReceiveByte(void)
{
    uint8_t byte = 0x00;
    SDA_OUT_H();
    I2C_DELAY_US(10);
    for (uint8_t i = 0; i < 8; i++)
    {
        SCL_OUT_H();
        I2C_DELAY_US(10);
        if (SDA_IN() == 1)
        {
            byte << 1;
            byte = byte | 1;
        }
        else
        {
            byte << 1;
            byte = byte | 0;
        }
        SCL_OUT_L();
        I2C_DELAY_US(10);
    }
    return byte;
}

void I2C_SendAck(void)
{
    SDA_OUT_H();
    I2C_DELAY_US(10);
    SCL_OUT_H();
    I2C_DELAY_US(10);
    SCL_OUT_L();
    I2C_DELAY_US(10);
}

void I2C_SendNAck(void)
{
    SDA_OUT_L();
    I2C_DELAY_US(10);
    SCL_OUT_H();
    I2C_DELAY_US(10);
    SCL_OUT_L();
    I2C_DELAY_US(10);
}

uint8_t I2C_ReceiveAck(void)
{
    uint8_t Ack;
    SDA_OUT_H();
    I2C_DELAY_US(10);
    SCL_OUT_H();
    I2C_DELAY_US(10);
    Ack = SDA_IN();
    SCL_OUT_L();
    I2C_DELAY_US(10);
    return Ack;
}

uint8_t I2C_ReadRegByte(uint8_t deviceAddress, uint8_t regAddress)
{
    uint8_t data=0;
    I2C_Start();
    I2C_SendByte((deviceAddress<<1)|0x00);
    if(I2C_ReceiveAck()!=0)
    {
        return;
    }
    I2C_SendByte(regAddress);
    if(I2C_ReceiveAck()!=0)
    {
        return;
    }
    I2C_Start();
    I2C_SendByte((deviceAddress<<1)|0x01);
    if (I2C_ReceiveAck() != 0)
    {
        return;
    }
    data=I2C_ReceiveByte();
    I2C_SendNAck();
    I2C_Stop();
}

void I2C_WriteRegByte(uint8_t deviceAddress, uint8_t regAddress, uint8_t byte)
{
    I2C_Start();
    I2C_SendByte((deviceAddress<<1)|0x00);
    if (I2C_ReceiveAck() != 0)
    {
        return;
    }
    I2C_SendByte(regAddress);
    if (I2C_ReceiveAck() != 0)
    {
        return;
    }
    I2C_SendByte(byte);
    if (I2C_ReceiveAck() != 0)
    {
        return;
    }
    I2C_Stop();
}