#ifndef GPU_H
#define GPU_H

typedef void (*launcher)(void*, int);
              
typedef struct {void *arr1;
                void *arr2;
                int len;
                datatype_t type;
            } type1Args;

typedef struct {void *arr;
                int len;
                double base;
                datatype_t type;
                } type2Args;

#ifdef __cplusplus
extern "C" {
#endif
void LaunchGPU(void *args, int id);

#ifdef __cplusplus
}
#endif
#endif