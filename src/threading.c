#include "include/libc_enhanced.h"
#include "include/threading_lib.h"
#include <stdatomic.h>

typedef struct {void *args; fptr fn;} thread_arg; 

#if defined(_WIN32) || defined( _WIN64)
#include <windows.h>
#include <synchapi.h>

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
#include <linux/futex.h>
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

void mutex_init(mutex_t *m) {
    m->unlocked = malloc(sizeof(int));
    *m->unlocked = 0;
}

void mutex_lock(mutex_t *m) {
    if (m->locked) {
        wait(m->unlocked, 1);
    }
    atomic_store(&m->locked, 1);
    return;
}

void mutex_unlock(mutex_t *m) {
    m->locked = false;
    #if defined(_WIN32) || defined(_WIN64)
    SetEvent(m->unlocked);
    #else
    atomic_store(&m->locked, 0);
    #endif
}

typedef struct {void *args; fptr function; threadpool_t *pool;} worker_args;

EXPORT void wait(int *ptr, int expected_val) {
    #if defined(_WIN32) || defined(_WIN64)
    WaitOnAddress(ptr, &expected_val, sizeof(int), INFINITE);
    #else
    futex(ptr, FUTEX_WAIT, expected_val);
    #endif
}

//TODO: make function that runs tasks on EACH THREAD and when it finishes, schedules itself a new task to execute
EXPORT void thread_executor(void *args) {
    worker_args *data = (worker_args*)args;
    fptr fn;
    while (data->pool->running) {
        wait(data->pool->tasks, 1);

        mutex_lock(&data->pool->task_mutex);

        data->pool->task_count--;
        data->function = data->pool->tasks[data->pool->task_count];
        data->args = data->pool->task_args[data->pool->task_count];

        if (data->pool->unfreed_task_data >= 8) {
            realloc(data->pool->tasks, sizeof(fptr) * data->pool->task_count);
            realloc(data->pool->task_args, sizeof(void*) * data->pool->task_count);
        }

        mutex_unlock(&data->pool->task_mutex);

        data->function(data->args);
    }
}

EXPORT threadpool_t threadpool_create(int threads) {
    threadpool_t pool;
    pool.threads = malloc(sizeof(thread) * threads);
    pool.thread_count = threads;
    pool.tasks = malloc(sizeof(fptr) * threads);
    pool.task_count = 0;
    pool.task_args = malloc(sizeof(void*) * threads);

    return pool;
}

EXPORT void add_task(threadpool_t *pool, fptr task, void *args) {
    if (pool->task_count > pool->threads) {
        pool->task_count++;
        realloc(pool->tasks, sizeof(fptr) * pool->task_count);
        realloc(pool->task_args, sizeof(void*) * pool->task_count);
        pool->tasks[pool->task_count] = task;
        pool->task_args[pool->task_count] = args;    
    }
    else {
        pool->task_count++;
        pool->tasks[pool->task_count] = task;
        pool->task_args[pool->task_count] = args;
    }
    pool->available_tasks = 1;
}