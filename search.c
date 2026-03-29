//LINEAR SEARCHES
int lnrsrch_dbl(double *arr, double target, int len) { //linear search
    for (int i = 0; i < len; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    //target not found:
    return -1;
}

int lnrsrch_flt(float* arr, float target, int len) { //linear search
    for (int i = 0; i < len; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    //target not found:
    return -1;
}

int lnrsrch_int(int *arr, int target, int len) { //linear search
    for (int i = 0; i < len; i++) {
        if (arr[i] == target) {
            return i;
        }
    }
    //target not found:
    return -1;
}

//BINARY SEARCHES

int binsrch_int(int *arr, int target, int len) { //binary search
    int low = 0;
    int high = len - 1;
    int mid = 0;

    while (low <= high) {
        mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            low = mid + 1;
        }
        else if (arr[mid] > target) {
            high = mid -1;
        }
    }
    //target not found :
    return -1;
}

int binsrch_flt(float *arr, float target, int len) { //binary search
    int low = 0;
    int high = len - 1;
    int mid = 0;

    while (low <= high) {
        mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            low = mid + 1;
        }
        else if (arr[mid] > target) {
            high = mid -1;
        }
    }
    //target not found :
    return -1;
}

int binsrch_dbl(double *arr, double target, int len) { //binary search
    int low = 0;
    int high = len - 1;
    int mid = 0;

    while (low <= high) {
        mid = low + (high - low) / 2;

        if (arr[mid] == target) {
            return mid;
        }
        else if (arr[mid] < target) {
            low = mid + 1;
        }
        else if (arr[mid] > target) {
            high = mid -1;
        }
    }
    //target not found :
    return -1;
}
