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
				
EXPORT list ListCreate(int len, int elementSize);
EXPORT void ListAdd(list *l, void *element);
EXPORT void ListRemove(list *l, int index);
EXPORT void ListAccess(list l, int index, void *var);
EXPORT map MapCreate(int keyElementSize, int valElementSize);
EXPORT void MapAdd(map *m, void *newKey, void *newVal);
EXPORT void MapRemove(map *m, void *kv);
EXPORT void MapAccess(map m, void *key, void *dest);


//STRING HANDLING
EXPORT int Count(const char *str, const char *s);
EXPORT int StringSearch(const char *str, const char *s); //for strings
EXPORT void Split(char *str, char *delimiter, char **dest);
EXPORT void Lower(char *str);
EXPORT void Upper(char *str);
EXPORT void Replace(char *str, char *old, char *newStr);
EXPORT void GetSubstring(char *str, char *dest, int start, int end);

extern int ascii_upper[26]; //ascii indexes
extern int ascii_lower[26]; //ascii indexes
extern char lower[26];
extern char upper[26];
extern char nums[10];
extern char ascii[100]; //letters, numbers, punctuation


//array handling
EXPORT int ArraySearch(void *arr, void *target, int len, int elementSize); //for arrays of unknown type
EXPORT bool ArrayContains(void *arr, void *val, int len, int elementSize);
EXPORT void ArrayConversion(void *arr, void *newArr, numberType type, int len, int elementSize);

//time handling
typedef struct {int year, month, day, hour, 
				minute, second, millisecond;
				char weekDay[9];
			    } timeStamp;

EXPORT void GetTime(timeStamp *t); //returns UTC time
EXPORT void AddTime(timeStamp *a, timeStamp b); 

//numerical computing:
EXPORT void Add(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void Subtract(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void Multiply(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void Divide(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void Power(void *arr1, void *arr2, int len, numberType type, bool useGPU);
EXPORT void SquareRoot(void *arr, int len, numberType type, bool useGPU);

EXPORT void GenerateRandomArray(void *arr, int len, int multiplier, numberType type, bool useGPU);
EXPORT void AddBy(void *arr1, double x, int len, numberType type, bool useGPU);
EXPORT void SubtractBy(void *arr1, double x, int len, numberType type, bool useGPU);
EXPORT void MultiplyBy(void *arr1, double x, int len, numberType type, bool useGPU);
EXPORT void DivideBy(void *arr1, double x, int len, numberType type, bool useGPU);
EXPORT void PowerBy(void *arr1, double x, int len, numberType type, bool useGPU);

EXPORT void Exponential(void *arr, int len, numberType type, bool useGPU);
EXPORT void Logarithmic(void *arr, int len, numberType type, int base, bool useGPU);

EXPORT void Sine(void *arr, int len, numberType type, bool useGPU);
EXPORT void Cosine(void *arr, int len, numberType type, bool useGPU);
EXPORT void Tangent(void *arr, int len, numberType type, bool useGPU);

EXPORT void Floor(void *arr, int len, numberType type, bool useGPU);
EXPORT void Ceiling(void *arr, int len, numberType type, bool useGPU);
EXPORT void Round(void *arr, int len, numberType type, bool useGPU);

EXPORT double Mean(void *arr, int len, numberType type);
EXPORT double Median(void *arr, int len, numberType type);
EXPORT double Summary(void *arr, int len, numberType type);

EXPORT double Min(void *arr, int len, numberType type);
EXPORT double Max(void *arr, int len, numberType type);
EXPORT int SearchMin(void *arr, int len, numberType type);
EXPORT int SearchMax(void *arr, int len, numberType type);
EXPORT double StandardDeviation(void *arr, int len, numberType type, bool useGPU); //add gpu functions!!!!!!!!
EXPORT double Percentile(void *arr, int percent, int len, numberType type);
EXPORT double Product(void *arr, int len, numberType type);

//OS interaction

//directory / file stuff
void MakeDir(char *path);
void RemoveDir(char *path);
void Delete(char *path);
void Write(char *path, char *data);
void Read(char *path, char *dest);
list ListDir(char *path);
bool Exists(char *path);
char *GetCurrentWorkingDir();

typedef enum {PATH, HOME, DEBUG} environmentVariableKind;
typedef enum {AMD_64, ARM_64, INTEL_86, X86_64, RISC_V} CPUArchitecture;

void AddEnvironVariable(char *name, environmentVariableKind kind);
void GetEnvironVariables(environmentVariableKind kind);

void RunShellCommand(char *command);
char *ReadShell();


typedef struct {char *version; char *name;} OSData;
typedef struct {int coreCount; int RAM; int freeRAM;
				CPUArchitecture architecture; OSData osData; int pageSize;} machineSpecs;

OSData GetOSInfo();
machineSpecs GetMachineInfo();

#endif //LIBC_ENHANCED
