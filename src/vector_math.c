#include "include/compute.h"
#include "include/libc_enhanced.h"
#include "include/array_lib.h"
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <stdio.h>
#include "include/error_lib.h"
#include <windows.h>

EXPORT void dot(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu) {
    void *copy = malloc(arr1[0].dimensions * sizes[arr1[0].type] * len);

    memcpy(copy, arr1[0].data, arr1[0].dimensions * sizes[arr1[0].type] * len);

    multiply(copy, arr2[0].data, len * arr1[0].dimensions, arr1[0].type, use_gpu);

    void *sub_arr;

    float *sum = malloc(sizeof(float) * len);
    
    for (int i = 0; i < len; i++) {
        sub_arr = get_sub_array(copy, sizes[arr1[0].type], i * arr1[0].dimensions, (i + 1) * arr1[0].dimensions);
        sum[i] = (float)summary(sub_arr, arr1[0].dimensions, arr1[0].type);
    }

    memcpy(dest, sum, sizes[arr1[0].type] * len);
    free(copy);
    return;
}

EXPORT ndvector_t sum_vectors(const ndvector_t *arr, int len) {
    ndvector_t v = create_vector(arr[0].dimensions, arr[0].type);

    int element_size = sizes[arr[0].type];

    if (arr[0].type == DT_INT) {
        int *v_data = v.data;
        int *data = (int*)arr[0].data; 
        for (int i = 0; i < len; i++) {
            for (int j = 0; j < arr[0].dimensions; j++) {
                v_data[i] += data[i*j];
            }
        }
    }

    else if (arr[0].type == DT_FLOAT) {
        float *v_data = v.data;
        float *data = (double*)arr[0].data; 
        for (int i = 0; i < len; i++) {
            for (int j = 0; j < arr[0].dimensions; j++) {
                v_data[i] += data[i*j];
            }
        }
    }

    else if (arr[0].type == DT_DOUBLE) {
        double *v_data = v.data;
        double *data = (double*)arr[0].data; 
        for (int i = 0; i < len; i++) {
            for (int j = 0; j < arr[0].dimensions; j++) {
                v_data[i] += data[i*j];
            }
        }
    }

    else {
        create_error(WRONG_DATATYPE, "in function sum_vectors, you used some other type than int, float or double", NULL);
        return;
    }
    return;
}

EXPORT void euclidean_distance(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu) {
    void *copy = malloc(arr1[0].dimensions * sizes[arr1[0].type] * len);
    memcpy(copy, arr1[0].data, arr1[0].dimensions * len * sizes[arr1[0].type]);

    subtract(copy, arr2[0].data, len, arr1[0].type, use_gpu);
    power_by(copy, 2, arr1[0].dimensions * len, arr1[0].type, use_gpu);

    void *sub_arr;

    for (int i = 0; i < len; i++) {
        sub_arr = get_sub_array(copy, sizes[arr1[0].type], i * arr1[0].dimensions, (i+1) * arr1[0].dimensions);
        dest[i] = (float)summary(copy, arr1[0].dimensions, arr1[0].type);
    }

    square_root(dest, len, DT_FLOAT, use_gpu);

    free(copy);
    return;
}

EXPORT void scale(ndvector_t *arr, int len, float scalar, bool use_gpu) {
    multiply_by(arr[0].data, (double)scalar, len * arr[0].dimensions, arr[0].type, use_gpu);
}

EXPORT void magnitude(const ndvector_t *arr1, int len, float *dest, bool use_gpu) {
    void *copy = malloc(arr1[0].dimensions * len * sizes[arr1[0].type]);
    memcpy(copy, arr1[0].data, arr1[0].dimensions * len * sizes[arr1[0].type]);

    power_by(copy, 2, len * arr1[0].dimensions, arr1[0].type, use_gpu);

    void *sub_arr;

    for (int i = 0; i < len; i++) {
        sub_arr = get_sub_array(copy, sizes[arr1[0].type], i * arr1[0].dimensions, (i+1) * arr1[0].dimensions);
        dest[i] = (float)summary(sub_arr, arr1[0].dimensions, arr1[0].type);
    }

    square_root(dest, len, DT_FLOAT, use_gpu);

    free(copy);
    return;
}

EXPORT void cosine_similarity(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu) {
    int dimensions = arr1[0].dimensions;

    int flat_arr_len = len * arr1[0].dimensions;
    float *dot_ = malloc(flat_arr_len * sizeof(float));
    float *mag1 = malloc(len * sizeof(float));
    float *mag2 = malloc(len * sizeof(float));

    dot(arr1, arr2, dot_, len * dimensions, use_gpu);
    magnitude(arr1, len * dimensions, mag1, use_gpu);
    magnitude(arr2, len * dimensions, mag2, use_gpu);
    square_root(mag1, len * dimensions, arr1[0].type, use_gpu);
    square_root(mag2, len * dimensions, arr1[0].type, use_gpu);
    multiply(mag1, mag2, len * dimensions, arr1[0].type, use_gpu);
    divide(dot_, mag1, len * dimensions, arr1[0].type, use_gpu);

    memcpy(dest, dot_, sizeof(float) * len);
    free(dot_);
    free(mag1);
    free(mag2);
    return;
}

EXPORT void manhattan_distance(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu) {
    void *copy = malloc(arr1[0].dimensions * len * sizes[arr1[0].type]);
    memcpy(copy, arr1[0].data, arr1[0].dimensions * len * sizes[arr1[0].type]);


    subtract(copy, arr2[0].data, len, arr1[0].type, use_gpu);
    absolute_val(copy, arr1[0].dimensions * len, arr1[0].type, use_gpu);

    void *sub_arr;

    for (int i = 0; i < len; i++) {
        sub_arr = get_sub_array(copy, sizes[arr1[0].type], i * arr1[0].dimensions, (i+1) * arr1[0].dimensions);
        dest[i] = (float)summary(sub_arr, arr1[0].dimensions, DT_FLOAT);
    }

    free(copy);
    return;
}

EXPORT void project(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    float *dots = malloc(sizeof(float) * len);
    float *mags = malloc(sizeof(float) * len);

    dot(arr1, arr2, dots, len, use_gpu);
    magnitude(arr2, len, mags, use_gpu);
    power_by(mags, 2, len, DT_FLOAT, use_gpu);

    void *sub_arr;
    for (int i = 0; i < len; i++) {
        sub_arr = get_sub_array(arr1[0].data, sizes[arr1[0].type], i * arr1[0].dimensions, (i+1) * arr1[0].dimensions);
        multiply_by(sub_arr, mags[i], arr1[0].dimensions, arr1[0].type, use_gpu);
    }

    free(dots);
    free(mags);
    return;
}

EXPORT void angle(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    float *dots = malloc(len * arr1[0].dimensions * sizeof(float));
    float *mags1 = malloc(len * arr1[0].dimensions * sizeof(float));
    //float *mags2 = malloc(len * arr1[0].dimensions * sizeof(float));

    dot(arr1, arr2, dots, len * arr1[0].dimensions, use_gpu);
    magnitude(arr1, len * arr1[0].dimensions, mags1, use_gpu);
    //magnitude(arr2, len * arr1[0].dimensions, mags1, use_gpu);

    square_root(mags1, len * arr1[0].dimensions, arr1[0].type, use_gpu);
    //square_root(mags2, len * arr1[0].dimensions, arr1[0].type, use_gpu);

    divide(dots, mags1, len, arr1[0].type, use_gpu);
    arccosine(dots, len, arr1[0].type, use_gpu);
    
    free(dots);
    free(mags1);
    return;
}

/*EXPORT void concat(const ndvector_t *arr1, const ndvector_t *arr2, ndvector_t *dest, int len) {
    char *base;
    for (int i = 0; i < len; i++) {
        dest[i].data = list_create(arr1[0].dimensions, arr1[0].type);
        dest[i].dimensions = arr1[0].dimensions;
        dest[i].type = arr1[0].type;
        base = dest[i].data.data;
        
        memcpy(base, arr1[i].data.data, sizes[arr1[0].type] * arr1[0].dimensions);
        base += arr1[0].type * arr1[0].dimensions;
        memcpy(base, arr2[i].data.data, sizes[arr2[0].type] * arr2[0].dimensions);
    }
    return;
}*/

EXPORT void gaussian_rbf(const ndvector_t *arr1, const ndvector_t center, float *dest, float sigma, int len, bool use_gpu) {
    float denom = pow(sigma, 2) * 2;

    ndvector_t *center_v = create_vector_array(len, arr1[0].dimensions, arr1[0].type);

    ndvector_t *copy = create_vector_array(len, arr1[0].dimensions, arr1[0].type);
    copy_vector_array(copy, arr1);
    

    SIMD_LOOP_32
    for (int i = 0; i < len; i++) {
        memcpy(center_v[i].data, center.data, sizes[arr1[0].type] * arr1[0].dimensions); //WHY ALWAYS THAT FRICKING MEMCPY
    }

    subtract(copy[0].data, center_v[0].data, len * arr1[0].dimensions, arr1[0].type, use_gpu);

    power_by(copy[0].data, 2, len * arr1[0].dimensions, arr1[0].type, use_gpu);

    float *sum = malloc(sizeof(float) * len);

    void *sub_arr;

    SIMD_LOOP_32
    for (int j = 0; j < len; j++) {
        sub_arr = get_sub_array(copy[0].data, sizes[arr1[0].type], j * arr1[0].dimensions, (j+1) * arr1[0].dimensions);
        sum[j] = (float)summary(sub_arr, arr1[0].dimensions, DT_FLOAT);
    }

    divide_by(sum, denom, len, DT_FLOAT, use_gpu);

    multiply_by(sum, -1, len, DT_FLOAT, use_gpu);

    exponential(sum, len, DT_FLOAT, use_gpu);

    memcpy(dest, sum, sizeof(float) * len);

    free(center_v[0].data);
    free(center_v);
    free(copy[0].data);
    free(copy);
    free(sum);
    return;
}

EXPORT void generate_random_vector(ndvector_t *arr, int dimensions, int len, bool use_gpu) {
    generate_random_array(arr[0].data, len, 123, arr[0].type, use_gpu);
}

/*EXPORT void vctr_relu(const ndvector_t *arr, bool *dest, int len) {
    relu(arr[0].data, len, dest, arr[0].type, use_gpu);
}*/

EXPORT void vctr_add(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    add(arr1[0].data, arr2[0].data, len, arr1[0].type, use_gpu);
}

EXPORT void vctr_subtract(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    subtract(arr1[0].data, arr2[0].data, len, arr1[0].type, use_gpu);
}

EXPORT void vctr_multiply(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    multiply(arr1[0].data, arr2[0].data, len, arr1[0].type, use_gpu);
}

EXPORT void vctr_divide(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu) {
    divide(arr1[0].data, arr2[0].data, len, arr1[0].type, use_gpu);
}