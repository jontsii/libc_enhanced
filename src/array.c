#include "include/libc_enhanced.h"
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

EXPORT bool array_contains(void *arr, void *val, int len, int elementSize) {
    unsigned char *base = arr;
    void *elem = malloc(elementSize);
    for (int i = 0; i < len; i++) {
        base += i * elementSize;
        memcpy(elem, base, elementSize);
        if (memcmp(elem, val, elementSize) == 0) {
            return true;
        }
    }
    return false; //if code reaches here, val does not exist in arr
}

EXPORT int array_search(void *arr, void *target, int len, int elementSize) {
    unsigned char *base = arr;
    
    for (int i = 0; i < len; i++) {
        if (i > 0) base += elementSize;
        if(memcmp(base, target, elementSize) == 0) {
            return i;
        }
    }
    return -1; //if code reaches here, target does not exist in array
}

EXPORT void array_conversion(void *arr, void *dest, datatype_t type, int len, int elementSize) {
    unsigned char *dest_addr = dest;
    unsigned char *addr = arr;
    switch (type) {
        case TYPE_INT:
            for (int i = 0; i < len; i++) {
                addr += i * elementSize;
                dest_addr += i * elementSize;

                memcpy(dest_addr, addr, sizeof(int));
            }
            break;
        case TYPE_FLOAT:
            for (int i = 0; i < len; i++) {
                addr += i * elementSize;
                dest_addr += i * elementSize;

                memcpy(dest_addr, addr, sizeof(int));
            }
            break;
        case TYPE_DOUBLE:
            for (int i = 0; i < len; i++) {
                addr += i * elementSize;
                dest_addr += i * elementSize;

                memcpy(dest_addr, addr, sizeof(int));
            }
            break;
        default:
        //make error
        break;
    }
}

EXPORT void *get_sub_array(void *arr, int element_size, int start, int end) {
    char *base = arr;
    base += element_size * start;
    void *sub_arr = malloc((end - start) * element_size);
    memcpy(sub_arr, base, (end - start) * element_size);
    return sub_arr;
}