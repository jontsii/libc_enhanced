#include "include/libc_enhanced.h"
#include "include/threading_lib.h"

typedef struct {void *args; fptr fn;} thread_arg; 

#if defined(_WIN32) || defined( _WIN64)
#include <windows.h>

DWORD WINAPI thread_caller(LPVOID param) {
    thread_arg *args = (thread_arg *)param;
    args->fn(args->args);
    free(args);
    return 0;
}

void thread_create(fptr fn, void *args, thread *t) {
    t->fn = fn; //create thread struct
    t->args = args;
    
    thread_arg *a = malloc(sizeof(thread_arg)); //build argument struct
    a->args = t->args;
    a->fn = t->fn;

    t->t = CreateThread(NULL, 0, thread_caller, (LPVOID)a, 0, NULL); //create thread
    return;
}

void thread_join(thread t) {
    WaitForSingleObject((HANDLE)t.t, INFINITE);
}
void thread_close(thread t) {
    CloseHandle(t.t);
    return;
}
#else
#include <pthread.h>
void thread_caller(void *param) {
    thread_arg *args = (thread_arg *)param;
    args->fn(args->args);
    free(args);
    return 0;
}
void thread_create(fptr fn, void *args, thread *t) {
    thread_arg *a = malloc(sizeof(thread_arg)); //build argument struct
    a->args = t->args;
    a->fn = t->.fn;

    t->fn = fn; //create thread struct
    t->args = args;
    pthread_create(&t->t, NULL, thread_caller, a); //create thread
    return;
}

void thread_join(thread t) {
    pthread_join(t.t, NULL);
}
void thread_close() {
    return;
}
#endif

#if defined(_WIN32) || defined(_WIN64)
HANDLE mutex_unlocked;
#else
int *mutex_unlocked;
#endif

void mutex_init() {
    #if defined(_WIN32) || defined(_WIN64)
    mutex_unlocked = CreateEvent(NULL, FALSE, FALSE, NULL);
    #else
    int *mutex_unlocked = malloc(sizeof(int));
    *mutex_unlocked = 0;
    #endif
}

void mutex_lock(mutex_t *m) {
    if (m->locked) {
        #if defined(_WIN32) || defined(_WIN64)
        WaitForSingleObject(mutex_unlocked, INFINITE);
        #else
        #include <linux/futex.h>
        futex(mutex_unlocked, FUTEX_WAIT, 1);
        #endif
    }
    m->locked = true;
    return;
}

void mutex_unlock(mutex_t *m) {
    m->locked = false;
    #if defined(_WIN32) || defined(_WIN64)
    SetEvent(mutex_unlocked);
    #else
    *mutex_unlocked = 1;
    #endif
}

