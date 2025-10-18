#ifndef _ADS_1292_H
#define _ADS_1292_H

#include "gpio.h"
#include "spi.h"

#include "string.h"
#include "malloc.h"
#include "stdint.h"

#define ADS1292_CMD_SYS_WAKEUP 0x02
#define ADS1292_CMD_SYS_STANDBY 0x04
#define ADS1292_CMD_SYS_RESET 0x06
#define ADS1292_CMD_SYS_START 0x08
#define ADS1292_CMD_SYS_STOP 0x0A
#define ADS1292_CMD_SYS_OFFSETCAL 0x1A

#define ADS1292_CMD_DTA_ENABLE_CONT 0x10
#define ADS1292_CMD_DTA_STOP_CONT 0x11
#define ADS1292_CMD_DTA_READ_DATA 0x12

#define ADS1292_CMD_REG_READ 0x20
#define ADS1292_CMD_REG_WRITE 0x40

#define ADS1292_SAMPLE_RATE_125 0b000
#define ADS1292_SAMPLE_RATE_250 0b001
#define ADS1292_SAMPLE_RATE_500 0b010
#define ADS1292_SAMPLE_RATE_1000 0b011
#define ADS1292_SAMPLE_RATE_2000 0b100
#define ADS1292_SAMPLE_RATE_4000 0b101
#define ADS1292_SAMPLE_RATE_8000 0b110

typedef union{
    uint8_t reg[12];
    struct{
        // ——REG0: readonly——
        uint8_t REV_ID: 3;  // bit7:5 设备型号
        uint8_t RES_REG0: 3;  // 100
        uint8_t REV_ID2: 2;  // bit1:0 设备型号
        // ——REG1——
        uint8_t SINGLE_SHOT: 1;  // bit7 0-连续模式 1-单次模式
        uint8_t RES_REG1: 4;  // 0
        uint8_t DR: 3;  // bit2:0 采样率(125/250/500/1000/2000/4000/8000, clk=2.048MHz CLK_DIV=1)
        // ——REG2——
        uint8_t RES_REG2_1: 1; // 1
        uint8_t PDB_LOFF_COMP: 1;   // bit6 导联检测 0-关 1-开
        uint8_t PDB_REFBUF: 1;  // bit5 参考电源 0-关 1-开
        uint8_t VREF_4V: 1;  // bit4 参考电压 0-2.42V 1-4.033V
        uint8_t CLK_EN: 1;  // bit3 连接外部晶振 0-关 1-开
        uint8_t RES_REG2_0: 1;  // 0
        uint8_t INT_TEST: 1;  // bit1 测试信号 0-关 1-\pm(Vrefp - Vrefn)/2400
        uint8_t TEST_FREQ: 1;  // bit0 测试信号频率 0-dc 1-1Hz方波
        // ——REG3—— 
        // 导联相关
        uint8_t COMP_TH: 3;
        uint8_t RES_REG3_1: 1;
        uint8_t ILEAD_OFF_0: 2;
        uint8_t RES_REG3_0: 1;
        uint8_t FLEAD_OFF: 1;
        // ——REG4——
        uint8_t PD1: 1;  // bit7 0-正常 1-power down
        uint8_t GAIN1: 3;  // bit6:4 CH1增益(6/1/2/3/4/8/12)
        uint8_t MUX1: 4;  // bit3:0 CH1通道选择(0000-正常 0101-测试信号 1001-使用CH3)
        // ——REG5—— 
        uint8_t PD2: 1;  // bit7 0-正常 1-power down
        uint8_t GAIN2: 3;  // bit6:4 CH2增益(6/1/2/3/4/8/12)
        uint8_t MUX2: 4;  // bit3:0 CH2通道选择(0000-正常 0101-测试信号 1001-使用CH3)
        // ——REG6——
        // 右腿驱动相关
        uint8_t CHOP: 2;
        uint8_t PDB_RLD: 1;
        uint8_t RLD_LOFF_SENS: 1;
        uint8_t RLD2N: 1;
        uint8_t RLD2P: 1;
        uint8_t RLD1N: 1;
        uint8_t RLD1P: 1;
        // ——REG7——
        // 导联通道配置
        uint8_t RES_REG7: 2;  // 00
        uint8_t FLIP2: 1;
        uint8_t FLIP1: 1;
        uint8_t LOFF2N: 1;
        uint8_t LOFF2P: 1;
        uint8_t LOFF1N: 1;
        uint8_t LOFF1P: 1;
        // ——REG8——
        // 导联状态
        uint8_t RES_REG8_0: 1;  // 0
        uint8_t CLK_DIV: 1;  // clk=512Hz选0, 2.048MHz选1
        uint8_t RES_REG8_1: 1;  // 0
        uint8_t RLD_STAT: 1;
        uint8_t IN2N_OFF: 1;
        uint8_t IN2P_OFF: 1;
        uint8_t IN1N_OFF: 1;
        uint8_t IN1P_OFF: 1;
        // ——REG9——
        // 呼吸控制
        uint8_t RESP_DEMOD_EN1: 1;
        uint8_t RESP_MOD_EN: 1;
        uint8_t RESP_PH: 4;
        uint8_t RES_REG9: 1;  // 1
        uint8_t RESP_CTRL: 1;
        // ——REG10——
        uint8_t CALIB_ON: 1;
        uint8_t RES_REG10_0: 4;  // 0000
        uint8_t RESP_FREQ: 1;
        uint8_t RLDREF_INT: 1;
        uint8_t RES_REG10_1: 1;
        // ——REG11——
        // GPIO1/2配置
        uint8_t RES_REG11: 3;  // 000
        uint8_t GPIOC2: 1;  // 0000
        uint8_t GPIOC1: 1;
        uint8_t GPIOD2: 1;
        uint8_t GPIOD1: 1;
    }bit;
}ADS1292_Reg;

typedef struct{
    SPI_HandleTypeDef *hspi;
    GPIO_TypeDef* cs_port;
    uint16_t cs_pin;
    GPIO_TypeDef* drdy_port;
    uint16_t drdy_pin;
    GPIO_TypeDef* start_port;
    uint16_t start_pin;
    GPIO_TypeDef* rst_port;
    uint16_t rst_pin;

    uint8_t read_ready;  // 发送读取命令后置1, 进入DRDY中断读取后置0
    uint8_t data_buffer[9];
}ADS1292;

ADS1292* ADS1292_Init(SPI_HandleTypeDef *hspi, GPIO_TypeDef* cs_port, uint16_t cs_pin,
                     GPIO_TypeDef* drdy_port, uint16_t drdy_pin, GPIO_TypeDef* start_port, uint16_t start_pin, GPIO_TypeDef* rst_port, uint16_t rst_pin);
void ADS1292_PwdnReset(ADS1292* obj);
void ADS1292_ReadData(ADS1292* obj);
void ADS1292_SetSampleRate(ADS1292* obj, uint8_t dr);
void ADS1292_DrdyIrqHandler(ADS1292* obj);
void ADS1292_ReadRegister(ADS1292* obj, uint8_t start_addr, uint8_t len, uint8_t* data);
void ADS1292_WriteRegister(ADS1292* obj, uint8_t start_addr, uint8_t len, uint8_t* data);
void ADS1292_StartStop(ADS1292* obj, uint8_t isStart);

#endif