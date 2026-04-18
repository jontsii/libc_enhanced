#ifndef LIBC_ENHANCED_H
#define LIBC_ENHANCED_H

#if defined(_WIN32) || defined(_WIN64)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif //_WIN32 _WIN64

//SEARCHING ALGORITHMS:
EXPORT int BinarySearch(void *arr, int len, void *target, number_type type);
EXPORT int LinearSearch(void *arr, int len, void *target, number_type type);

//SORTING ALGORITHMS:

//combination sort 1:
/*combination sort 1 is a combination of sorting algorithms I invented.
  it works by dividing the array into 4 equal parts, then sorting those with quicksort, then merging them together, like merge sort does
  NOTE: this works best for large datasets
  */

  //quicksort:
typedef enum {TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE} number_type;
EXPORT void QuickSort(void *arr, int len, number_type type);

EXPORT void ParallelSort(void *arr, int len, number_type type);

EXPORT void SelectionSort(void *arr, int len, number_type type);

EXPORT void InsertionSort(void *arr, int len, number_type type);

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

#endif //LIBC_ENHANCED