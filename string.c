#include "libc_enhanced.h"
#include <stdlib.h>
#include <string.h>

EXPORT int Count(const char *str, const char *s) {
    int count;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == s[0]) {
            
            unsigned char *base = i * sizeof(char); //for pointer arithmetic 
            char *sub_str;
            memcpy(sub_str, base, strlen(s) * sizeof(char));
            
            if (strcmp(sub_str, s) == 0) { //check if s and the substring are equal
                count++;
                i += strlen(s);
            }
            else continue;
        }
    }
    return count;
}

EXPORT int StringSearch(const char *str, const char *s) {
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == s[0]) {
            unsigned char *base = i * sizeof(char); //for pointer arithmetic 
            char *sub_str;
            memcpy(sub_str, base, strlen(s) * sizeof(char));
            
            if (strcmp(sub_str, s) == 0) { //check if s and the substring are equal
                return i;
            }
            else continue;
        }
    }

    return -1; //if code reaches here, s was not in str
}

EXPORT void Split(char *str, char *delimiter, char **dest) {
    char *str_copy = malloc(sizeof(char) * strlen(str));
    memcpy(str_copy, str, sizeof(char) * strlen(str));

    int delimiter_count = Count(str_copy, delimiter);
    char **sub_strs = malloc(sizeof(char*) * delimiter_count);

    for (int i = 0; i < delimiter_count; i++) {
        sub_strs[i] = strtok(str_copy, delimiter);
    }
    free(str_copy);
    memcpy(dest, sub_strs, sizeof(char*) * delimiter_count);
    return;
}

EXPORT void Lower(char *str) {
    int temp;
    for (int i = 0; i < strlen(str); i++) {
        temp = BinarySearch(ascii_lower, 26, (int*)&str[i], TYPE_INT) - 97; //do binary search on number indexes
        if (temp >= 0) {
            str[i] = upper[temp];
        }
    }
    return;
}

EXPORT void Upper(char *str) {
    int temp;
    for (int i = 0; i < strlen(str); i++) {
        temp = BinarySearch(ascii_upper, 26, (int*)&str[i], TYPE_INT) - 65; //do binary search on number indexes
        if (temp >= 0) {
            str[i] = lower[temp];
        }
    }
    return;
}

EXPORT void Replace(char *str, char *old, char *new) {
    int count = Count(str, old);
    int *indexes = malloc(count * sizeof(int));
    char *temp_str;

    int len = strlen(str);

    indexes[0] = StringSearch(str, old);

    for (int i = 1; i <= count; i++) { //get indexes for old substrings
        char *base = indexes[i-1] * sizeof(char);
        temp_str = malloc((len - indexes[i-1]) * sizeof(char));
        
        memcpy(temp_str, base, &str[indexes[i-1]]);
        indexes[i-1] = StringSearch(temp_str, old);
    }
    free(temp_str);

    for (int j = 0; j < count; j++) { //replace the old values
        char *elem = indexes[j] * sizeof(char);
        memcpy(elem, new, strlen(new) * sizeof(char));
    }
    return;
}

EXPORT void GetSubstring(char *str, char *dest, int start, int end) {
    char *base = start * sizeof(char);
    memcpy(dest, base, (end - start) * sizeof(char));
    return;
}

EXPORT void Remove(char *str, char *s) {
    int count = Count(str, s);
    int *indexes = malloc(count * sizeof(int));
    char *buff;
    char *new_str = malloc((strlen(str) - count) * sizeof(char));

    char *elem;

    int len = strlen(str);

    indexes[0] = StringSearch(str, s);

    for (int i = 1; i <= count; i++) { //get indexes for old substrings
        char *base = indexes[i-1] * sizeof(char);
        indexes[i-1] = StringSearch(buff, s);
    }

    for (int j = 0; j < count; j++) { //remove s from the string
        elem = indexes[j] * sizeof(char);
        memcpy(buff, elem + strlen(s), elem + strlen(s));
        memcpy(new_str, buff, elem + strlen(s));
    }
    memcpy(new_str, str, (strlen(str) - count) * sizeof(char));
    return;
}