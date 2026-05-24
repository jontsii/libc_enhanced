#include "include/libc_enhanced.h"

int index_;

//LINEAR SEARCHES
void lnrsrch_dbl(double *arr, double *target, int len) { //linear search
    #pragma omp simd simdlen(16) aligned(arr:64)
    for (int i = 0; i < len; i++) {
        if (arr[i] == *target) {
            index_ = i;
        }
    }
    //target not found:
    index_ = -1;
}

void lnrsrch_flt(float* arr, float *target, int len) { //linear search
    #pragma omp simd simdlen(16) aligned(arr:32)
    for (int i = 0; i < len; i++) {
        if (arr[i] == *target) {
            index_ = i;
        }
    }
    //target not found:
    index_ = -1;
}

void lnrsrch_int(int *arr, int *target, int len) { //linear search
    #pragma omp simd simdlen(16) aligned(arr:32)
    for (int i = 0; i < len; i++) {
        if (arr[i] == *target) {
            index_ = i;
        }
    }
    //target not found:
    index_ = -1;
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
            lnrsrch_int((int*)arr, target, len);
            return index_;
            break;
        case TYPE_FLOAT:
            lnrsrch_flt((float*)arr, target, len);
            return index_;
            break;
        case TYPE_DOUBLE:
            lnrsrch_dbl((double*)arr, target, len);
            return index_;
            break;
        default:
            return -1;
            break; 
    }
}