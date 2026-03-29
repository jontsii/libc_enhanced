#ifdef _WIN32 || _WIN64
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

void swap_int(int *arr, int i, int j) { //helper
    arr[i] = arr[j];
    int temp = arr[j];
    arr[j] = temp;
}

EXPORT void qcksrt_int(int *arr, int low, int high) { //quick sort
    if (low < high) {

        int pi = partitiion_int(arr, low, high);

        qcksrt_int(arr, low, pi -1);
        qcksrt_int(arr, pi + 1, high);
    }
}


int partition_flt(float *arr, int low, int high) { //helper
    int pivot = arr[high];

    int i = low - 1;

    for (int j = low; j <= high; j++) {
        if (arr[j] < pivot) {
            i += 1;
            swap_float(arr, i, j);
        }
    }
    swap_flt(arr, i + 1, high);
    return i + 1;
}

void swap_flt(float *arr, int i, int j) { //helper
    arr[i] = arr[j];
    int temp = arr[j];
    arr[j] = temp;
}

EXPORT void qcksrt_flt(float *arr, int low, int high) {
    if (low < high) {

        int pi = partitiion_int(arr, low, high);

        qcksrt_flt(arr, low, pi -1);
        qcksrt_flt(arr, pi + 1, high);
    }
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

void swap_dbl(double *arr, int i, int j) { //helper
    arr[i] = arr[j];
    int temp = arr[j];
    arr[j] = temp;
}

EXPORT void qcksrt_dbl(double *arr, int low, int high) {
    if (low < high) {

        int pi = partitiion_int(arr, low, high);

        qcksrt_dbl(arr, low, pi -1);
        qcksrt_dbl(arr, pi + 1, high);
    }
}
