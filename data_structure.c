#include <stdlib.h>
#include <string.h>
#include "libc_enhanced.h"

typedef struct {void *data;
                int len;
                int element_size;
                } list;

list ListCreate(int len, int element_size) {
    list l = (list){malloc(element_size * len), len, element_size};
    return l;
}


void ListAdd(list *l, void *element) {
    l->len++;
    l->data = realloc(l->data, l->element_size * l->len);
    int i = l->len-1;
    unsigned char *base = (char*)l->data;

    memcpy(base + i * l->element_size, element, l->element_size);
}

void ListRemove(list *l, int index) {

    unsigned char *base = (char*)l->data;

    unsigned char *addr = base + index * l->element_size; //set value at index t0 0x00 
    for (int i = 0; i < l->element_size; i++) {
        addr[i] = 0x00;
    }

    void *temp = malloc(l->element_size * (l->len - index));

    memcpy(temp, addr + l->element_size, l->element_size * (l->len - index)); //copy memory to the right of index

    l->len--;

    l->data = realloc(l->data, l->len); //reallocate buffer
    memcpy(addr, temp, l->element_size * (l->len - index)); //copy data from the right of index to the right of index - 1
    
    return;
}

