#ifndef DATA_STRUCTURE_H
#define DATA_STRUCTURE_H

#include "include/libc_enhanced.h"

#ifdef __cplusplus
extern "C" {
#endif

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

typedef struct {void *data;
                int dimensions;
                datatype_t type;} ndvector_t; // n dimensional vector

typedef struct {float x, y;} vector2_t;
typedef struct {float x, y, z;} vector3_t;

EXPORT ndvector_t create_vector(int dimensions, datatype_t type);
EXPORT ndvector_t *create_vector_array(int amount, int dimensions, datatype_t type);
EXPORT void copy_vector_array(ndvector_t *dest, const ndvector_t *src);

#ifdef __cplusplus
}
#endif
#endif //DATA_STRUCTURE_H