#include "include/libc_enhanced.h"
#include "include/int_gpu.h"
#include "include/sort_lib.h"
#include "include/search_lib.h"
#include "include/string_lib.h"
#include <math.h>
#include <stdlib.h>
#include <stdio.h>
#include <string.h>

// use -fopenmp flag when compiling

void addCPU_int(int *arr1, int *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] += arr2[i];
    }
    return;
}

void addCPU_flt(float *arr1, float *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] += arr2[i];
    }
    return;
}

void addCPU_dbl(double *arr1, double *arr2, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] += arr2[i];
    }
    return;
}

//subtract

void subCPU_int(int *arr1, int *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] -= arr2[i];
    }
    return;
}

void subCPU_flt(float *arr1, float *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] -= arr2[i];
    }
    return;
}

void subCPU_dbl(double *arr1, double *arr2, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] -= arr2[i];
    }
    return;
}

//multiply

void mulCPU_int(int *arr1, int *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] *= arr2[i];
    }
    return;
}

void mulCPU_flt(float *arr1, float *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] *= arr2[i];
    }
    return;
}

void mulCPU_dbl(double *arr1, double *arr2, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] *= arr2[i];
    }
    return;
}

//divide

void divCPU_int(int *arr1, int *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] /= arr2[i];
    }
    return;
}

void divCPU_flt(float *arr1, float *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] /= arr2[i];
    }
    return;
}

void divCPU_dbl(double *arr1, double *arr2, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] /= arr2[i];
    }
    return;
}

//power

void powCPU_int(int *arr1, int *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] ^= arr2[i];
    }
    return;
}

void powCPU_flt(float *arr1, float *arr2, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = pow(arr1[i], arr2[i]);
    }
    return;
}

void powCPU_dbl(double *arr1, double *arr2, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] = pow(arr1[i], arr2[i]);
    }
    return;
}

//square root

void sqrtCPU_int(int *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = sqrt(arr1[i]);
    }
    return;
}

void sqrtCPU_flt(float *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = sqrt(arr1[i]);
    }
    return;
}

void sqrtCPU_dbl(double *arr1, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] += sqrt(arr1[i]);
    }
    return;
}

//logarithmic

void logCPU_int(int *arr1, int base, int len) {
    int temp;
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        temp = arr1[i];
        arr1[i] = log10(temp) / log10(base);
    }
    return;
}

void logCPU_flt(float *arr1, int base, int len) {
    int temp;
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        temp = arr1[i];
        arr1[i] = log10(temp) / log10(base);
    }
    return;
}

void logCPU_dbl(double *arr1, int base, int len) {
    int temp;
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        temp = arr1[i];
        arr1[i] = log10(temp) / log10(base);
    }
    return;
}

//exponential

void expCPU_int(int *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = exp(arr1[i]);
    }
    return;
}

void expCPU_flt(float *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = exp(arr1[i]);
    }
    return;
}

void expCPU_dbl(double *arr1, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] = exp(arr1[i]);
    }
    return;
}

//sine

void sinCPU_int(int *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = cos(arr1[i]);
    }
    return;
}

void sinCPU_flt(float *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = cos(arr1[i]);
    }
    return;
}

void sinCPU_dbl(double *arr1, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] = cos(arr1[i]);
    }
    return;
}

//cosine

void cosCPU_int(int *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = cos(arr1[i]);
    }
    return;
}

void cosCPU_flt(float *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = cos(arr1[i]);
    }
    return;
}

void cosCPU_dbl(double *arr1, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] = cos(arr1[i]);
    }
    return;
}

//tangent

void tanCPU_int(int *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = tan(arr1[i]);
    }
    return;
}

void tanCPU_flt(float *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = tan(arr1[i]);
    }
    return;
}

void tanCPU_dbl(double *arr1, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] = tan(arr1[i]);
    }
    return;
}

//floor

void floorCPU_flt(float *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = floor(arr1[i]);
    }
    return;
}

void floorCPU_dbl(double *arr1, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] = floor(arr1[i]);
    }
    return;
}

//ceiling

void ceilCPU_flt(float *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = ceil(arr1[i]);
    }
    return;
}

void ceilCPU_dbl(double *arr1, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] = ceil(arr1[i]);
    }
    return;
}

//round

void roundCPU_flt(float *arr1, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr1[i] = round(arr1[i]);
    }
    return;
}

void roundCPU_dbl(double *arr1, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr1[i] = round(arr1[i]);
    }
    return;
}

//mean

double mean_int(int *arr, int len) {
    int total;
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        total += arr[i];
    }
    return total / len;
}

double mean_flt(float *arr, int len) {
    int total;
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        total += arr[i];
    }
    return total / len;
}

double mean_dbl(double *arr, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    int total;
    for (int i = 0; i < len; i++) {
        total += arr[i];
    }
    return total / len;
}

//median

int median_int(int *arr, int len) {
    int *copy = malloc(len * sizeof(int));
    memcpy(copy, arr, sizeof(int) * len);
    
    merge_sort(copy, len, TYPE_INT);
    
    if (len % 2 == 0) { //even
        int val1 = arr[len / 2];
        int val2 = arr[len / 2 + 1];
        return (val1 + val2) / 2;
    }
    else return arr[(int)(len / 2)];
}

int median_flt(float *arr, int len) {
    int *copy = malloc(len * sizeof(int));
    memcpy(copy, arr, sizeof(float) * len);
    
    merge_sort(copy, len, TYPE_INT);
    
    if (len % 2 == 0) { //even
        int val1 = arr[len / 2];
        int val2 = arr[len / 2 + 1];
        return (val1 + val2) / 2;
    }
    else return arr[(int)(len / 2)];
}

int median_dbl(double *arr, int len) {
    int *copy = malloc(len * sizeof(int));
    memcpy(copy, arr, sizeof(double) * len);
    
    merge_sort(copy, len, TYPE_INT);
    
    if (len % 2 == 0) { //even
        int val1 = arr[len / 2];
        int val2 = arr[len / 2 + 1];
        return (val1 + val2) / 2;
    }
    else return arr[(int)(len / 2)];
}

//standard deviation

double stdev_int(int *arr, int len, bool useGPU) {
    double mean = mean_int(arr, len);
    double *deviations = malloc(sizeof(double) * len);
    double *deviations_squared = malloc(sizeof(double) * len);

    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        deviations[i] = arr[i] - mean;
        deviations_squared[i] = pow(deviations[i], 2);
    }

    double dev_sqrd_mean = mean_dbl(deviations_squared, len);
    return sqrt(dev_sqrd_mean);
}

double stdev_flt(float *arr, int len, bool useGPU) {
    double mean = mean_flt(arr, len);
    double *deviations = malloc(sizeof(double) * len);
    double *deviations_squared = malloc(sizeof(double) * len);

    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        deviations[i] = arr[i] - mean;
        deviations_squared[i] = pow(deviations[i], 2);
    }

    double dev_sqrd_mean = mean_dbl(deviations_squared, len);
    return sqrt(dev_sqrd_mean);
}

double stdev_dbl(double *arr, int len, bool useGPU) {
    double mean = mean_dbl(arr, len);
    double *deviations = malloc(sizeof(double) * len);
    double *deviations_squared = malloc(sizeof(double) * len);

    for (int i = 0; i < len; i++) {
        deviations[i] = arr[i] - mean;
        deviations_squared[i] = pow(deviations[i], 2);
    }

    double dev_sqrd_mean = mean_dbl(deviations_squared, len);
    return sqrt(dev_sqrd_mean);
}

//summary:

int sum_int(int *arr, int len) {
    int total = 0;
    for (int i = 0; i < len; i++) {
        total += arr[i];        
    }
    return total;
}

float sum_flt(float *arr, int len) {
    float total = 0;
    for (int i = 0; i < len; i++) {
        total += arr[i];
    }
    return total;
}

double sum_dbl(double *arr, int len) {
    double total = 0;
    for (int i = 0; i < len; i++) {
        total += arr[i];
    }
    return total;
}

//min

double cmpt_min(void *arr, int len, numberType type) {
    void *arr_copy;
    if (type == TYPE_DOUBLE) {
        arr_copy = malloc(sizeof(double) * len);
        memcpy(arr_copy, arr, sizeof(double) * len);
    }
    else {
        arr_copy = malloc(sizeof(float) * len);
        memcpy(arr_copy, arr, sizeof(double) * len);
    }

    merge_sort(arr_copy, len, type);
    double min;
    if (type == TYPE_DOUBLE) memcpy(&min, arr_copy, sizeof(double));
    else memcpy(&min, arr_copy, sizeof(float));
    
    free(arr_copy);
    return min;
}

//max

double cmpt_max(void *arr, int len, numberType type) {
    void *arr_copy;
    if (type == TYPE_DOUBLE) {
        arr_copy = malloc(sizeof(double) * len);
        memcpy(arr_copy, arr, sizeof(double) * len);
    }
    else {
        arr_copy = malloc(sizeof(float) * len);
        memcpy(arr_copy, arr, sizeof(double) * len);
    }

    merge_sort(arr_copy, len, type);
    double min;
    if (type == TYPE_DOUBLE) memcpy(&min, (double*)arr_copy + (len - 1), sizeof(double));
    else memcpy(&min, (int*)arr_copy + (len - 1), sizeof(float));
    
    free(arr_copy);
    return min;
}

//search min

int search_min(void *arr, int len, numberType type) {
    double min_val = cmpt_min(arr, len, type);
    int index = linear_search(arr, len, &min_val, type);
    return index;
}

//search max

int search_max(void *arr, int len, numberType type) {
    double max_val = cmpt_max(arr, len, type);
    int index = linear_search(arr, len, &max_val, type);
    return index;
}

//product

double product_int(int *arr, int len) {
    double total = 0;
    for (int i = 0; i < len; i++) {
        total *= arr[i];
    }
    return total;
}

double product_flt(float *arr, int len) {
    double total = 0;
    for (int i = 0; i < len; i++) {
        total *= arr[i];
    }
    return total;
}

double product_dbl(double *arr, int len) {
    double total = 0;
    for (int i = 0; i < len; i++) {
        total *= arr[i];
    }
    return total;
}

//percentile

int percentile_int(int *arr, int len, int percentile) {
    int *copy = malloc(sizeof(int) * len);
    memcpy(copy, arr, sizeof(int) * len);

    merge_sort(copy, len, TYPE_INT);

    int index = percentile / 100 * (len - 1);
    free(copy);
    return index;
}

float percentile_flt(float *arr, int len, int percentile) {
    int *copy = malloc(sizeof(float) * len);
    memcpy(copy, arr, sizeof(float) * len);

    merge_sort(copy, len, TYPE_FLOAT);

    int index = percentile / 100 * (len - 1);
    free(copy);
    return index;
}

double percentile_dbl(double *arr, int len, int percentile) {
    int *copy = malloc(sizeof(double) * len);
    memcpy(copy, arr, sizeof(double) * len);

    merge_sort(copy, len, TYPE_DOUBLE);

    int index = percentile / 100 * (len - 1);
    free(copy);
    return index;
}

//addby
void addbyCPU_int(int *arr, int x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] += x;
    }
    return;
}

void addbyCPU_flt(float *arr, float x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] += x;
    }
    return;
}

void addbyCPU_dbl(double *arr, double x, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr[i] += x;
    }
    return;
}

//subby

void subbyCPU_int(int *arr, int x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] -= x;
    }
    return;
}

void subbyCPU_flt(float *arr, float x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] -= x;
    }
    return;
}

void subbyCPU_dbl(double *arr, double x, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr[i] -= x;
    }
    return;
}

//mulby

void mulbyCPU_int(int *arr, int x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] *= x;
    }
    return;
}

void mulbyCPU_flt(float *arr, float x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] *= x;
    }
    return;
}

void mulbyCPU_dbl(double *arr, double x, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr[i] *= x;
    }
    return;
}

//divby

void divbyCPU_int(int *arr, int x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] /= x;
    }
    return;
}

void divbyCPU_flt(float *arr, float x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] /= x;
    }
    return;
}

void divbyCPU_dbl(double *arr, double x, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr[i] /= x;
    }
    return;
}

//powby
void powbyCPU_int(int *arr, int x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] = pow(arr[i], x);
    }
    return;
}

void powbyCPU_flt(float *arr, float x, int len) {
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] = pow(arr[i], x);
    }
    return;
}

void powbyCPU_dbl(double *arr, double x, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    for (int i = 0; i < len; i++) {
        arr[i] = pow(arr[i], x);
    }
    return;
}

//gen_rnd_arr

void rnd_arrCPU_int(int *arr, int len) {
    srand(0x1A2B3C4D);
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] = rand();
    }
    return;
}

void rnd_arrCPU_flt(float *arr, int len) {
    srand(0x1A2B3C4D);
    #pragma omp simd simdlen(16) aligned(arr1,arr2:32)
    for (int i = 0; i < len; i++) {
        arr[i] = rand() / 12.34;
    }
    return;
}

void rnd_arrCPU_dbl(double *arr, int len) {
    #pragma omp simd simdlen(8) aligned(arr1,arr2:64)
    srand(0x1A2B3C4D);
    for (int i = 0; i < len; i++) {
        arr[i] = rand() / 12.34;
    }
    return;
}

//APIs

EXPORT void add(void *arr1, void *arr2, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type1Args args = {arr1, arr2, len, type};
        
        LaunchGPU((void*)&args, 0);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                addCPU_int((int*)arr1, (int*)arr2, len);
                break;
            case TYPE_FLOAT:
                addCPU_flt((float*)arr1, (float*)arr2, len);
                break;
            case TYPE_DOUBLE:
                addCPU_dbl((double*)arr1, (double*)arr2, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void subtract(void *arr1, void *arr2, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type1Args args = {arr1, arr2, len, type};
        
        LaunchGPU((void*)&args, 1);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                subCPU_int((int*)arr1, (int*)arr2, len);
                break;
            case TYPE_FLOAT:
                subCPU_flt((float*)arr1, (float*)arr2, len);
                break;
            case TYPE_DOUBLE:
                subCPU_dbl((double*)arr1, (double*)arr2, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void multiply(void *arr1, void *arr2, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type1Args args = {arr1, arr2, len, type};
        
        LaunchGPU((void*)&args, 2);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                mulCPU_int((int*)arr1, (int*)arr2, len);
                break;
            case TYPE_FLOAT:
                mulCPU_flt((float*)arr1, (float*)arr2, len);
                break;
            case TYPE_DOUBLE:
                mulCPU_dbl((double*)arr1, (double*)arr2, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void divide(void *arr1, void *arr2, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type1Args args = {arr1, arr2, len, type};
        
        LaunchGPU((void*)&args, 3);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                divCPU_int((int*)arr1, (int*)arr2, len);
                break;
            case TYPE_FLOAT:
                divCPU_flt((float*)arr1, (float*)arr2, len);
                break;
            case TYPE_DOUBLE:
                divCPU_dbl((double*)arr1, (double*)arr2, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void power(void *arr1, void *arr2, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type1Args args = {arr1, arr2, len, type};
        
        LaunchGPU((void*)&args, 4);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                powCPU_int((int*)arr1, (int*)arr2, len);
                break;
            case TYPE_FLOAT:
                powCPU_flt((float*)arr1, (float*)arr2, len);
                break;
            case TYPE_DOUBLE:
                powCPU_dbl((double*)arr1, (double*)arr2, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void square_root(void *arr, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, 0, type};
        
        LaunchGPU((void*)&args, 5);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                sqrtCPU_int((int*)arr, len);
                break;
            case TYPE_FLOAT:
                sqrtCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                sqrtCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void expontential(void *arr, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, 0, type};
        
        LaunchGPU((void*)&args, 6);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                expCPU_int((int*)arr, len);
                break;
            case TYPE_FLOAT:
                expCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                expCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void logarithmic(void *arr, int len, numberType type, int base, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, base, type};
        
        LaunchGPU((void*)&args, 7);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                logCPU_int((int*)arr, base, len);
                break;
            case TYPE_FLOAT:
                logCPU_flt((float*)arr, base, len);
                break;
            case TYPE_DOUBLE:
                logCPU_dbl((double*)arr, base, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void sine(void *arr, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, 0, type};
        
        LaunchGPU((void*)&args, 8);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                sinCPU_int((int*)arr, len);
                break;
            case TYPE_FLOAT:
                sinCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                sinCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void cosine(void *arr, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, 0, type};
        
        LaunchGPU((void*)&args, 9);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                cosCPU_int((int*)arr, len);
                break;
            case TYPE_FLOAT:
                cosCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                cosCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void tangent(void *arr, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, 0, type};
        
        LaunchGPU((void*)&args, 10);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                tanCPU_int((int*)arr, len);
                break;
            case TYPE_FLOAT:
                tanCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                tanCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void cmpt_floor(void *arr, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, 0, type};
        
        LaunchGPU((void*)&args, 12);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                break;
            case TYPE_FLOAT:
                floorCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                floorCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void ceiling(void *arr, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, 0, type};
        
        LaunchGPU((void*)&args, 13);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                break;
            case TYPE_FLOAT:
                ceilCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                ceilCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void cmpt_round(void *arr, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, 0, type};
        
        LaunchGPU((void*)&args, 14);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                break;
            case TYPE_FLOAT:
                roundCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                roundCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT double mean(void *arr, int len, numberType type) {
    switch (type) {
        case TYPE_INT:
            return mean_int((int*)arr, len);
            break;
        case TYPE_FLOAT:
            return mean_flt((float*)arr, len);
            break;
        case TYPE_DOUBLE:
            return mean_dbl((double*)arr, len);
            break;
        default:
            //throw error
            break;
    }
}

EXPORT double median(void *arr, int len, numberType type) {
    switch (type) {
        case TYPE_INT:
            return median_int((int*)arr, len);
            break;
        case TYPE_FLOAT:
            return median_flt((float*)arr, len);
            break;
        case TYPE_DOUBLE:
            return median_dbl((double*)arr, len);
            break;
        default:
            //throw error
            break;
    }
}

EXPORT double summary(void *arr, int len, numberType type) {
    switch (type) {
        case TYPE_INT:
            return sum_int((int*)arr, len);
            break;
        case TYPE_FLOAT:
            return sum_flt((float*)arr, len);
            break;
        case TYPE_DOUBLE:
            return sum_dbl((double*)arr, len);
            break;
        default:
            //throw error
            break;
    }
}

EXPORT double percentile(void *arr, int percent, int len, numberType type) {
    switch (type) {
        case TYPE_INT:
            return percentile_int((int*)arr, percent, len);
            break;
        case TYPE_FLOAT:
            return percentile_flt((float*)arr, percent, len);
            break;
        case TYPE_DOUBLE:
            return percentile_dbl((double*)arr, percent, len);
            break;
        default:
            //throw error
            break;
    }
}

EXPORT double product(void *arr, int len, numberType type) {
    switch (type) {
        case TYPE_INT:
            return product_int((int*)arr, len);
            break;
        case TYPE_FLOAT:
            return product_flt((float*)arr, len);
            break;
        case TYPE_DOUBLE:
            return product_dbl((double*)arr, len);
            break;
        default:
            //throw error
            break;
    }
}

EXPORT void generate_random_array(void *arr, int len, int multiplier, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr, len, multiplier, type};

        LaunchGPU((void*)&args, 19);
    }
    else {
        switch (type) {
            case TYPE_INT:
                return rnd_arrCPU_int((int*)arr, len);
                break;
            case TYPE_FLOAT:
                return rnd_arrCPU_flt((float*)arr, len);
                break;
            case TYPE_DOUBLE:
                return rnd_arrCPU_dbl((double*)arr, len);
                break;
            default:
                //throw error
                break;
        }
    }
    return;
}

EXPORT void addby(void *arr1, double x, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr1, len, x, type};
        
        LaunchGPU((void*)&args, 14);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                addbyCPU_int((int*)arr1, x, len);
                break;
            case TYPE_FLOAT:
                addbyCPU_flt((float*)arr1, x, len);
                break;
            case TYPE_DOUBLE:
                addbyCPU_dbl((double*)arr1, x, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void subtract_by(void *arr1, double x, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr1, len, x, type};
        
        LaunchGPU((void*)&args, 15);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                subbyCPU_int((int*)arr1, x, len);
                break;
            case TYPE_FLOAT:
                subbyCPU_flt((float*)arr1, x, len);
                break;
            case TYPE_DOUBLE:
                subbyCPU_dbl((double*)arr1, x, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void multiply_by(void *arr1, double x, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr1, len, x, type};
        
        LaunchGPU((void*)&args, 16);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                mulbyCPU_int((int*)arr1, x, len);
                break;
            case TYPE_FLOAT:
                mulbyCPU_flt((float*)arr1, x, len);
                break;
            case TYPE_DOUBLE:
                mulbyCPU_dbl((double*)arr1, x, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void divide_by(void *arr1, double x, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr1, len, x, type};
        
        LaunchGPU((void*)&args, 17);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                divbyCPU_int((int*)arr1, x, len);
                break;
            case TYPE_FLOAT:
                divbyCPU_flt((float*)arr1, x, len);
                break;
            case TYPE_DOUBLE:
                divbyCPU_dbl((double*)arr1, x, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

EXPORT void powerby(void *arr1, double x, int len, numberType type, bool useGPU) {
    if (useGPU) {
        type2Args args = {arr1, len, x, type};
        
        LaunchGPU((void*)&args, 18);
        return;
    }
    else {
        switch (type) {
            case TYPE_INT:
                powbyCPU_int((int*)arr1, x, len);
                break;
            case TYPE_FLOAT:
                powbyCPU_flt((float*)arr1, x, len);
                break;
            case TYPE_DOUBLE:
                powbyCPU_dbl((double*)arr1, x, len);
                break;
            default:
                //throw error
                break;
        }
        return;
    }
}

FILE *stream_fptr;
int file_len;
int file_index;

EXPORT void stream_file(char *path, char *dest, int size, char *delimiter, void *data, numberType type) {
    if (ends_with(path, ".txt")) {
        FILE *f;
        if (stream_fptr == NULL) f = fopen(path, "r");
        else f = stream_fptr;

        char *buff = malloc(sizeof(char) * size);
        fread(buff, sizeof(char), size, f);

        int c = count(buff, delimiter);

        char **splits = malloc(c * sizeof(char*));

        split(buff, delimiter, splits);

        if (type == TYPE_FLOAT) {
            float *x = (float*)data;
            for (int i = 0; i < c; i++) {
                x[i] = (float)atof(splits[i]);
            }
        }
        if (type == TYPE_INT) {
            int *x = (int*)data;
            for (int i = 0; i < c; i++) {
                x[i] = (int)atoi(splits[i]);
            }
        }
        if (type == TYPE_DOUBLE) {
            double *x = (double*)data;
            for (int i = 0; i < c; i++) {
                x[i] = (double)atof(splits[i]);
            }
        }

        if (strlen(buff) < size) { //means file has reached end
            free(stream_fptr);   
        }
        else stream_fptr = f;
        free(f);
        return;
    }

    else if (ends_with(path, ".dat")) {
        int s;
        FILE *f;
        if (stream_fptr == NULL) f = fopen(path, "r");
        else f = stream_fptr;

        if (type == TYPE_DOUBLE) s = fread(data, 8, size / 8, f);
        else s = fread(data, 4, size / 4, f);

        if (s < size) { //means file has reached end
            free(stream_fptr);   
        }
        else stream_fptr = f;
        free(f);
        return;
    }
    else { //means format is not supported
        return; 
    }
}

EXPORT bool use_gpu(datatype type, int n) {
    if (type == DT_VECTOR) {
        if (n >= 4096) return true;
        else return false;
    }
    else if (type == DT_NUMERICAL) {
        if (n >= 8192) return true;
        else return false;
    }
    else return false;
}