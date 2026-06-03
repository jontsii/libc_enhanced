#ifndef STRING_H
#define STRING_H
#include "libc_enhanced.h"

EXPORT int count(const char *str, const char *s);
EXPORT int string_search(const char *str, const char *s); //for strings
EXPORT void split(char *str, char *delimiter, char **dest);
EXPORT void lower_(char *str);
EXPORT void upper_(char *str);
EXPORT void replace(char *str, char *old, char *newStr);
EXPORT void get_substring(char *str, char *dest, int start, int end);
EXPORT void _remove(char *str, char *s);
EXPORT bool starts_with(const char *str, char *s);
EXPORT bool ends_with(const char *str, char *s);

extern int ascii_upper[26]; //ascii indexes
extern int ascii_lower[26]; //ascii indexes
extern char lower[26];
extern char upper[26];
extern char nums[10];
extern char ascii[100]; //letters, numbers, punctuation

#endif