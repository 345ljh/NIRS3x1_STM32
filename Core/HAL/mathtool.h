#ifndef _MATHTOOL_H
#define _MATHTOOL_H

#include "string.h"
#include "malloc.h"
#include "stdint.h"
#include "math.h"
#include "bsp_log.h"

typedef struct{
    uint8_t m; 
    uint8_t n;

    float* A;  // m*n维矩阵
    float* x;  // n*1
    float* b;  // m*1

    float* M;  // X = MB = (A^T * A)^(-1) * A^T * B, 其中M为n*m维矩阵, 直接将值储存在结构体内部
}LeastSquare_f32;

LeastSquare_f32* LeastSquare_f32_Init(uint8_t x_size, uint8_t b_size);
void LeastSquare_f32_PreCompute(LeastSquare_f32* obj);
void LeastSquare_f32_Solve(LeastSquare_f32* obj);

#endif