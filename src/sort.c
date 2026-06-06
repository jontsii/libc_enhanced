#include <stdlib.h>
#include "include/libc_enhanced.h"
#include "include/threading_lib.h"
#include "include/error_lib.h"
#include <string.h>
#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif

int sizes[] = {28, 4, 4, 8, 1, 2, 4, 1, 8, 8, 4};

//Selection sort:

EXPORT void slctnsrt_int(int *arr, int len) { //selection sort
    int min = arr[0];

    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) { //loop through upper end of array
            if (arr[j] < min) min = arr[j];
        }
        arr[i] = min;
    }
}

EXPORT void slctnsrt_flt(float *arr, int len) { //selection sort
    float min = arr[0];

    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) { //loop through upper end of array
            if (arr[j] < min) min = arr[j];
        }
        arr[i] = min;
    }
}

EXPORT void slctnsrt_dbl(double *arr, int len) { //selection sort
    double min = arr[0];

    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) { //loop through upper end of array
            if (arr[j] < min) min = arr[j];
        }
        arr[i] = min;
    }
}

//Insertion sort:

void insrtnsrt_int(int *arr, int len) { //insertion sort
    int k, j;

    for (int i = 1; i < len; i++) {
        k = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > k) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = k;
    }
}

void insrtnsrt_flt(float *arr, int len) {
    float k;
    int j;

    for (int i = 1; i < len; i++) {
        k = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > k) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = k;
    }
}

void insrtnsrt_dbl(double *arr, int len) {
    double k;
    int j;

    for (int i = 1; i < len; i++) {
        k = arr[i];
        j = i - 1;

        while (j >= 0 && arr[j] > k) {
            arr[j + 1] = arr[j];
            j -= 1;
        }
        arr[j + 1] = k;
    }
}

//Quick sort:

//int

void swap_int(int *arr, int i, int j) { //helper
    int temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

int partition_int(int *arr, int low, int high) { //helper
    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap_int(arr, i, j);
        }
    }
    swap_int(arr, i + 1, high);
    return i + 1;
}


void qcksrt_int(int *arr, int low, int high) { //quick sort
    if (low < high) {

        int pi = partition_int(arr, low, high);

        qcksrt_int(arr, low, pi -1);
        qcksrt_int(arr, pi + 1, high);
    }
}

//float


void swap_flt(float *arr, int i, int j) { //helper
    float temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

int partition_flt(float *arr, int low, int high) { //helper
    float pivot = arr[high];

    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap_flt(arr, i, j);
        }
    }
    swap_flt(arr, i + 1, high);
    return i + 1;
}


void qcksrt_flt(float *arr, int low, int high) { //quick sort
    if (low < high) {

        int pi = partition_flt(arr, low, high);

        qcksrt_flt(arr, low, pi -1);
        qcksrt_flt(arr, pi + 1, high);
    }
}

//double

void swap_dbl(double *arr, int i, int j) { //helper
    double temp = arr[i];
    arr[i] = arr[j];
    arr[j] = temp;
}

int partition_dbl(double *arr, int low, int high) { //helper
    double pivot = arr[high];

    int i = low - 1;

    for (int j = low; j <= high - 1; j++) {
        if (arr[j] < pivot) {
            i++;
            swap_dbl(arr, i, j);
        }
    }
    swap_dbl(arr, i + 1, high);
    return i + 1;
}


void qcksrt_dbl(double *arr, int low, int high) { //quick sort
    if (low < high) {

        int pi = partition_dbl(arr, low, high);

        qcksrt_dbl(arr, low, pi -1);
        qcksrt_dbl(arr, pi + 1, high);
    }
}

//ParallerSort:
//structs and wrappers:
typedef struct {int *arr; int low, high;} qcksrt_int_args;
typedef struct {float *arr; int low, high;} qcksrt_flt_args;
typedef struct {double *arr; int low, high;} qcksrt_dbl_args;

void qcksrt_int_wrapper(void *args) {
    qcksrt_int_args *arg = (qcksrt_int_args *)args;
    qcksrt_int(arg[0].arr, arg[0].low, arg[0].high);
}

void qcksrt_flt_wrapper(void *args) {
    qcksrt_flt_args *arg = (qcksrt_flt_args *)args;
    qcksrt_flt(arg[0].arr, arg[0].low, arg[0].high);
}

void qcksrt_dbl_wrapper(void *args) {
    qcksrt_dbl_args *arg = (qcksrt_dbl_args *)args;
    qcksrt_dbl(arg[0].arr, arg[0].low, arg[0].high);
}

//int:

void merge_int(int *arr, int left, int right) {
    int *new_arr = malloc(sizeof(int) * (right - left));
    if (new_arr == NULL) {create_error(SYSCALL_FAILURE, "allocation of new array failed", NULL); return;}
    int mid = (left + right) / 2;
    int i = left;
    int j = mid;
    int k = 0;

    SIMD_LOOP_32
    while (i < mid && j < right) {
        if (arr[i] <= arr[j]) {
            new_arr[k] = arr[i];
            i++;
        }
        else {
            new_arr[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i < mid) {
        new_arr[k++] = arr[i++];
    }
    
    while (j < right) {
        new_arr[k++] = arr[j++];
    }
    
    memcpy(arr + left, new_arr, sizeof(int) * (right - left));
    free(new_arr);
    return;
}

void parallel_sort_int(int *arr, int len) {
    thread t1, t2;
    qcksrt_int_args t1_arg = {arr, 0, (int)len / 2};
    qcksrt_int_args t2_arg = {arr, (int)len / 2, len - 1}; 

    thread_create(qcksrt_int_wrapper, &t1_arg, &t1);
    thread_create(qcksrt_int_wrapper, &t2_arg, &t2);

    thread_join(t1);
    thread_join(t2);

    merge_int(arr, 0, len);
    return;
}

//float:
void merge_flt(float *arr, int left, int right) {
    float *new_arr = malloc(sizeof(float) * (right - left));
    if (new_arr == NULL) {create_error(SYSCALL_FAILURE, "allocation of new array failed", NULL); return;}
    int mid = (left + right) / 2;
    int i = left;
    int j = mid;
    int k = 0;

    SIMD_LOOP_32
    while (i < mid && j < right) {
        if (arr[i] <= arr[j]) {
            new_arr[k] = arr[i];
            i++;
        }
        else {
            new_arr[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i < mid) {
        new_arr[k++] = arr[i++];
    }
    
    while (j < right) {
        new_arr[k++] = arr[j++];
    }
    
    memcpy(arr + left, new_arr, sizeof(float) * (right - left));
    free(new_arr);
    return;
}

void parallel_sort_flt(float *arr, int len) {
    thread t1, t2;
    qcksrt_flt_args t1_arg = {arr, 0, (int)len / 2};
    qcksrt_flt_args t2_arg = {arr, (int)len / 2, len - 1}; 

    thread_create(qcksrt_int_wrapper, &t1_arg, &t1);
    thread_create(qcksrt_int_wrapper, &t2_arg, &t2);

    thread_join(t1);
    thread_join(t2);

    merge_flt(arr, 0, len);
    return;
}

//double:

void merge_dbl(double *arr, int left, int right) {
    double *new_arr = malloc(sizeof(double) * (right - left));
    if (new_arr == NULL) {create_error(SYSCALL_FAILURE, "allocation of new array failed", NULL); return;}
    int mid = (left + right) / 2;
    int i = left;
    int j = mid;
    int k = 0;

    SIMD_LOOP_64
    while (i < mid && j < right) {
        if (arr[i] <= arr[j]) {
            new_arr[k] = arr[i];
            i++;
        }
        else {
            new_arr[k] = arr[j];
            j++;
        }
        k++;
    }

    while (i < mid) {
        new_arr[k++] = arr[i++];
    }
    
    while (j < right) {
        new_arr[k++] = arr[j++];
    }
    
    memcpy(arr + left, new_arr, sizeof(double) * (right - left));
    free(new_arr);
    return;
}

void parallel_sort_dbl(double *arr, int len) {
    thread t1, t2;
    qcksrt_dbl_args t1_arg = {arr, 0, (int)len / 2};
    qcksrt_dbl_args t2_arg = {arr, (int)len / 2, len - 1}; 

    thread_create(qcksrt_int_wrapper, &t1_arg, &t1);
    thread_create(qcksrt_int_wrapper, &t2_arg, &t2);

    
    thread_join(t1);
    thread_join(t2);

    merge_dbl(arr, 0, len);
    return;
}

//MERGESORT:

void merge_sort_int(int *arr1, int left, int right) {
    int mid;
    if (left < right) {
    mid = (left + right / 2);
    
    merge_sort_int(arr1, left, (left + right) / 2);
    merge_sort_int(arr1, right, (left + right) / 2);
    merge_int(arr1, left, right);
    }
    return;
}

void merge_sort_flt(float *arr1, int left, int right) {
    int mid;
    if (left < right) { 
        mid = (left + right / 2);
    
        merge_sort_flt(arr1, left, (left + right) / 2);
        merge_sort_flt(arr1, right, (left + right) / 2);
        merge_flt(arr1, left, right);
    }
    return;
}

void merge_sort_dbl(double *arr1, int left, int right) {
    int mid;
    if (left < right) {   
        mid = (left + right / 2);
    
        merge_sort_dbl(arr1, left, (left + right) / 2);
        merge_sort_dbl(arr1, right, (left + right) / 2);
        merge_dbl(arr1, left, right);
    }
    return;
}

//APIs

EXPORT void quick_sort(void *arr, int len, datatype_t type) { //assumes array is verified and not NULL
    switch (type) {
        case DT_INT:
            qcksrt_int((int*)arr, 0, len);
            break;
        case DT_FLOAT:
            qcksrt_flt((float*)arr, 0, len);
            break;
        case DT_DOUBLE:
            qcksrt_dbl((double*)arr, 0, len);
            break;
        default:
            //make error
            break;
    }
}

EXPORT void parallel_sort(void *arr, int len, datatype_t type) { //assumes array is verified and not NULL
    switch (type) {
        case DT_INT:
            parallel_sort_int((int*)arr, len);
            break;
        case DT_FLOAT:
            parallel_sort_flt((float*)arr, len);
            break;
        case DT_DOUBLE:
            parallel_sort_dbl((double*)arr, len);
            break;
        default:
            //make error
            break;
    }
}

EXPORT void selection_sort(void *arr, int len, datatype_t type) {
    switch (type) {
        case DT_INT:
            slctnsrt_int((int*)arr, len);
            break;
        case DT_FLOAT:
            slctnsrt_flt((float*)arr, len);
            break;
        case DT_DOUBLE:
            slctnsrt_dbl((double*)arr, len);
            break;
        default:
            //make error
            break;
    }
}

EXPORT void insertion_sort(void *arr, int len, datatype_t type) {
    switch (type) {
        case DT_INT:
            insrtnsrt_int((int*)arr, len);
            break;
        case DT_FLOAT:
            insrtnsrt_flt((float*)arr, len);
            break;
        case DT_DOUBLE:
            insrtnsrt_dbl((double*)arr, len);
            break;
        default:
            //make error
            break;
    }
}

EXPORT void merge_sort(void *arr, int len, datatype_t type) {
    switch (type) {
        case DT_INT:
            merge_sort_int((int*)arr, 0, len);
            break;
        case DT_FLOAT:
            merge_sort_flt((float*)arr, 0, len);
            break;
        case DT_DOUBLE:
            merge_sort_dbl((double*)arr, 0, len);
            break;
        default:
            //make error
            break;
    }
}


EXPORT void sort(void *arr, int len, datatype_t type) {
    if (len < 128) insertion_sort(arr, len, type);
    else if (len > 128 && len < 32768) quick_sort(arr, len, type);
    else parallel_sort(arr, len, type);
    return;
}

