#include "mathtool.h"

// n, m
LeastSquare_f32* LeastSquare_f32_Init(uint8_t x_size, uint8_t b_size){
    LeastSquare_f32* obj = (LeastSquare_f32*)malloc(sizeof(LeastSquare_f32));
    obj->n = x_size;
    obj->m = b_size;

    obj->A = (float*)malloc(obj->m * obj->n * sizeof(float));
    obj->x = (float*)malloc(obj->n * sizeof(float));
    obj->b = (float*)malloc(obj->m * sizeof(float));
    obj->M = (float*)malloc(obj->n * obj->m * sizeof(float));
    return obj;
}

// 预计算(A^T * A)^(-1) * A^T
void LeastSquare_f32_PreCompute(LeastSquare_f32* obj){
    // A^T * A
    float* ATA = (float*)malloc(obj->n * obj->n * sizeof(float));
    memset(ATA, 0, obj->n * obj->n * sizeof(float));
    for(int i = 0; i < obj->n; i++){
        for(int j = 0; j < obj->n; j++){
            for(int k = 0; k < obj->m; k++){
                ATA[i * obj->n + j] += obj->A[k * obj->n + i] * obj->A[k * obj->n + j];
            }
        }
    }

    // (A^T * A)^(-1)
    float* invATA = (float*)malloc(obj->n * obj->n * sizeof(float));
    memset(invATA, 0, obj->n * obj->n * sizeof(float));
    if(obj->n == 2){
        float det = ATA[0] * ATA[3] - ATA[1] * ATA[2];
        invATA[0] = ATA[3] / det;
        invATA[1] = -ATA[1] / det;
        invATA[2] = -ATA[2] / det;
        invATA[3] = ATA[0] / det;
    } else {
        // 待实现, 目前直接返回单位阵
        for(int i = 0; i < obj->n; i++){
            invATA[i * obj->n + i] = 1;
        }
    }

    // M = (A^T * A)^(-1) * A^T
    memset(obj->M, 0, obj->n * obj->m * sizeof(float));
    for(int i = 0; i < obj->n; i++){
        for(int j = 0; j < obj->m; j++){
            for(int k = 0; k < obj->n; k++){
                obj->M[i * obj->m + j] += invATA[i * obj->n + k] * obj->A[j * obj->n + k];
            }
        }
    }

    free(ATA);
    free(invATA);
}

// 计算X=Mb
void LeastSquare_f32_Solve(LeastSquare_f32* obj){
    memset(obj->x, 0, obj->n * sizeof(float));
    for(int i = 0; i < obj->n; i++){
        for(int j = 0; j < obj->m; j++){
            obj->x[i] += obj->M[i * obj->m + j] * obj->b[j];
        }
    }
}