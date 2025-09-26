#ifndef __SOFT_I2C__
#define __SOFT_I2C__

#ifndef uint8_t
#define uint8_t unsigned char
#endif

// 请用户自己实现以下宏定义的具体实现，每一个宏定义后面对应一个函数，不带分号

// 功能:将SDA线对应的IO口设置为输出高电平 无返回值
#define SDA_OUT_H()

// 功能:将SDA线对应的IO口设置为输出低电平 无返回值
#define SDA_OUT_L()

// 功能:将SCL线对应的IO口设置为输出高电平 无返回值
#define SCL_OUT_H()

// 功能:将SCL线对应的IO口设置为输出低电平 无返回值
#define SCL_OUT_L()

// 功能:读取SDA线对应的IO口上的电平 高电平返回1 低电平返回0
#define SDA_IN() I2C_ReceiveAck()

// 功能:读取SCL线对应的IO口上的电平 高电平返回1 低电平返回0
#define SCL_IN()

// 功能:将SDA线对应的IO口配置为开漏输出 无返回值
#define SDA_SET_OUTPUT_MODE()

// 功能:将SCL线对应的IO口配置为开漏输出 无返回值
#define SCL_SET_OUTPUT_MODE()

// 功能:将SDA线对应的IO口配置为输入模式 无返回值
#define SDA_SET_INPUT_MODE()

// 功能:将SCL线对应的IO口配置为输入模式 无返回值
#define SCL_SET_INPUT_MODE()

// 功能:延时函数，参数为uint8_t x,延时x us 无返回值
#define I2C_DELAY_US(x)

//------------------------------------------------------------------
// 以下为软件模拟I2C协议实现的I2C通讯基本操作，通讯层，无需修改

// 初始化SDA和SCL总线为开漏输出，并且全部置高，等待I2C起始条件
void I2C_Init(void);

// 产生I2C通讯起始条件
void I2C_Start(void);

// 产生I2C通讯结束条件
void I2C_Stop(void);

// I2C通讯发送一个字节
void I2C_SendByte(uint8_t byte);

// I2C通讯接收一个字节
uint8_t I2C_ReceiveByte(void);

// I2C通讯发送应答
void I2C_SendAck(void);

// I2C通讯发送非应答
void I2C_SendNAck(void);

// I2C通讯接收应答
uint8_t I2C_ReceiveAck(void);

//读取指定设备地址的指定地址的寄存器的一个字节数据
uint8_t I2C_ReadRegByte(uint8_t deviceAddress,uint8_t regAddress);

//在指定设备地址的指定地址的寄存器写一个字节数据
void I2C_WriteRegByte(uint8_t deviceAddress,uint8_t regAddress,uint8_t byte);
#endif