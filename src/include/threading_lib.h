#ifndef THREADING_H
#define THREADING_H
#include "libc_enhanced.h"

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

#include <stdatomic.h>
typedef struct {atomic_bool locked;
				int *unlocked;
				} mutex_t;

void mutex_init(mutex_t *m);
void mutex_lock(mutex_t *m);
void mutex_unlock(mutex_t *m);

typedef struct {thread *threads; int thread_count; fptr *tasks;
				int task_count; void **task_args; mutex_t task_mutex;
				bool running; int available_tasks; int unfreed_task_data;
				} threadpool_t;

EXPORT void wait(int *ptr, int expected_val);

EXPORT threadpool_t threadpool_create(int threads);
EXPORT void add_task(threadpool_t *pool);

EXPORT void thread_create(fptr fn, void *args, thread *t);
EXPORT void thread_join(thread t);
EXPORT void thread_close(thread t); //cleanup function for threading
#endif