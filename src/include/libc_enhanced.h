#ifndef LIBC_ENHANCED_H
#define LIBC_ENHANCED_H

#include <stdbool.h>

#if defined(_WIN32) || defined(_WIN64)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif //_WIN32 _WIN64

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE } numberType;
typedef enum {DT_NDVECTOR, DT_INT, DT_FLOAT, DT_DOUBLE, DT_INT8, DT_INT16, DT_UINT, DT_CHAR, DT_STRING , DT_POINTER, DT_NUMERICAL} datatype_t;
extern int sizes[];

#ifdef __cplusplus
}
#endif

#if defined(_WIN32) || defined(_WIN64)
#define SIMD_LOOP_32 _Pragma("pragma omp simd")
#define SIMD_LOOP_64 _Pragma("pragma omp simd")

#elif defined(__linux__)
#define SIMD_LOOP_32 _Pragma("omp simd simdlen(16) aligned(arr1,arr2:32)")
#define SIMD_LOOP_64 _Pragma("omp simd simdlen(16) aligned(arr1,arr2:32)")
#endif


#endif //LIBC_ENHANCED
