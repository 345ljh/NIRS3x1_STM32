#include "nirs_app.h"

NirsApp* NirsApp_Init(NirsLed* led[], ADC_HandleTypeDef* det_hadc){
    NirsApp* obj = (NirsApp*)malloc(sizeof(NirsApp));
    memset(obj, 0, sizeof(NirsApp));

    obj->sample_rate = 50;

    for(int i = 0; i < NIRS_LED_NUM; i++){
        obj->led[i] = led[i];
    }
    obj->det_hadc = det_hadc;
    obj->lsq = LeastSquare_f32_Init(2, NIRS_LED_NUM);

    NirsApp_SetParams(obj);

    for(int i = 0; i < NIRS_LED_NUM; i++){
        NirsLed_SetDuty(led[i], NIRSLED_RED, NIRSLED_ARR);
        NirsLed_SetDuty(led[i], NIRSLED_IR, NIRSLED_ARR);
    }

    return obj;
}

void NirsApp_SetParams(NirsApp* obj){
    obj->params.waveLength[0] = 740;
    obj->params.waveLength[1] = 850;
    obj->params.dpf[0] = 6.0;
    obj->params.dpf[1] = 6.0;
    obj->params.exc[0][0] = 1115.88;
    obj->params.exc[0][1] = 446;
    obj->params.exc[1][0] = 691.32;
    obj->params.exc[1][1] = 1058;

    obj->params.distance[0] = 30;
    obj->params.distance[1] = 35;
    obj->params.distance[2] = 40;
    obj->params.rl = 2 / obj->params.distance[1] / log(10);

    // obj->params.dexc_hb = obj->params.exc[1][0] - obj->params.exc[0][0];
    obj->params.dexc_w2 = obj->params.exc[1][1] - obj->params.exc[1][0];
    obj->params.dexc_w1 = obj->params.exc[0][1] - obj->params.exc[0][0];

    // μa_λ1/μa_λ2 = p(∂OD/∂r1 - 2/rln10)/(∂OD/∂r2 - 2/rln10)
    // r在一定范围内, OD与r近似线性关系, 因此近似为 OD = a1 * r + a0, 其中a1即∂OD/∂r(最小二乘求解)
    // 因此构建矩阵: A = [r0 1; r1 1; ...; r(n-1) 1], B = [OD0; OD1; ...; OD(n-1)], X = [a0; a1]
    for(int i = 0; i < NIRS_LED_NUM; i++){
        obj->lsq->A[2 * i] = obj->params.distance[i];
        obj->lsq->A[2 * i + 1] = 1;
    }
    LeastSquare_f32_PreCompute(obj->lsq);
}

void NirsApp_Step(NirsApp* obj){
    // 控制led
    for(int i = 0; i < NIRS_LED_NUM; i++){
        NirsLed_Enable(obj->led[i], NIRSLED_RED, obj->step / 2 == i * 2);
        NirsLed_Enable(obj->led[i], NIRSLED_IR, obj->step / 2 == i * 2 + 1);
    }
    // 采样
    if(obj->step % 2 == 1){
        // 正确的阻塞式读取
        HAL_ADC_Start(obj->det_hadc);
        if (HAL_ADC_PollForConversion(obj->det_hadc, 10) == HAL_OK) {
            obj->data.adc_value[obj->step / 2] = HAL_ADC_GetValue(obj->det_hadc);
        }
        HAL_ADC_Stop(obj->det_hadc);

        obj->data.od[obj->step / 2] = -log(obj->data.adc_value[obj->step / 2]);
    }
    if(obj->step % (NIRS_LED_NUM * 4) == (NIRS_LED_NUM * 4) - 1){
        // red
        for(int i = 0; i < NIRS_LED_NUM; i++){
            obj->lsq->b[i] = obj->data.od[i * 2];
        }
        LeastSquare_f32_Solve(obj->lsq);
        float dOD_dr_red = obj->lsq->x[0];
        // ir
        for(int i = 0; i < NIRS_LED_NUM; i++){
            obj->lsq->b[i] = obj->data.od[i * 2 + 1];
        }
        LeastSquare_f32_Solve(obj->lsq);
        float dOD_dr_ir = obj->lsq->x[0];
        float u_ratio = (dOD_dr_red - obj->params.rl) / (dOD_dr_ir - obj->params.rl);
        u_ratio = u_ratio * u_ratio;
        float spo2 = (obj->params.exc[0][0] - obj->params.exc[1][0] * u_ratio) / (u_ratio * obj->params.dexc_w2 - obj->params.dexc_w1);

        int spo2_int = (int)(spo2 * 100000);
        printf_log("spo2: %d.%d\n", spo2_int / 1000, spo2_int % 1000);
    }
    

    obj->step++;
    obj->step %= (NIRS_LED_NUM * 4);
}

void NirsApp_CalculateSpo2(NirsApp* obj){
    // 计算od
    for(int i = 0; i < NIRS_LED_NUM * 2; i++){
        obj->data.od[i] = -log(obj->data.adc_value[i]);
    }

    // 求解red的dOD/dr
    memcpy(obj->lsq->b, obj->data.od, NIRS_LED_NUM * sizeof(float));
    LeastSquare_f32_Solve(obj->lsq);
    float dOD_dr_red = obj->lsq->x[0];

    // 求解ir的dOD/dr
    memcpy(obj->lsq->b, obj->data.od + NIRS_LED_NUM, NIRS_LED_NUM * sizeof(float));
    LeastSquare_f32_Solve(obj->lsq);
    float dOD_dr_ir = obj->lsq->x[0];

    // 两波长ua之比
    float ua_radio = (dOD_dr_red - obj->params.rl) / (dOD_dr_ir - obj->params.rl) * (dOD_dr_red - obj->params.rl) / (dOD_dr_ir - obj->params.rl);
    obj->data.rso2 = (obj->params.exc[0][0] - obj->params.exc[1][0] * ua_radio) / \
                 (ua_radio * obj->params.dexc_w2 - obj->params.dexc_w1);
}