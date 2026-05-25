#include <cuda_runtime.h>
#include <math_functions.h>
#include <curand_kernel.h>
#include "include/libc_enhanced.h"
#include "include/error_lib.h"
#include <stdio.h>
#include "include/int_gpu.h"

typedef void (*launcher)(void*, int);

template <typename T>

//add

__global__ void addk(T *arr1, T *arr2, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr1[i] += arr2[i];
    }
}

//subtract
template <typename T>
__global__ void subk(T *arr1, T *arr2, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr1[i] -= arr2[i];
    }
}

//multiply
template <typename T>
__global__ void mulk(T *arr1, T *arr2, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr1[i] *= arr2[i];
    }
}

//divide
template <typename T>
__global__ void divk(T *arr1, T *arr2, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr1[i] /= arr2[i];
    }
}

//power
template <typename T>
__global__ void powk(T *arr1, T *arr2, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr1[i] = powf(arr1[i], arr2[i]);
    }
}

//square root
template <typename T>
__global__ void sqrtk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = sqrtf(arr[i]);
    }
}

//exponential
template <typename T>
__global__ void expk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = expf(arr[i]);
    }
}

//logarithmic
template <typename T>
__global__ void logk(T *arr, int len, int base) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = log10f(arr[i]) / log10f(base);
    }
}

//floor
template <typename T>
__global__ void floork(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = floorf(arr[i]);
    }
}

//ceiling
template <typename T>
__global__ void ceilk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = ceilf(arr[i]);
    }
}

//round
template <typename T>
__global__ void roundk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = roundf(arr[i]);
    }
}

//sine
template <typename T>
__global__ void sinek(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = sinf(arr[i]);
    }
}

//cosine
template <typename T>
__global__ void cosk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = cosf(arr[i]);
    }
}

//tangent
template <typename T>
__global__ void tank(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] = tanf(arr[i]);
    }
}

//add by
template <typename T>
__global__ void addbyk(T *arr, T x, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;
    
    if (i < len) {
        arr[i] += x;
    }
}

//subtract by
template <typename T>
__global__ void subbyk(T *arr, T x, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] -= x;
    }
}

//multiply by
template <typename T>
__global__ void mulbyk(T *arr, T x, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] *= x;
    }
}

//divide by
template <typename T>
__global__ void divbyk(T *arr, T x, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
       arr[i] /= x;
    }
}

//power by
template <typename T>
__global__ void powbyk(T *arr, T x, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = powf(arr[i], x);
    }
}

//arcsine

template <typename T>
__global__ void asinek(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = asinf(arr[i]);
    }
}
//arrcosine
template <typename T>
__global__ void acosk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = acosf(arr[i]);
    }
}
//Arctangent
template <typename T>
__global__ void atank(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = atanf(arr[i]);
    }
}
//hyperbolic sine
template <typename T>
__global__ void sinehk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = sinhf(arr[i]);
    }
}
//hyperbolic cosine
template <typename T>
__global__ void coshk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = coshf(arr[i]);
    }
}
//hyperbolic tangent
template <typename T>
__global__ void tanhk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = tanhf(arr[i]);
    }
}

//absolute value
template <typename T>
__global__ void absk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = abs(arr[i]);
    }
}

template <typename T>
__global__ void sigmoidk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        T x = powf(2.71828, arr[i] * -1);
        x++;
        arr[i] = 1 / x;
    }
}

/*
template for kernels
template <typename T>
__global__ void acosk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = 
    }
}

*/



//generate random array
template <typename T>
__global__ void gen_rnd_arrk(T *arr, int seed, int multiplier, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        curandState state;
        curand_init(seed, i, 0, &state);

        arr[i] = curand_uniform(&state) * multiplier;
    }
}




//wrappers


void launchAdd(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case DT_INT:
            addk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case DT_FLOAT:
            addk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case DT_DOUBLE:
            addk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchAdd, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchSub(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case DT_INT:
            subk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case DT_FLOAT:
            subk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case DT_DOUBLE:
            subk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchSub, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchMul(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case DT_INT:
            mulk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case DT_FLOAT:
            mulk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case DT_DOUBLE:
            mulk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchMul, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchDiv(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case DT_INT:
            divk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case DT_FLOAT:
            divk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case DT_DOUBLE:
            divk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchDiv, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchPow(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case DT_INT:
            powk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case DT_FLOAT:
            powk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case DT_DOUBLE:
            powk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchPow, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchSqrt(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            sqrtk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            sqrtk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            sqrtk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchSqrt, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchExp(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            expk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            expk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            expk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchExp, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchLog(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            logk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base, arg->len);
            break;
        case DT_FLOAT:
            logk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base, arg->len);
            break;
        case DT_DOUBLE:
            logk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchLog, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchFloor(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            floork<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            floork<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            floork<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchFloor, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchCeil(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            ceilk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            ceilk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            ceilk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchCeil, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchRound(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            roundk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            roundk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            roundk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchRound, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchSine(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            sinek<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            sinek<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            sinek<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchSine, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchCos(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            cosk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            cosk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            cosk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchCos, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchTan(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            tank<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            tank<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            tank<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchTan, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchAddby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            addbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base, arg->len);
            break;
        case DT_FLOAT:
            addbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case DT_DOUBLE:
            addbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchAddby, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchSubby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            subbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base,  arg->len);
            break;
        case DT_FLOAT:
            subbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case DT_DOUBLE:
            subbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchSubby, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchMulby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            mulbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base,  arg->len);
            break;
        case DT_FLOAT:
            mulbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case DT_DOUBLE:
            mulbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchMulby, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchDivby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            divbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base,  arg->len);
            break;
        case DT_FLOAT:
            divbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case DT_DOUBLE:
            divbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchDivby, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchPowby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            powbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base,  arg->len);
            break;
        case DT_FLOAT:
            powbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case DT_DOUBLE:
            powbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchPowby, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchRndArr(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;
    unsigned int seed;

    switch(arg->type) {
        case DT_INT:
            seed = 0x1A2B3C4D;
            gen_rnd_arrk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, seed, arg->base, arg->len);
            break;
        case DT_FLOAT:
            seed = 0x1A2B3C4D;
            gen_rnd_arrk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, seed, arg->base, arg->len);
            break;
        case DT_DOUBLE:
            seed = 0x1A2B3C4D;
            gen_rnd_arrk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, seed, arg->base, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchRndArr, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchAsine(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            asinek<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            asinek<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            asinek<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchAsine, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchAcos(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            acosk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            acosk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            acosk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchAcos, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchAtan(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            atank<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            atank<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            atank<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchAtan, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchSineh(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            sinehk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            sinehk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            sinehk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchSineh, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchCosh(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            coshk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            coshk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            coshk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchCosh, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchTanh(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            tanhk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            tanhk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            tanhk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchTanh, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchSigmoid(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            sigmoidk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            sigmoidk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            sigmoidk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchSigmoid, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

void launchAbs(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case DT_INT:
            absk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case DT_FLOAT:
            absk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case DT_DOUBLE:
            absk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            create_error(WRONG_DATATYPE, "function launchSigmoid, expected DT_INT, DT_FLOAT, or DT_DOUBLE, instead got something else. Check all times you called any compute function and set argument use_gpu to true", NULL);
            break;
    }
    return;
}

//dispatcher

launcher l_table[] = {launchAdd, launchSub, launchMul, launchDiv, launchPow, launchSqrt, launchExp, launchLog, 
                      launchFloor, launchCeil, launchRound, launchSine, launchCos, launchTan, launchAddby, 
                      launchSubby, launchMulby, launchDivby, launchPowby, launchRndArr, launchAsine, launchAcos, launchAtan,
                      launchSineh, launchCosh, launchTanh, launchSigmoid, launchAbs};

void LaunchGPU(void *args, int id) {
    //allocate and copy memory
    int threadsPerBlock;

    if (id <= 4) {

        type1Args *arg = (type1Args*)args;
        void *dest1, *dest2;
        
        if (arg->type == DT_DOUBLE) threadsPerBlock = 128;
        else threadsPerBlock = 256;

        cudaMalloc((void**)&dest1, sizes[arg->type] * arg->len);
        cudaMalloc((void**)&dest2, sizes[arg->type] * arg->len);

        cudaMemcpy(dest1, arg->arr1, sizes[arg->type] * arg->len, cudaMemcpyHostToDevice);
        cudaMemcpy(dest1, arg->arr1, sizes[arg->type] * arg->len, cudaMemcpyHostToDevice);
        

        type1Args kernel_args = {dest1, dest2, arg->len, arg->type};
        
        l_table[id]((void*)&kernel_args, threadsPerBlock);

        cudaDeviceSynchronize();


        cudaMemcpy(arg->arr1, dest1, arg->len * sizes[arg->type], cudaMemcpyDeviceToHost);
        cudaMemcpy(arg->arr2, dest2, arg->len * sizes[arg->type], cudaMemcpyDeviceToHost);
        
        cudaFree(dest1);
        cudaFree(dest2);

        return;
    }

    else {
        type2Args *arg = (type2Args*)args;

        void *dest;

        if (arg->type == DT_DOUBLE) threadsPerBlock = 256;
        else threadsPerBlock = 512;

        cudaMalloc((void**)&dest, sizes[arg->type] * arg->len);    
        cudaMemcpy(dest, arg->arr, sizes[arg->type] * arg->len, cudaMemcpyHostToDevice);

        type2Args kernel_args = {dest, arg->len, arg->base, arg->type};
        l_table[id]((void*)&kernel_args, threadsPerBlock);

        cudaDeviceSynchronize();

        cudaMemcpy(arg->arr, dest, arg->len * sizes[arg->type], cudaMemcpyDeviceToHost);
        
        cudaFree(dest);
        return;
    }
}