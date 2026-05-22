#include <stdlib.h>
#include <string.h>
#include "include/libc_enhanced.h"
#include "include/data_structure.h"

//LIST:
EXPORT list ListCreate(int len, int elementSize) {
    list l = (list){malloc(elementSize * len), len, elementSize};
    return l;
}

EXPORT void ListAdd(list *l, void *element) {
    l->len++;
    l->data = realloc(l->data, l->elementSize * l->len);
    int i = l->len-1;
    unsigned char *base = (char*)l->data;

    memcpy(base + i * l->elementSize, element, l->elementSize);
    return;
}

EXPORT void ListRemove(list *l, int index) {

    unsigned char *base = (char*)l->data;

    unsigned char *addr = base + index * l->elementSize; //set value at index to 0x00 
    for (int i = 0; i < l->elementSize; i++) {
        addr[i] = 0x00;
    }

    void *temp = malloc(l->elementSize * (l->len - index));

    memcpy(temp, addr + l->elementSize, l->elementSize * (l->len - index)); //copy memory to the right of index

    l->len--;

    l->data = realloc(l->data, l->len); //reallocate buffer
    memcpy(addr, temp, l->elementSize * (l->len - index)); //copy data from the right of index to the right of index - 1
    
    return;
}

EXPORT void ListAccess(list l, int index, void *var) {
    unsigned char *base = (char*)l.data;

    unsigned char *addr = base + index * l.elementSize;

    memcpy(var, addr, l.elementSize);
    return;
}

//MAP:

EXPORT map MapCreate(int keyElementSize, int valElementSize) {
    map m = (map){ListCreate(1, keyElementSize), ListCreate(1, valElementSize)};
    return m;
}

EXPORT void MapAdd(map *m, void *newKey, void *newVal) {
    ListAdd(&m->keys, newKey);
    ListAdd(&m->vals, newVal);
    return;
}

EXPORT void MapRemove(map *m, void *kv) {
    char *addr = m->keys.data;
    for (int i = 0; i < m->keys.len; i++) {
        if (i > 0) addr += m->keys.elementSize;
        if (memcmp(addr, kv, m->keys.elementSize) == 0) {
            ListRemove(&m->keys, i);
            ListRemove(&m->vals, i);
        }
    }
}

EXPORT void MapAccess(map m, void *key, void *dest) {
    char *addr = m.keys.data; //key
    for (int i = 0; i < m.keys.len; i++) {
        if(i > 0) addr += m.keys.elementSize;
        if (memcmp(addr, key, m.keys.elementSize) == 0) {
            ListAccess(m.vals, i, dest);
        }
    }
}

