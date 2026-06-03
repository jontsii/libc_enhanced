#ifndef TIME_H
#define TIME_H
#include "libc_enhanced.h"

typedef struct {int year, month, day, hour, 
				minute, second, millisecond;
				char weekDay[9];
			    } timestamp_t;

EXPORT void get_time(timestamp_t *t); //returns UTC time
EXPORT void add_time(timestamp_t *a, timestamp_t b); 
#endif