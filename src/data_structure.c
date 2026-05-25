#include <stdlib.h>
#include <string.h>
#include "include/libc_enhanced.h"
#include "include/data_structure.h"

//LIST:
EXPORT list list_create(int len, int elementSize) {
    list l = (list){malloc(elementSize * len), len, elementSize};
    return l;
}

EXPORT void list_add(list *l, void *element) {
    l->len++;
    l->data = realloc(l->data, l->elementSize * l->len);
    int i = l->len-1;
    char *base = (char*)l->data;

    memcpy(base + i * l->elementSize, element, l->elementSize);
    return;
}

EXPORT void list_remove(list *l, int index) {

    char *base = (char*)l->data;

    char *addr = base + index * l->elementSize; //set value at index to 0x00 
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

EXPORT void list_access(list *l, int index, void *var) {
    char *base = (char*)l->data;

    char *addr = base + index * l->elementSize;

    memcpy(var, addr, l->elementSize);
    return;
}

EXPORT void *list_get(list l, int index) {
    char *base = l.data;
    void *d = malloc(l.elementSize);
    base += l.elementSize * index;
    memcpy(d, base, l.elementSize);
    return d;
}

EXPORT void delete_list(list *l) {
    free(l->data);
    return;
}

//MAP:

EXPORT map map_create(int keyElementSize, int valElementSize) {
    map m = (map){list_create(1, keyElementSize), list_create(1, valElementSize)};
    return m;
}

EXPORT void map_add(map *m, void *newKey, void *newVal) {
    list_add(&m->keys, newKey);
    list_add(&m->vals, newVal);
    return;
}

EXPORT void map_remove(map *m, void *kv) {
    char *addr = m->keys.data;
    for (int i = 0; i < m->keys.len; i++) {
        if (i > 0) addr += m->keys.elementSize;
        if (memcmp(addr, kv, m->keys.elementSize) == 0) {
            list_remove(&m->keys, i);
            list_remove(&m->vals, i);
        }
    }
}

EXPORT void map_access(map m, void *key, void *dest) {
    char *addr = m.keys.data; //key
    for (int i = 0; i < m.keys.len; i++) {
        if(i > 0) addr += m.keys.elementSize;
        if (memcmp(addr, key, m.keys.elementSize) == 0) {
            list_access(&m.vals, i, dest);
        }
    }
}

