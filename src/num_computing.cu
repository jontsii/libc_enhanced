#include <cuda_runtime.h>
#include <math_functions.h>
#include <curand_kernel.h>
#include "libc_enhanced.h"
#include <stdio.h>
#include "int_gpu.h"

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

template <typename T>
__global__ void asinek(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = asinf(arr[i]);
    }
}

template <typename T>
__global__ void acosk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = acosf(arr[i]);
    }
}

template <typename T>
__global__ void atank(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = atanf(arr[i]);
    }
}

template <typename T>
__global__ void sinehk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = sinhf(arr[i]);
    }
}

template <typename T>
__global__ void coshk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = coshf(arr[i]);
    }
}

template <typename T>
__global__ void tanhk(T *arr, int len) {
    int i = blockIdx.x * blockDim.x + threadIdx.x;

    if (i < len) {
        arr[i] = tanhf(arr[i]);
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
        case TYPE_INT:
            addk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case TYPE_FLOAT:
            addk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case TYPE_DOUBLE:
            addk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchSub(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            subk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case TYPE_FLOAT:
            subk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case TYPE_DOUBLE:
            subk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchMul(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            mulk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case TYPE_FLOAT:
            mulk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case TYPE_DOUBLE:
            mulk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchDiv(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            divk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case TYPE_FLOAT:
            divk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case TYPE_DOUBLE:
            divk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchPow(void *args, int threadsPerBlock) {
    type1Args *arg = (type1Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            powk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr1, (int*)arg->arr2, arg->len);
            break;
        case TYPE_FLOAT:
            powk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr1, (float*)arg->arr2, arg->len);
            break;
        case TYPE_DOUBLE:
            powk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr1, (double*)arg->arr2, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchSqrt(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            sqrtk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            sqrtk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            sqrtk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchExp(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            expk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            expk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            expk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchLog(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            logk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base, arg->len);
            break;
        case TYPE_FLOAT:
            logk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base, arg->len);
            break;
        case TYPE_DOUBLE:
            logk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchFloor(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            floork<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            floork<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            floork<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchCeil(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            ceilk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            ceilk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            ceilk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchRound(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            roundk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            roundk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            roundk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchSine(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            sinek<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            sinek<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            sinek<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchCos(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            cosk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            cosk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            cosk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchTan(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            tank<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            tank<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            tank<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchAddby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            addbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base, arg->len);
            break;
        case TYPE_FLOAT:
            addbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_DOUBLE:
            addbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchSubby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            subbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_FLOAT:
            subbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_DOUBLE:
            subbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchMulby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            mulbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_FLOAT:
            mulbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_DOUBLE:
            mulbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchDivby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            divbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_FLOAT:
            divbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_DOUBLE:
            divbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchPowby(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            powbyk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_FLOAT:
            powbyk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->base,  arg->len);
            break;
        case TYPE_DOUBLE:
            powbyk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->base,  arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchRndArr(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;
    unsigned int seed;

    switch(arg->type) {
        case TYPE_INT:
            seed = 0x1A2B3C4D;
            gen_rnd_arrk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, seed, arg->base, arg->len);
            break;
        case TYPE_FLOAT:
            seed = 0x1A2B3C4D;
            gen_rnd_arrk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, seed, arg->base, arg->len);
            break;
        case TYPE_DOUBLE:
            seed = 0x1A2B3C4D;
            gen_rnd_arrk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, seed, arg->base, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchAsine(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            asinek<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            asinek<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            asinek<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchAcos(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            acosk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            acosk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            acosk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchAtan(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            atank<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            atank<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            atank<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchSineh(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            sinehk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            sinehk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            sinehk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchCosh(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            coshk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            coshk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            coshk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

void launchTanh(void *args, int threadsPerBlock) {
    type2Args *arg = (type2Args*)args;

    switch(arg->type) {
        case TYPE_INT:
            tanhk<int><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((int*)arg->arr, arg->len);
            break;
        case TYPE_FLOAT:
            tanhk<float><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((float*)arg->arr, arg->len);
            break;
        case TYPE_DOUBLE:
            tanhk<double><<<ceil(arg->len / threadsPerBlock), threadsPerBlock>>>((double*)arg->arr, arg->len);
            break;
        default:
            //throw error
            break;
    }
    return;
}

//dispatcher

launcher l_table[] = {launchAdd, launchSub, launchMul, launchDiv, launchPow, launchSqrt, launchExp, launchLog, 
                      launchFloor, launchCeil, launchRound, launchSine, launchCos, launchTan, launchAddby, 
                      launchSubby, launchMulby, launchDivby, launchPowby, launchRndArr, launchAsine, launchAcos, launchAtan,
                      launchSineh, launchCosh, launchTanh};

void LaunchGPU(void *args, int id) {
    //allocate and copy memory
    int threadsPerBlock;

    if (id <= 4) {

        type1Args *arg = (type1Args*)args;
        void *dest1, *dest2;
        
        if (arg->type == TYPE_DOUBLE) {
            threadsPerBlock = 128;
            cudaMalloc((void**)&dest1, sizeof(double) * arg->len);
            cudaMalloc((void**)&dest2, sizeof(double) * arg->len);

            cudaMemcpy(dest1, arg->arr1, sizeof(double) * arg->len, cudaMemcpyHostToDevice);
            cudaMemcpy(dest1, arg->arr1, sizeof(double) * arg->len, cudaMemcpyHostToDevice);
        }
        else {
            threadsPerBlock = 256;
            cudaMalloc((void**)&dest1, sizeof(int) * arg->len); //int and float are 32 bits
            cudaMalloc((void**)&dest2, sizeof(int) * arg->len); //int and float are 32 bits

            cudaMemcpy(dest1, arg->arr1, sizeof(int) * arg->len, cudaMemcpyHostToDevice); //int and float are 32 bits
            cudaMemcpy(dest1, arg->arr1, sizeof(int) * arg->len, cudaMemcpyHostToDevice); //int and float are 32 bits
        }

        type1Args kernel_args = {dest1, dest2, arg->len, arg->type};
        
        l_table[id]((void*)&kernel_args, threadsPerBlock);
        if (cudaGetLastError() != cudaSuccess) printf("%s", cudaGetErrorString);

        cudaDeviceSynchronize();

        if (arg->type == TYPE_DOUBLE) {
            cudaMemcpy(arg->arr1, dest1, arg->len * sizeof(double), cudaMemcpyDeviceToHost);
            cudaMemcpy(arg->arr2, dest2, arg->len * sizeof(double), cudaMemcpyDeviceToHost);
        }

        else {
            cudaMemcpy(arg->arr1, dest1, arg->len * sizeof(int), cudaMemcpyDeviceToHost); //int and float are 32 bits
            cudaMemcpy(arg->arr1, dest1, arg->len * sizeof(int), cudaMemcpyDeviceToHost); //int and float are 32 bits
        }

        cudaFree(dest1);
        cudaFree(dest2);

        return;
    }

    else {

        type2Args *arg = (type2Args*)args;

        void *dest;

        if (arg->type == TYPE_DOUBLE) {
            threadsPerBlock = 256;
            cudaMalloc((void**)&dest, sizeof(double) * arg->len);
            
            cudaMemcpy(dest, arg->arr, sizeof(double) * arg->len, cudaMemcpyHostToDevice);
        }

        else {
            threadsPerBlock = 512;
            cudaMalloc((void**)&dest, sizeof(int) * arg->len); //int and float are 32 bits

            cudaMemcpy(dest, arg->arr, sizeof(int) * arg->len, cudaMemcpyHostToDevice);
        }

        type2Args kernel_args = {dest, arg->len, arg->base, arg->type};
        l_table[id]((void*)&kernel_args, threadsPerBlock);

        cudaDeviceSynchronize();

        if (arg->type == TYPE_DOUBLE) {
            cudaMemcpy(arg->arr, dest, arg->len * sizeof(double), cudaMemcpyDeviceToHost);
        }
        else {
            cudaMemcpy(arg->arr, dest, arg->len * sizeof(int), cudaMemcpyDeviceToHost); //int and float are 32 bits
        }
        
        cudaFree(dest);
        return;
    }
}