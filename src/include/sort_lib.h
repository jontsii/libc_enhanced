#ifndef SORT_H
#define SORT_H

#include "libc_enhanced.h"

EXPORT void quick_sort(void *arr, int len, datatype_t type);
EXPORT void parallel_sort(void *arr, int len, datatype_t type);
EXPORT void selection_sort(void *arr, int len, datatype_t type);
EXPORT void insertion_sort(void *arr, int len, datatype_t type);
EXPORT void merge_sort(void *arr, int len, datatype_t type);
EXPORT void sort(void *arr, int len, datatype_t type);

#endif