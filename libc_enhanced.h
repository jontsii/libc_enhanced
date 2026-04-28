#ifndef LIBC_ENHANCED_H
#define LIBC_ENHANCED_H

#include <stdbool.h>

#if defined(_WIN32) || defined(_WIN64)
#define EXPORT __declspec(dllexport)
#else
#define EXPORT
#endif //_WIN32 _WIN64
typedef enum {TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE} numberType;
typedef enum {TYPE_INT, TYPE_FLOAT, TYPE_DOUBLE, TYPE_CHAR,
			  TYPE_INT_PTR, TYPE_FLOAT_PTR, TYPE_DOUBLE_PTR, TYPE_CHAR_PTR, TYPE_STRUCT} Type;

//SEARCHING ALGORITHMS:
EXPORT int BinarySearch(void *arr, int len, void *target, numberType type); //for numbers
EXPORT int LinearSearch(void *arr, int len, void *target, numberType type); //for numbers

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


//STRING HANDLING
EXPORT int Count(const char *str, const char *s);
EXPORT int StringSearch(const char *str, const char *s); //for strings
EXPORT void Split(char *str, char *delimiter, char **dest);
EXPORT void Lower(char *str);
EXPORT void Upper(char *str);
EXPORT void Replace(char *str, char *old, char *new);
EXPORT void GetSubstring(char *str, char *dest, int start, int end);

char ascii[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 
    'w', 'x', 'y', 'z', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', '!', '"', '#', '$', 
    '%', '&', '\'', '(', ')', '*', '+', ',', '-', '.', '/', ':', ';', '<', '=', '>', '?', '@', '[', '\\', ']', '^', '_', '`', '{', '|', '}', '~', ' '};

char lower[] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};
char upper[] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
char nums[] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

int ascii_lower[] = {97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122};
int ascii_upper[] = {65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90};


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
