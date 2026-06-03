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


void thread_create(fptr fn, void *args, thread *t);
void thread_join(thread t);
void thread_close(thread t); //cleanup function for threading
#endif