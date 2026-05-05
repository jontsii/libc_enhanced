#ifndef LIBC_ENHANCED_H
#define LIBC_ENHANCED_H

#include <stdbool.h>

#if defined(_WIN32) || defined(_WIN64)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif //_WIN32 _WIN64
typedef enum {TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE} numberType;

//SEARCHING ALGORITHMS:
EXPORT int BinarySearch(void *arr, int len, void *target, numberType type); //for numbers
EXPORT int LinearSearch(void *arr, int len, void *target, numberType type); //for numbers

//SORTING ALGORITHMS:

EXPORT void QuickSort(void *arr, int len, numberType type);
EXPORT void ParallelSort(void *arr, int len, numberType type);
EXPORT void SelectionSort(void *arr, int len, numberType type);
EXPORT void InsertionSort(void *arr, int len, numberType type);
EXPORT void Sort(void *arr, int len, numberType type);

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


//STRING HANDLING
EXPORT int Count(const char *str, const char *s);
EXPORT int StringSearch(const char *str, const char *s); //for strings
EXPORT void Split(char *str, char *delimiter, char **dest);
EXPORT void Lower(char *str);
EXPORT void Upper(char *str);
EXPORT void Replace(char *str, char *old, char *new);
EXPORT void GetSubstring(char *str, char *dest, int start, int end);

extern int ascii_upper[26];
extern int ascii_lower[26];
extern char lower[26];
extern char upper[26];
extern char nums[10];
extern char ascii[100];


//array handling
EXPORT int ArraySearch(void *arr, void *target, int len, int elementSize); //for arrays of unknown type
EXPORT bool ArrayContains(void *arr, void *val, int len, int elementSize);
EXPORT void ArrayConversion(void *arr, void *newArr, numberType type, int len, int elementSize);

//time handling
typedef struct {int year, month, day, hour, 
				minute, second, millisecond;
				char weekDay[9];
			    } timeStamp;

EXPORT void getTime(timeStamp *t); //returns UTC time
EXPORT void addTime(timeStamp *a, timeStamp b); 

#endif //LIBC_ENHANCED
