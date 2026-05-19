#include "libc_enhanced.h"

typedef struct {int year, month, day, hour, 
				minute, second, millisecond;
				char weekDay[9];
			    } timeStamp;

EXPORT void get_time(timeStamp *t); //returns UTC time
EXPORT void add_time(timeStamp *a, timeStamp b); 