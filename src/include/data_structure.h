#include "libc_enhanced.h"

typedef struct {void *data;
                int len;
                int elementSize;
                } list;

typedef struct {list keys;
				list vals;
				} map; 
				
EXPORT list list_create(int len, int elementSize);
EXPORT void list_add(list *l, void *element);
EXPORT void list_remove(list *l, int index);
EXPORT void list_access(list *l, int index, void *var);
EXPORT void delete_list(list *l);
EXPORT void *list_get(list l, int index);

EXPORT map map_create(int keyElementSize, int valElementSize);
EXPORT void map_add(map *m, void *newKey, void *newVal);
EXPORT void map_remove(map *m, void *kv);
EXPORT void map_access(map m, void *key, void *dest);

typedef struct {list data;
                int dimensions;
                int len;
                datatype_t type;} ndvector_t; // n dimensional vector

EXPORT ndvector_t create_vector(int size, int dimensions, numberType type);