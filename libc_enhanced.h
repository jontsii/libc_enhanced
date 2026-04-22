#ifndef LIBC_ENHANCED_H
#define LIBC_ENHANCED_H

#if defined(_WIN32) || defined(_WIN64)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif //_WIN32 _WIN64
typedef enum {TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE} numberType;

//SEARCHING ALGORITHMS:
EXPORT int BinarySearch(void *arr, int len, void *target, numberType type);
EXPORT int LinearSearch(void *arr, int len, void *target, numberType type);

//SORTING ALGORITHMS:

EXPORT void QuickSort(void *arr, int len, numberType type);

EXPORT void ParallelSort(void *arr, int len, numberType type);

EXPORT void SelectionSort(void *arr, int len, numberType type);

EXPORT void InsertionSort(void *arr, int len, numberType type);

//THREADING:

#ifdef _WIN32
typedef void (*fptr)(void *);
typedef void * HANDLE;
#else
typedef void *(*fptr)(void *);
typedef void * pthread_t;
#endif //WIN32

typedef struct {fptr fn;
		        void *args;
#ifdef _WIN32
				HANDLE t;
#else	
				pthread_t t;
#endif //WIN32
       	       	} thread;


void ThreadCreate(fptr fn, void *args, thread *t);
void ThreadJoin(thread t);
void ThreadClose(thread t); //cleanup function for threading

//DATASTRUCTURES:

typedef struct {void *data;
                int len;
                int elementSize;
                } list;

typedef struct {list keys;
				list vals;
				} map; 

#endif //LIBC_ENHANCED