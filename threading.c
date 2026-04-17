#include "libc_enhanced.h"
#include <stdlib.h>

typedef struct {void *args; fptr fn;} thread_arg; 

#if defined(_WIN32) || defined( _WIN64)
#include <windows.h>

DWORD WINAPI thread_caller(LPVOID param) {
    thread_arg *args = (thread_arg *)param;
    args[0].fn(args[0].args);
    free(args);
    return 0;
}

void ThreadCreate(fptr fn, void *args, thread *t) {
    t[0].fn = fn; //create thread struct
    t[0].args = args;
    
    thread_arg *a = malloc(sizeof(thread_arg)); //build argument struct
    a[0].args = t[0].args;
    a[0].fn = t[0].fn;

    t[0].t = CreateThread(NULL, 0, thread_caller, (LPVOID)a, 0, NULL); //create thread
    return;
}

void ThreadJoin(thread t) {
    WaitForSingleObject((HANDLE)t.t, INFINITE);
}
void ThreadClose(thread t) {
    CloseHandle(t.t);
    return;
}
#else
#include <pthread.h>
void thread_caller(void *param) {
    thread_arg *args = (thread_arg *)param;
    args[0].fn(args[0].args);
    free(args);
    return 0;
}
void ThreadCreate(fptr fn, void *args, thread *t) {
    thread_arg *a = malloc(sizeof(thread_arg)); //build argument struct
    a[0].args = t[0].args;
    a[0].fn = t[0].fn;

    t[0].fn = fn; //create thread struct
    t[0].args = args;
    pthread_create(&t[0].t, NULL, thread_caller, a); //create thread
    return;
}

void ThreadJoin(thread t) {
    pthread_join(t.t, NULL);
}
void ThreadClose() {
    return;
}
#endif
