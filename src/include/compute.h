#include "libc_enhanced.h"

EXPORT void add(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void sub(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void mul(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void div(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void pow(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void sqrt(void *arr, int len, numberType type, bool useGPU);

EXPORT void generate_random_array(void *arr, int len, int multiplier, numberType type, bool useGPU);
EXPORT void addby(void *arr1, double x, int len, numberType type, bool useGPU);
EXPORT void subby(void *arr1, double x, int len, numberType type, bool useGPU);
EXPORT void mulby(void *arr1, double x, int len, numberType type, bool useGPU);
EXPORT void divby(void *arr1, double x, int len, numberType type, bool useGPU);
EXPORT void powby(void *arr1, double x, int len, numberType type, bool useGPU);

EXPORT void exp(void *arr, int len, numberType type, bool useGPU);
EXPORT void log(void *arr, int len, numberType type, int base, bool useGPU);

EXPORT void sine(void *arr, int len, numberType type, bool useGPU);
EXPORT void cos(void *arr, int len, numberType type, bool useGPU);
EXPORT void tan(void *arr, int len, numberType type, bool useGPU);

EXPORT void floor(void *arr, int len, numberType type, bool useGPU);
EXPORT void ceil(void *arr, int len, numberType type, bool useGPU);
EXPORT void rnd(void *arr, int len, numberType type, bool useGPU);

EXPORT double mean(void *arr, int len, numberType type);
EXPORT double median(void *arr, int len, numberType type);
EXPORT double sum(void *arr, int len, numberType type);

EXPORT double min(void *arr, int len, numberType type);
EXPORT double max(void *arr, int len, numberType type);
EXPORT int search_min(void *arr, int len, numberType type);
EXPORT int search_max(void *arr, int len, numberType type);
EXPORT double standard_deviation(void *arr, int len, numberType type, bool useGPU);
EXPORT double percentile(void *arr, int percent, int len, numberType type);
EXPORT double product(void *arr, int len, numberType type);
EXPORT void sigmoid(void *arr, int len, numberType type);

EXPORT void stream_file(char *path, char *dest, char *fnName); 