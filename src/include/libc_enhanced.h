#ifndef LIBC_ENHANCED_H
#define LIBC_ENHANCED_H

#include <stdbool.h>

#if defined(_WIN32) || defined(_WIN64)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif //_WIN32 _WIN64
typedef enum {TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE } numberType;
typedef enum {DT_NDVECTOR, DT_INT, DT_FLOAT, DT_DOUBLE, DT_INT8, DT_INT16, DT_UINT, DT_CHAR, DT_STRING , DT_POINTER, DT_NUMERICAL} datatype_t;
int sizes[] = {28, 4, 4, 8, 1, 2, 4, 1, 8, 8, 4};

//THREADING:
void create_error(int code, char *msg, void *info);

#endif //LIBC_ENHANCED
