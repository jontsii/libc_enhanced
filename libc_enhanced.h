//SEARCHING ALGORITHMS:
int lnrsrch_dbl(double *arr, double target, int len);
int lnrsrch_flt(float *arr, float target, int len);
int lnrsrch_int(int *arr, int target, int len);

//binary search
int binsrch_int(int *arr, int target, int len);
int binsrch_flt(float *arr, float target, int len);
int binsrch_sbl(double *arr, double target, int len);

//SORTING ALGORITHMS:

//combination sort 1:
/*combination sort 1 is a combination of sorting algorithms I invented.
  it works by dividing the array into 4 equal parts, then sorting those with quicksort, then merging them together, like merge sort does
  NOTE: this works best for large datasets
  */