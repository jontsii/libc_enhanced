#include "include/compute.h"
#include "include/libc_enhanced.h"
#include "include/data_structure.h"
#include "include/array_lib.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdint.h>


int flatten_arr(const ndvector_t *arr, void *flat_arr, int len) {
    int dimensions = arr[0].dimensions;

    int element_size;

    if (arr[0].type == TYPE_DOUBLE) {
        flat_arr = malloc(sizeof(double) * dimensions * len);
        element_size = 8;
    }
    else {
        flat_arr = malloc(sizeof(int) * dimensions * len);
        element_size = 4;
    }

    //flatten data to 1 dimensional array
    char *base1 = flat_arr;

    if (arr[0].type == TYPE_DOUBLE) element_size = 8;
    else element_size = 4;

    for (int i = 0; i < len; i++) {
        memcpy(base1, arr[i].data.data, element_size * dimensions);

        base1 += element_size * dimensions;
    }
    return element_size;
}

void reconstruct_vector(ndvector_t *arr, const void *flat_arr, int dimensions, int element_size, int len) {
    char *base = flat_arr;
    for (int i = 0; i < len; i++) {
        memcpy(arr[i].data.data, base, element_size * dimensions);
    }
    return;
} 

EXPORT void dot(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu) {
    void *flat_arr1, *flat_arr2;
    int dimensions = arr1[0].dimensions;

    int element_size = flatten_arr(arr1, flat_arr1, len);
    flatten_arr(arr2, flat_arr2, len);


    if (use_gpu) multiply(flat_arr1, flat_arr2, dimensions * len, arr1[0].type, true);
    else multiply(flat_arr1, flat_arr2, dimensions * len, arr1[0].type, false);

    char *base1 = flat_arr1;

    for (int j = 0; j < len; j++) {
        memcpy(dest, base1, element_size * dimensions);

        base1 += element_size * dimensions;
    }

    free(flat_arr1);
    free(flat_arr2);
    return;
}

EXPORT ndvector_t sum_vectors(const ndvector_t *arr, int len) {
    ndvector_t res;
    ndvector_t arr_cpy = arr[0];
    res.dimensions = arr_cpy.dimensions;
    res.len = arr_cpy.len;
    res.type = arr_cpy.type;

    if (res.type == TYPE_DOUBLE) res.data = list_create(res.dimensions, sizeof(double));
    else res.data = list_create(res.dimensions, sizeof(int));

    if (res.type == TYPE_DOUBLE) {
        double *data2;
        double *data = (double*)res.data.data;
        for (int i = 0; i < res.dimensions; i++) { // i is for every dimension
            for (int j = 0; j < len; j++) { //j is for every array
                data2 = (double*)arr[j].data.data;
                data[i] += data2[i];
            }
        }
    }

    if (res.type == TYPE_FLOAT) {
        float *data2;
        float *data = (float*)res.data.data;
        for (int i = 0; i < res.dimensions; i++) { // i is for every dimension
            for (int j = 0; j < len; j++) { //j is for every array
                data2 = (float*)arr[j].data.data;
                data[i] += data2[i];
            }
        }
    }

    if (res.type == TYPE_INT) {
        int *data2;
        int *data = (int*)res.data.data;
        for (int i = 0; i < res.dimensions; i++) { // i is for every dimension
            for (int j = 0; j < len; j++) { //j is for every array
                data2 = (int*)arr[j].data.data;
                data[i] += data2[i];
            }
        }
    }

    return res;
}

EXPORT void euclidean_distance(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu) {
    numberType type = arr1[0].type;

    int flat_arr_len = len * arr1[0].dimensions;

    void *flat_arr1, *flat_arr2, *flat_arr3;
    
    int element_size = flatten_arr(arr1, flat_arr1, len);
    flatten_arr(arr2, flat_arr2, len);
    
    if (arr1[0].type == TYPE_DOUBLE) {
        flat_arr3 = malloc(flat_arr_len * sizeof(double));
        memcpy(flat_arr3, flat_arr1, flat_arr_len * sizeof(double));
    }
    
    else {
        flat_arr3 = malloc(flat_arr_len * sizeof(int));
        memcpy(flat_arr3, flat_arr1, flat_arr_len * sizeof(int));
    }

    subtract(flat_arr3, flat_arr2, flat_arr_len, type, use_gpu);
    power_by(flat_arr3, 2, flat_arr_len, type, use_gpu);

    double *sum = malloc(len * sizeof(double));

    void *sub_arr = malloc(element_size * arr1[0].dimensions);
    
    for (int i = 0; i < len; i++) {
        sub_arr = get_sub_array(flat_arr3, element_size, i * arr1[0].dimensions, i * arr1[0].dimensions + arr1[0].dimensions);
        sum[i] = summary(sub_arr, arr1[0].dimensions, type);
    }

    square_root(sum, len, type, use_gpu);
    array_conversion(sum, dest, TYPE_FLOAT, len, sizeof(double));
    free(flat_arr2);
    free(flat_arr3);
    return;
}

EXPORT void scale(const ndvector_t *arr, ndvector_t *dest, int len, float scalar, bool use_gpu) {
    void *flat_arr;
    flatten_arr(arr, flat_arr, len);

    multply_by(flat_arr, scalar, len * arr[0].dimensions, arr[0].type, use_gpu);
    
    memcpy(dest, arr, len * sizeof(ndvector_t));

    for (int i = 0; i < len; i++) {
        dest[i].data.data = malloc(arr[0].dimensions * arr[0].data.elementSize);
    }
    
    reconstruct_vector(dest, flat_arr, arr[0].dimensions, arr[0].data.elementSize, len);
    free(flat_arr);
    return;
}

EXPORT void magnitude(const ndvector_t *arr1, int len, float *dest, bool use_gpu) {
    void *flat_arr1;
    int element_size = flatten_arr(arr1, flat_arr1, len * arr1[0].dimensions);

    power_by(flat_arr1, 2, len * arr1[0].dimensions, arr1[0].type, use_gpu);

    double *sum = malloc(sizeof(double) * len);

    void *sub_arr = malloc(element_size * arr1[0].dimensions);
    
    for (int i = 0; i < len; i++) {
        sub_arr = get_sub_array(flat_arr1, element_size, i * arr1[0].dimensions, i * arr1[0].dimensions + arr1[0].dimensions);
        sum[i] = summary(sub_arr, arr1[0].dimensions, arr1[0].dimensions);
    }

    square_root(sum, len, arr1[0].type, use_gpu);
    array_conversion(sum, dest, arr1[0].type, len, sizeof(double));
    free(flat_arr1);
    return;
}

EXPORT void cosine_similarity(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu) {
    int flat_arr_len = len * arr1[0].dimensions;
    float *dot_ = malloc(flat_arr_len * sizeof(float));
    float *mag1 = malloc(len * sizeof(float));
    float *mag2 = malloc(len * sizeof(float));

    dot(arr1, arr2, dot_, len, use_gpu);
    magnitude(arr1, len, mag1, use_gpu);
    magnitude(arr2, len, mag2, use_gpu);
    square_root(mag1, len, arr1[0].type, use_gpu);//??
    square_root(mag2, len, arr1[0].type, use_gpu);//??
    multiply(mag1, mag2, len, arr1[0].type, use_gpu);
    divide(dot_, mag1, len, arr1[0].type, use_gpu);

    memcpy(dest, dot_, sizeof(float) * len);
    free(dot_);
    free(mag1);
    free(mag2);
    return;
}

EXPORT void manhattan_distance(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu) {
    void *flat_arr1, *flat_arr2;
    int element_size = flatten_arr(arr1, flat_arr1, len);
    flatten_arr(arr2, flat_arr2, len);

    subtract(flat_arr1, flat_arr2, len, arr1[0].type, use_gpu);
    absolute_val(flat_arr1, len, arr1[0].type, use_gpu);
    
    double *sum = malloc(len * sizeof(double));

    void *sub_arr = malloc(arr1[0].dimensions * element_size);

    for (int i = 0; i < len; i++) {
        sub_arr = get_sub_array(flat_arr1, element_size, i * arr1[0].dimensions, i * arr1[0].dimensions + arr1[0].dimensions);
        sum[i] = summary(sub_arr, arr1[0].dimensions, arr1[0].type);        
    }

    array_conversion(flat_arr1, dest, TYPE_FLOAT, len, element_size);
    free(flat_arr1);
    free(flat_arr2);
    return;
}

EXPORT void project(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    int flat_arr_len = arr1[0].dimensions * len;
    void *flat_arr;
    int element_size = flatten_arr(arr1, flat_arr, len);

    float *dot_ = malloc(len * sizeof(float));
    float *mags = malloc(len * sizeof(float));
    
    dot(arr1, arr2, dot_, len, use_gpu);
    magnitude(arr2, len, mags, use_gpu);
    power_by(mags, 2, len, TYPE_FLOAT, use_gpu);
    
    void *sub_arr = malloc(arr1[0].dimensions * element_size);

    if (use_gpu) {
        if (arr1[0].dimensions >= 2048) {
            char *base = flat_arr;
            for (int i = 0; i < len; i++) {
                sub_arr = get_sub_array(flat_arr, element_size, i * arr1[0].dimensions, i * arr1[0].dimensions + arr1[0].dimensions);
                multiply_by(sub_arr, mags[i], arr1[0].dimensions, arr1[0].type, true);
                memcpy(base, sub_arr, flat_arr_len);
                base += flat_arr_len;
            }
        }
        else {
            char *base = flat_arr;
            for (int i = 0; i < len; i++) {
                sub_arr = get_sub_array(flat_arr, element_size, i * arr1[0].dimensions, i * arr1[0].dimensions + arr1[0].dimensions);
                multiply_by(sub_arr, mags[i], arr1[0].dimensions, arr1[0].type, false);
                memcpy(base, sub_arr, flat_arr_len);
                base += flat_arr_len;
            }
        }
    }
    else {
        char *base = flat_arr;
        for (int i = 0; i < len; i++) {
            sub_arr = get_sub_array(flat_arr, element_size, i * arr1[0].dimensions, i * arr1[0].dimensions + arr1[0].dimensions);
            multiply_by(sub_arr, mags[i], arr1[0].dimensions, arr1[0].type, false);
            memcpy(base, sub_arr, flat_arr_len);
            base += flat_arr_len;
        }
    }
    reconstruct_vector(arr1, flat_arr, arr1[0].dimensions, element_size, len);
    free(flat_arr);
    free(dot_);
    free(mags);
    return;
}

EXPORT void angle(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    float *dot_ = malloc(len * sizeof(float));
    float *mags1 = malloc(len * sizeof(float));
    float *mags2 = malloc(len * sizeof(float));

    int element_size;

    if (arr1[0].type == TYPE_DOUBLE) element_size = 8;
    else element_size = 4;

    dot(arr1, arr2, dot_, len, use_gpu);
    magnitude(arr1, len, mags1, use_gpu);
    magnitude(arr2, len, mags2, use_gpu);

    square_root(mags1, len, arr1[0].type, use_gpu);//??
    square_root(mags2, len, arr1[0].type, use_gpu);//??

    multiply(mags1, mags2, len, arr1[0].type, use_gpu);

    divide(dot_, mags1, len, arr1[0].type, use_gpu);

    arccosine(dot_, len, arr1[0].type, use_gpu);
    reconstruct_vector(arr1, dot_, arr1[0].dimensions, element_size, len);

    free(dot_);
    free(mags1);
    free(mags2);
    return;
}

EXPORT void concat(const ndvector_t *arr1, const ndvector_t *arr2, ndvector_t *dest, int len) {
    char *base;
    for (int i = 0; i < len; i++) {
        dest[i].data = list_create(arr1[0].dimensions, arr1[0].type);
        dest[i].dimensions = arr1[0].dimensions;
        dest[i].type = arr1[0].type;
        base = dest[i].data.data;
        
        memcpy(base, arr1[i].data.data, arr1[0].type * arr1[0].dimensions);
        base += arr1[0].type * arr1[0].dimensions;
        memcpy(base, arr2[i].data.data, arr2[0].type * arr2[0].dimensions);
    }
    return;
}

EXPORT void gaussian_rbf(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, float sigma, int len, bool use_gpu) {
    float sig = pow(sigma, 2) * 2;
    void *flat_arr1, *flat_arr2;
    float *euclidean_dis = malloc(sizeof(float) * len);
    ndvector_t *copy = malloc(sizeof(ndvector_t) * len);
    memcpy(copy, arr1, sizeof(ndvector_t) * len);

    for (int i = 0; i < len; i++) {
        copy[i].data.data = malloc(arr1[0].data.elementSize * arr1[0].dimensions); //can be safely done because pointer can be freed by accessing arr1
    }

    int element_size = flatten_arr(arr1, flat_arr1, len);
    flatten_arr(arr2, flat_arr2, len);



    subtract(flat_arr1, flat_arr2, len, arr1[0].type, use_gpu);
    
    reconstruct_vector(copy, flat_arr1, arr1[0].dimensions, arr1[0].data.elementSize, len);
    
    euclidean_distance(copy, arr2, euclidean_dis, len, use_gpu);

    power_by(euclidean_dis, 2, len, arr1[0].type, use_gpu);
    
    divide_by(euclidean_dis, (double)sig, len, arr1[0].type, use_gpu);

    multiply_by(euclidean_dis, -1, len, arr1[0].type, use_gpu);

    exponential(euclidean_dis, len, arr1[0].type, use_gpu);

    memcpy(dest, euclidean_dis, sizeof(float) * len);
    
    free(flat_arr1);
    free(flat_arr2);
    free(euclidean_dis);

    for (int j = 0; j < len; j++) {
        delete_list(&copy[j].data);
    }
    free(copy);

    return;
}

EXPORT void generate_random_vector(ndvector_t *arr, int dimensions, int len, bool use_gpu) {
    void *flat_arr = malloc(dimensions * len * arr[0].data.elementSize);
    generate_random_array(flat_arr, dimensions * len, 777, arr[0].data.elementSize, use_gpu);
    reconstruct_vector(arr, flat_arr, dimensions, arr[0].data.elementSize, len);
    
    free(flat_arr);
    return;
}

EXPORT void relu(ndvector_t *arr, int8_t *dest, int len, bool use_gpu) {
    void *empty = calloc(arr[0].dimensions, arr[0].data.elementSize);
    void *flat_arr;
    flatten_arr(arr, flat_arr, len);

    for (int i = 0; i < len; i++) {
        if (memcmp(empty, arr[i].data.data, arr[0].dimensions * arr[0].data.elementSize)) {
            dest[i] = 0;
        }
        else {
            float *data;
            for (int j = 0; j < arr[0].dimensions; j++) {
                data = list_get(arr[i].data, j);
                int msb = (*(int*)data >> (arr[0].data.elementSize - 1));
                if (msb == 1) { 
                    dest[i] = 0; 
                    break;
                }   
                else dest[i] = 1;
            }
        }
    }
    return;
}

EXPORT void vctr_add(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    void *flat_arr1, *flat_arr2;
    flatten_arr(arr1, flat_arr1, len);
    flatten_arr(arr2, flat_arr2, len);

    add(flat_arr1, flat_arr2, len, arr1[0].type, use_gpu);

    reconstruct_vector(arr1, flat_arr1, arr1[0].dimensions, arr1[0].data.elementSize, len);
    free(flat_arr1);
    free(flat_arr2);
    return;
}

EXPORT void vctr_subtract(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    void *flat_arr1, *flat_arr2;
    flatten_arr(arr1, flat_arr1, len);
    flatten_arr(arr2, flat_arr2, len);

    subtract(flat_arr1, flat_arr2, len, arr1[0].type, use_gpu);

    reconstruct_vector(arr1, flat_arr1, arr1[0].dimensions, arr1[0].data.elementSize, len);
    free(flat_arr1);
    free(flat_arr2);
    return;
}

EXPORT void vctr_multiply(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    void *flat_arr1, *flat_arr2;
    flatten_arr(arr1, flat_arr1, len);
    flatten_arr(arr2, flat_arr2, len);

    multiply(flat_arr1, flat_arr2, len, arr1[0].type, use_gpu);

    reconstruct_vector(arr1, flat_arr1, arr1[0].dimensions, arr1[0].data.elementSize, len);
    free(flat_arr1);
    free(flat_arr2);
    return;
}

EXPORT void vctr_divide(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    void *flat_arr1, *flat_arr2;
    flatten_arr(arr1, flat_arr1, len);
    flatten_arr(arr2, flat_arr2, len);

    divide(flat_arr1, flat_arr2, len, arr1[0].type, use_gpu);

    reconstruct_vector(arr1, flat_arr1, arr1[0].dimensions, arr1[0].data.elementSize, len);
    free(flat_arr1);
    free(flat_arr2);
    return;
}