#include <time.h>
#include <stdlib.h>
#include <string.h>
#include "include/libc_enhanced.h"
#include "include/time_lib.h"

char week_day[7][9] = {"sunday", "monday", "tuesday", "wednesday", "thursday", "friday", "saturday"};

typedef struct tm format_time;
EXPORT void get_time(timestamp_t *t) {
    time_t now = time(NULL);

    format_time *time = gmtime(&now);

    t->year = time->tm_year + 1900; //tm_year means years since 1900, so add 1900 to get actual year
    t->month = time->tm_mon + 1; //correct it so that month starts counting at one instead of 0
    t->day = time->tm_mday;
    memcpy(t->weekDay, week_day[time->tm_wday], strlen(week_day[time->tm_wday]) * sizeof(char));
    t->hour = time->tm_hour;
    t->minute = time->tm_min;
    t->second = time->tm_sec;

    free(time);
    return;
}

EXPORT void add_time(timestamp_t *a, timestamp_t b) {
    a->year += b.year;
    a->month += b.month;
    a->day += b.day;
    a->hour += b.hour;
    a->minute += b.minute;
    a->second += b.second;
    a->millisecond += b.millisecond;
    return;
}