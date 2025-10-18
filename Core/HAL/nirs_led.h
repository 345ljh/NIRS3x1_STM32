#ifndef _NIRS_LED_H
#define _NIRS_LED_H

#include "gpio.h"
#include "tim.h"

#include "string.h"
#include "malloc.h"
#include "stdint.h"

#define NIRSLED_ARR 999
#define NIRSLED_RED 0
#define NIRSLED_IR 1

typedef struct{
    // ctrl引脚高电平LED亮
    GPIO_TypeDef* red_ctrl_port;
    uint16_t red_ctrl_pin;
    TIM_HandleTypeDef* red_htim;
    uint32_t red_channel;

    GPIO_TypeDef* ir_ctrl_port;
    uint16_t ir_ctrl_pin;
    TIM_HandleTypeDef* ir_htim;
    uint32_t ir_channel;

}NirsLed;

#include "nirs_led.h"

// 函数中led_index为0表示red，为1表示ir

NirsLed* NirsLed_Init(GPIO_TypeDef* red_ctrl_port, uint16_t red_ctrl_pin, TIM_HandleTypeDef* red_htim, uint32_t red_channel,
                      GPIO_TypeDef* ir_ctrl_port, uint16_t ir_ctrl_pin, TIM_HandleTypeDef* ir_htim, uint32_t ir_channel);
void NirsLed_SetDuty(NirsLed* obj, uint8_t led_index, uint16_t duty);
void NirsLed_Enable(NirsLed* obj, uint8_t led_index, uint8_t isenable);

#endif