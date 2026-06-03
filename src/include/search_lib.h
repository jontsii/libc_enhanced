#ifndef SEARCH_H
#define SEARCH_H
#include "libc_enhanced.h"

EXPORT int binary_search(void *arr, int len, void *target, datatype_t type); //for numbers
EXPORT int linear_search(void *arr, int len, void *target, datatype_t type); //for numbers

#endif