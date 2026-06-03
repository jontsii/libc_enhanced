#ifndef GPU_H
#define GPU_H

typedef void *gpuptr_t;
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
gpuptr_t upload(void *ptr, int size);
void devfree(gpuptr_t ptr);
void download(gpuptr_t ptr, int size, void *dest);

#ifdef __cplusplus
}
#endif
#endif