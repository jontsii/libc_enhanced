#include "libc_enhanced.h"

typedef struct {void *data;
                int len;
                int elementSize;
                } list;

typedef struct {list keys;
				list vals;
				} map; 
				
EXPORT list ListCreate(int len, int elementSize);
EXPORT void ListAdd(list *l, void *element);
EXPORT void ListRemove(list *l, int index);
EXPORT void ListAccess(list l, int index, void *var);
EXPORT map MapCreate(int keyElementSize, int valElementSize);
EXPORT void MapAdd(map *m, void *newKey, void *newVal);
EXPORT void MapRemove(map *m, void *kv);
EXPORT void MapAccess(map m, void *key, void *dest);