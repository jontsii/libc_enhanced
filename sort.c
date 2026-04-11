#include <stdlib.h>
#include <string.h>
#ifdef _WIN32
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif
//Selection sort:

EXPORT void *slctnsrt_int(int *arr, int len) { //selection sort
    int min = arr[0];

    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) { //loop through upper end of array
            if (arr[j] < min) min = arr[j];
        }
        arr[i] = min;
    }
}

EXPORT void *slctnsrt_flt(float *arr, int len) { //selection sort
    float min = arr[0];

    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) { //loop through upper end of array
            if (arr[j] < min) min = arr[j];
        }
        arr[i] = min;
    }
}

EXPORT void *slctnsrt_dbl(double *arr, int len) { //selection sort
    double min = arr[0];

    for (int i = 0; i < len; i++) {
        for (int j = i; j < len; j++) { //loop through upper end of array
            if (arr[j] < min) min = arr[j];
        }
        arr[i] = min;
    }
}

//Quick sort:

void swap_int(int *arr, int i, int j) { //helper
    arr[i] = arr[j];
    int temp = arr[j];
    arr[j] = temp;
}

int partition_int(int *arr, int low, int high) { //helper
    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j <= high; j++) {
        if (arr[j] < pivot) {
            i += 1;
            swap_int(arr, i, j);
        }
    }
    swap_int(arr, i + 1, high);
    return i + 1;
}


EXPORT void qcksrt_int(int *arr, int low, int high) { //quick sort
    if (low < high) {

        int pi = partition_int(arr, low, high);

        qcksrt_int(arr, low, pi -1);
        qcksrt_int(arr, pi + 1, high);
    }
}

void swap_flt(float *arr, int i, int j) { //helper
    arr[i] = arr[j];
    int temp = arr[j];
    arr[j] = temp;
}

int partition_flt(float *arr, int low, int high) { //helper
    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j <= high; j++) {
        if (arr[j] < pivot) {
            i += 1;
            swap_flt(arr, i, j);
        }
    }
    swap_flt(arr, i + 1, high);
    return i + 1;
}


EXPORT void qcksrt_flt(float *arr, int low, int high) {
    if (low < high) {

        int pi = partition_flt(arr, low, high);

        qcksrt_flt(arr, low, pi -1);
        qcksrt_flt(arr, pi + 1, high);
    }
}

void swap_dbl(double *arr, int i, int j) { //helper
    arr[i] = arr[j];
    int temp = arr[j];
    arr[j] = temp;
}

int partition_dbl(double *arr, int low, int high) { //helper
    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j <= high; j++) {
        if (arr[j] < pivot) {
            i += 1;
            swap_dbl(arr, i, j);
        }
    }
    swap_dbl(arr, i + 1, high);
    return i + 1;
}

EXPORT void qcksrt_dbl(double *arr, int low, int high) {
    if (low < high) {

        int pi = partition_dbl(arr, low, high);

        qcksrt_dbl(arr, low, pi -1);
        qcksrt_dbl(arr, pi + 1, high);
    }
    //if function reaches here, it means an error happened
}

//combination sort 1:

void cmbsrt1_merge_int(int *arr, int len) {
    int *temp = malloc(sizeof(int) * len);
    int *new_arr = malloc(sizeof(int) * len);
    int i, j, k, l, m, q, r;
    i = 0;
    j = (int)(len / 4);
    k = (int)(len / 4) + (int)(len / 4);
    l = (int)(len / 4) + ((int)(len / 4) * 2); 

    m = 0;
    q = 0;
    r = 0;
    
    for (int n = 0; n < (int)(len / 2); n++) { //merge arrays 1 and 2
        if (arr[i] < arr[j]) {
            temp[m] = arr[i];
            i++;
        }
        else {
            temp[m] = arr[j];
            j++;
        }
        m++;
    }

    for (int o = (int)(len / 2); o < len; o++) { //merge arrays 3 and 4
        if (arr[k] < arr[l]) {
            temp[m] = arr[k];
            k++;
        }
        else {
            temp[m] = arr[l];
            l++;
        }
        m++;
    } 

    for (int p = 0; p < len; p++) { //merge the merged sub-arrays
        if (arr[q] < arr[r]) {
            new_arr[p] = arr[q];
            q++;
        }
        else {
            new_arr[p] = arr[r];
            r++;
        }
    }

    free(temp);
    memcpy(new_arr, arr, sizeof(int));
    free(new_arr);
    return;
}

EXPORT void cmbsrt1_int(int *arr, int len) {
    //divide array to 4 parts
    
    int lows[4];
    int highs[4];

    lows[0] = 0;
    lows[1] = (int)(len / 4);
    lows[2] = (int)(len / 4) + (int)(len / 4); 
    lows[3] = (int)(len / 4) + ((int)(len / 4) * 2); 

    highs[0] = (int)(len / 4) -1;
    highs[1] = ((int)(len / 4) * 2) -1;
    highs[2] = ((int)(len / 4) * 3) -1;
    highs[3] = len - 1;

    qcksrt_int(arr, lows[0], highs[0]);
    qcksrt_int(arr, lows[1], highs[1]);
    qcksrt_int(arr, lows[2], highs[2]);
    qcksrt_int(arr, lows[3], highs[3]);
    
    cmbsrt1_merge_int(arr, len);
}