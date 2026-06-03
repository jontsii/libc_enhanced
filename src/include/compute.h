#ifndef COMPUTE_H
#define COMPUTE_H
#include "libc_enhanced.h"
#include "data_structure.h"

typedef void* gpuptr_t;
gpuptr_t upload(void *ptr, int size);
void download(gpuptr_t ptr, int size, void *dest);
void devfree(gpuptr_t ptr);

EXPORT void add(void *arr1, void *arr2, int len, datatype_t type, bool useGPU);
EXPORT void subtract(void *arr1, void *arr2, int len, datatype_t type, bool useGPU);
EXPORT void multiply(void *arr1, void *arr2, int len, datatype_t type, bool useGPU);
EXPORT void divide(void *arr1, void *arr2, int len, datatype_t type, bool useGPU);
EXPORT void power(void *arr1, void *arr2, int len, datatype_t type, bool useGPU);
EXPORT void square_root(void *arr, int len, datatype_t type, bool useGPU);

EXPORT void generate_random_array(void *arr, int len, int multiplier, datatype_t type, bool useGPU);
EXPORT void addby(void *arr1, double x, int len, datatype_t type, bool useGPU);
EXPORT void subtract_by(void *arr1, double x, int len, datatype_t type, bool useGPU);
EXPORT void multiply_by(void *arr1, double x, int len, datatype_t type, bool useGPU);
EXPORT void divide_by(void *arr1, double x, int len, datatype_t type, bool useGPU);
EXPORT void power_by(void *arr1, double x, int len, datatype_t type, bool use_gpu);

EXPORT void exponential(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void logarithmic(void *arr, int len, datatype_t type, int base, bool useGPU);

EXPORT void sine(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void cosine(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void tangent(void *arr, int len, datatype_t type, bool useGPU);

EXPORT void sineh(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void cosineh(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void tangenth(void *arr, int len, datatype_t type, bool useGPU);

EXPORT void arcsine(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void arccosine(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void arctangent(void *arr, int len, datatype_t type, bool useGPU);

EXPORT void cmpt_floor(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void ceiling(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void cmpt_round(void *arr, int len, datatype_t type, bool useGPU);
EXPORT void absolute_val(void *arr, int len, datatype_t type, bool use_gpu);

EXPORT double mean(const void *arr, int len, datatype_t type);
EXPORT double median(const void *arr, int len, datatype_t type);
EXPORT double summary(const void *arr, int len, datatype_t type);

EXPORT double cmpt_min(const void *arr, int len, datatype_t type);
EXPORT double cmpt_max(const void *arr, int len, datatype_t type);
EXPORT int search_min(const void *arr, int len, datatype_t type);
EXPORT int search_max(const void *arr, int len, datatype_t type);
EXPORT double standard_deviation(const void *arr, int len, datatype_t type, bool useGPU);
EXPORT double percentile(const void *arr, int percent, int len, datatype_t type);
EXPORT double product(const void *arr, int len, datatype_t type);
EXPORT void sig5moid(void *arr, int len, datatype_t type, bool use_gpu);
EXPORT void relu(void *arr, int len, bool *dest, datatype_t type, bool use_gpu);

EXPORT void stream_file(char *path, char *dest, char *fnName); 

EXPORT bool use_gpu(datatype_t type, int n);

//vector math

EXPORT void magnitude(const ndvector_t *arr1, int len, float *dest, bool use_gpu);
EXPORT void scale(const ndvector_t *arr, ndvector_t *dest, int len, float scalar, bool use_gpu);
EXPORT void normalize(ndvector_t *arr, int len);
EXPORT void dot(const ndvector_t* arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu);
EXPORT void cosine_similarity(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu);
EXPORT void euclidean_distance(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu);
EXPORT void manhattan_distance(const ndvector_t *arr1, const ndvector_t *arr2, float *dest, int len, bool use_gpu);

EXPORT void project(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu);
EXPORT void angle(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu);

EXPORT void concat(const ndvector_t *arr1, const ndvector_t *arr2, ndvector_t *dest, int len);

EXPORT void gaussian_rbf(const ndvector_t *arr1, const ndvector_t center, float *result, float sigma, int len, bool use_gpu);

EXPORT void generate_random_vector(ndvector_t *arr, int dimensions, int len, bool use_gpu);
//EXPORT void vctr_relu(const ndvector_t *arr, bool *dest, int len); missing implementation so I commented it so it compiles

EXPORT void vctr_add(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu);
EXPORT void vctr_subtract(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu);
EXPORT void vctr_multiply(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu);
EXPORT void vctr_divide(ndvector_t *arr1, const ndvector_t *arr2, int len, bool use_gpu);
#endif