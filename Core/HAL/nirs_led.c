#include "nirs_led.h"

// 函数中led_index为0表示red，为1表示ir
// 满占空比为NIRSLED_ARR

NirsLed* NirsLed_Init(GPIO_TypeDef* red_ctrl_port, uint16_t red_ctrl_pin, TIM_HandleTypeDef* red_htim, uint32_t red_channel,
                      GPIO_TypeDef* ir_ctrl_port, uint16_t ir_ctrl_pin, TIM_HandleTypeDef* ir_htim, uint32_t ir_channel){

    NirsLed* obj = (NirsLed*)malloc(sizeof(NirsLed));
    memset(obj, 0, sizeof(NirsLed));

    obj->red_ctrl_port = red_ctrl_port;
    obj->red_ctrl_pin = red_ctrl_pin;
    obj->red_htim = red_htim;
    obj->red_channel = red_channel;
    obj->ir_ctrl_port = ir_ctrl_port;
    obj->ir_ctrl_pin = ir_ctrl_pin;
    obj->ir_htim = ir_htim;
    obj->ir_channel = ir_channel;

    // 设置占空比为0
    __HAL_TIM_SetAutoreload(obj->red_htim, NIRSLED_ARR);
    __HAL_TIM_SetAutoreload(obj->ir_htim, NIRSLED_ARR);
    __HAL_TIM_SetCompare(obj->red_htim, obj->red_channel, 0);
    __HAL_TIM_SetCompare(obj->ir_htim, obj->ir_channel, 0);
    HAL_TIM_PWM_Start(obj->red_htim, obj->red_channel);
    HAL_TIM_PWM_Start(obj->ir_htim, obj->ir_channel);

    return obj;
}

// 满占空比为NIRSLED_ARR
void NirsLed_SetDuty(NirsLed* obj, uint8_t led_index, uint16_t duty){
    if(led_index == 0){
        __HAL_TIM_SetCompare(obj->red_htim, obj->red_channel, duty > NIRSLED_ARR ? NIRSLED_ARR : duty);
    }else if(led_index == 1){
        __HAL_TIM_SetCompare(obj->ir_htim, obj->ir_channel, duty > NIRSLED_ARR ? NIRSLED_ARR : duty);
    }
}

void NirsLed_Enable(NirsLed* obj, uint8_t led_index, uint8_t isenable){
    if(led_index == 0){
        HAL_GPIO_WritePin(obj->red_ctrl_port, obj->red_ctrl_pin, isenable);
    } else if(led_index == 1){
        HAL_GPIO_WritePin(obj->ir_ctrl_port, obj->ir_ctrl_pin, isenable);
    }
}