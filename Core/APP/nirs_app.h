#ifndef _NIRS_APP_H
#define _NIRS_APP_H

#include "nirs_led.h"
#include "adc.h"

#include "string.h"
#include "malloc.h"
#include "stdint.h"
#include "math.h"
#include "mathtool.h"
#include "bsp_log.h"

#define NIRS_LED_NUM 3

typedef struct{
    uint16_t waveLength[2];
    float exc[2][2];  // 消光系数(cm-1·M-1), 顺序为((Hb,w0), (HbO2,w0)), ((Hb,w1), (HbO2,w1))
    float dpf[2];
    float distance[NIRS_LED_NUM];  // led到探测器的距离(mm), 从小到大

    float rl;  // 2/rln10
    // float dexc_hb;  // exc(Hb,w0) - exc(Hb,w1)
    float dexc_w2;  // exc(HbO2,w1) - exc(Hb,w1)
    float dexc_w1;  // exc(HbO2,w0) - exc(Hb,w0)
}NirsApp_Params;

typedef struct{
    uint16_t adc_value[NIRS_LED_NUM * 2];  // r0, i0, r1, i1, r2, i2
    float od[NIRS_LED_NUM * 2];  // -lg(I)
    float rso2;
}NirsApp_Data;

typedef struct{
    NirsLed* led[NIRS_LED_NUM];
    ADC_HandleTypeDef* det_hadc;  // 光强接收
    LeastSquare_f32* lsq;

    NirsApp_Params params;
    NirsApp_Data data;

    uint8_t step;  // r0切换, r0采样, i0切换, i0采样, ..., 即step总数为NIRS_LED_NUM*4
    uint8_t sample_rate;
}NirsApp;


NirsApp* NirsApp_Init(NirsLed* led[], ADC_HandleTypeDef* det_hadc);
void NirsApp_SetParams(NirsApp* obj);
void NirsApp_Step(NirsApp* obj);
#endif