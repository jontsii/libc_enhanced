#include "include/libc_enhanced.h"

//LINEAR SEARCHES
int lnrsrch_dbl(double *arr, double *target, int len) { //linear search
    #pragma omp simd simdlen(16) aligned(arr:64)
    for (int i = 0; i < len; i++) {
        if (arr[i] == *target) {
            return i;
        }
    }
    //target not found:
    return -1;
}

int lnrsrch_flt(float* arr, float *target, int len) { //linear search
    #pragma omp simd simdlen(16) aligned(arr1:32)
    for (int i = 0; i < len; i++) {
        if (arr[i] == *target) {
            return i;
        }
    }
    //target not found:
    return -1;
}

int lnrsrch_int(int *arr, int *target, int len) { //linear search
    #pragma omp simd simdlen(16) aligned(arr1:32)
    for (int i = 0; i < len; i++) {
        if (arr[i] == *target) {
            return i;
        }
    }
    //target not found:
    return -1;
}

//BINARY SEARCHES

int binsrch_int(int *arr, int *target, int len) { //binary search
    int low = 0;
    int high = len - 1;
    int mid = 0;

    while (low <= high) {
        mid = low + (high - low) / 2;

        if (arr[mid] == *target) {
            return mid;
        }
        else if (arr[mid] < *target) {
            low = mid + 1;
        }
        else if (arr[mid] > *target) {
            high = mid -1;
        }
    }
    //target not found :
    return -1;
}

int binsrch_flt(float *arr, float *target, int len) { //binary search
    int low = 0;
    int high = len - 1;
    int mid = 0;

    while (low <= high) {
        mid = low + (high - low) / 2;

        if (arr[mid] == *target) {
            return mid;
        }
        else if (arr[mid] < *target) {
            low = mid + 1;
        }
        else if (arr[mid] > *target) {
            high = mid -1;
        }
    }
    //target not found :
    return -1;
}

int binsrch_dbl(double *arr, double *target, int len) { //binary search
    int low = 0;
    int high = len - 1;
    int mid = 0;

    while (low <= high) {
        mid = low + (high - low) / 2;

        if (arr[mid] == *target) {
            return mid;
        }
        else if (arr[mid] < *target) {
            low = mid + 1;
        }
        else if (arr[mid] > *target) {
            high = mid -1;
        }
    }
    //target not found :
    return -1;
}

EXPORT int binary_search(void *arr, int len, void *target, numberType type) {
    switch (type) {
        case TYPE_INT:
            return binsrch_int((int*)arr, (int*)target, len);
            break;
        case TYPE_FLOAT:
            return binsrch_flt((float*)arr, (float*)target, len);
            break;
        case TYPE_DOUBLE:
            return binsrch_dbl((double*)arr, (double*)target, len);
            break;
        default:
            return -1;
            break; 
    }
}

EXPORT int linear_search(void *arr, int len, void *target, numberType type) {
    switch (type) {
        case TYPE_INT:
            return lnrsrch_int((int*)arr, target, len);
            break;
        case TYPE_FLOAT:
            return lnrsrch_flt((float*)arr, target, len);
            break;
        case TYPE_DOUBLE:
            return lnrsrch_dbl((double*)arr, target, len);
            break;
        default:
            return -1;
            break; 
    }
}