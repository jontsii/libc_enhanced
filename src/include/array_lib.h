#include "libc_enhanced.h"

EXPORT int array_search(void *arr, void *target, int len, int element_Size); //for arrays of unknown type
EXPORT bool array_contains(void *arr, void *val, int len, int element_size);
EXPORT void array_conversion(void *arr, void *new_arr, numberType type, int len, int element_size);
EXPORT void *get_sub_array(void *arr, int element_size, int start, int end);