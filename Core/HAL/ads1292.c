#include "ads1292.h"

ADS1292* ADS1292_Init(SPI_HandleTypeDef *hspi, GPIO_TypeDef* cs_port, uint16_t cs_pin,
                     GPIO_TypeDef* drdy_port, uint16_t drdy_pin, GPIO_TypeDef* start_port, uint16_t start_pin, GPIO_TypeDef* rst_port, uint16_t rst_pin){
    ADS1292* obj = malloc(sizeof(ADS1292));
    memset(obj, 0, sizeof(ADS1292));

    obj->hspi = hspi;
    obj->cs_port = cs_port;
    obj->cs_pin = cs_pin;
    obj->drdy_port = drdy_port;
    obj->drdy_pin = drdy_pin;
    obj->start_port = start_port;
    obj->start_pin = start_pin;
    obj->rst_port = rst_port;
    obj->rst_pin = rst_pin;

    ADS1292_PwdnReset(obj);

    // 退出standby
    uint8_t cmd = ADS1292_CMD_SYS_RESET;
    uint8_t dummy = 0;
    HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(obj->hspi, &cmd, &dummy, 1, 100);
    HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_SET);
    HAL_Delay(1);

    ADS1292_StartStop(obj, 0);
    HAL_Delay(100);

    // 配置寄存器
    ADS1292_Reg reg = {0};
    reg.bit.DR = 0b011;  // 1kHz
    reg.reg[2] = 0xA0;
    reg.reg[4] = 0x80;  // CH1 off
    reg.reg[5] = 0x20;
    reg.reg[6] = 0x0F;
    reg.reg[7] = 0x40;
    reg.reg[8] = 0x03;
    reg.reg[10] = 0xA0;

    ADS1292_WriteRegister(obj, 1, 10, reg.reg + 1);

    return obj;
}

void ADS1292_SetSampleRate(ADS1292* obj, uint8_t dr){
    ADS1292_Reg reg = {0};
    ADS1292_ReadRegister(obj, 1, 1, &reg.reg[1]);
    reg.bit.DR = dr;
    ADS1292_WriteRegister(obj, 1, 1, &reg.reg[1]);
}

void ADS1292_PwdnReset(ADS1292* obj){
    HAL_GPIO_WritePin(obj->rst_port, obj->rst_pin, GPIO_PIN_RESET);
    HAL_Delay(1000);
    HAL_GPIO_WritePin(obj->rst_port, obj->rst_pin, GPIO_PIN_SET);
    HAL_Delay(1000);
}

void ADS1292_StartStop(ADS1292* obj, uint8_t isStart){
    if(isStart){
        uint8_t cmd = ADS1292_CMD_DTA_ENABLE_CONT;
        uint8_t dummy = 0;
        HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_RESET);
        HAL_SPI_TransmitReceive(obj->hspi, &cmd, &dummy, 1, 100);
        HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_SET);
        HAL_Delay(1);
    }
    HAL_GPIO_WritePin(obj->start_port, obj->start_pin, isStart ? GPIO_PIN_SET : GPIO_PIN_RESET);
    if(!isStart){
        uint8_t cmd = ADS1292_CMD_DTA_STOP_CONT;
        uint8_t dummy = 0;
        HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_RESET);
        HAL_SPI_TransmitReceive(obj->hspi, &cmd, &dummy, 1, 100);
        HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_SET);
        HAL_Delay(1);
    }
}

void ADS1292_DrdyIrqHandler(ADS1292* obj){
    obj->read_ready = 1;
}

void ADS1292_ReadData(ADS1292* obj){
    // 读取数据
    // 数据格式: 状态字(1) + CH1(3) + CH2(3) + ?(2)  (待验证)
    if(obj->read_ready){
        obj->read_ready = 0;
        uint8_t dummy[9] = {0};
        HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_RESET);
        HAL_SPI_TransmitReceive(obj->hspi, obj->data_buffer, dummy, 9, 100);
        HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_SET);
    }
}

void ADS1292_ReadRegister(ADS1292* obj, uint8_t start_addr, uint8_t len, uint8_t* data){
    uint8_t cmd = ADS1292_CMD_REG_READ | start_addr;
    uint8_t dummy = 0;
    HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(obj->hspi, &cmd, &dummy, 1, 100);

    cmd = len - 1;
    dummy = 0;
    HAL_SPI_TransmitReceive(obj->hspi, &cmd, &dummy, 1, 100);

    uint8_t* write_dummy = malloc(len);
    HAL_SPI_TransmitReceive(obj->hspi, write_dummy, data, len, 100);
    HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_SET);
    free(write_dummy);
}

void ADS1292_WriteRegister(ADS1292* obj, uint8_t start_addr, uint8_t len, uint8_t* data){
    uint8_t cmd = ADS1292_CMD_REG_WRITE | start_addr;
    uint8_t dummy = 0;
    HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_RESET);
    HAL_SPI_TransmitReceive(obj->hspi, &cmd, &dummy, 1, 100);

    cmd = len - 1;
    dummy = 0;
    HAL_SPI_TransmitReceive(obj->hspi, &cmd, &dummy, 1, 100);

    uint8_t* read_dummy = malloc(len);
    HAL_SPI_TransmitReceive(obj->hspi, data, read_dummy, len, 100);
    HAL_GPIO_WritePin(obj->cs_port, obj->cs_pin, GPIO_PIN_SET);
    free(read_dummy);

}