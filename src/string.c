#include "include/libc_enhanced.h"
#include <stdlib.h>
#include <string.h>

extern char ascii[100] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9', 'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 
    'w', 'x', 'y', 'z', 'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z', '!', '"', '#', '$', 
    '%', '&', '\'', '(', ')', '*', '+', ',', '-', '.', '/', ':', ';', '<', '=', '>', '?', '@', '[', '\\', ']', '^', '_', '`', '{', '|', '}', '~', ' '};

extern char lower[26] = {'a', 'b', 'c', 'd', 'e', 'f', 'g', 'h', 'i', 'j', 'k', 'l', 'm', 'n', 'o', 'p', 'q', 'r', 's', 't', 'u', 'v', 'w', 'x', 'y', 'z'};
extern char upper[26] = {'A', 'B', 'C', 'D', 'E', 'F', 'G', 'H', 'I', 'J', 'K', 'L', 'M', 'N', 'O', 'P', 'Q', 'R', 'S', 'T', 'U', 'V', 'W', 'X', 'Y', 'Z'};
extern char nums[10] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9'};

extern int ascii_lower[26] = {97, 98, 99, 100, 101, 102, 103, 104, 105, 106, 107, 108, 109, 110, 111, 112, 113, 114, 115, 116, 117, 118, 119, 120, 121, 122};
extern int ascii_upper[26] = {65, 66, 67, 68, 69, 70, 71, 72, 73, 74, 75, 76, 77, 78, 79, 80, 81, 82, 83, 84, 85, 86, 87, 88, 89, 90};

EXPORT int count(const char *str, const char *s) {
    int count;
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == s[0]) {
            
            unsigned char *base = str + i * sizeof(char); //for pointer arithmetic 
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

EXPORT int string_search(const char *str, const char *s) {
    for (int i = 0; i < strlen(str); i++) {
        if (str[i] == s[0]) {
            unsigned char *base = str + i * sizeof(char); //for pointer arithmetic 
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

EXPORT void split(char *str, char *delimiter, char **dest) {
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

EXPORT void _lower(char *str) {
    int temp;
    for (int i = 0; i < strlen(str); i++) {
        temp = BinarySearch(ascii_lower, 26, (int*)&str[i], TYPE_INT) - 97; //do binary search on number indexes
        if (temp >= 0) {
            str[i] = upper[temp];
        }
    }
    return;
}

EXPORT void _upper(char *str) {
    int temp;
    for (int i = 0; i < strlen(str); i++) {
        temp = BinarySearch(ascii_upper, 26, (int*)&str[i], TYPE_INT) - 65; //do binary search on number indexes
        if (temp >= 0) {
            str[i] = lower[temp];
        }
    }
    return;
}

EXPORT void replace(char *str, char *old, char *new_str) {
    int count = Count(str, old);
    int *indexes = malloc(count * sizeof(int));
    char *temp_str;

    int len = strlen(str);

    indexes[0] = StringSearch(str, old);

    for (int i = 1; i <= count; i++) { //get indexes for old substrings
        char *base = str + indexes[i-1] * sizeof(char);
        temp_str = malloc((len - indexes[i-1]) * sizeof(char));
        
        memcpy(temp_str, base, len - indexes[i-1]);
        indexes[i-1] = StringSearch(temp_str, old);
    }

    free(temp_str);

    for (int j = 0; j < count; j++) { //replace the old values
        char *elem = str + indexes[j] * sizeof(char);
        memcpy(elem, new_str, strlen(new_str) * sizeof(char));
    }
    return;
}

EXPORT void get_substring(char *str, char *dest, int start, int end) {
    char *base = str + start * sizeof(char);
    memcpy(dest, base, (end - start) * sizeof(char));
    return;
}

EXPORT void remove(char *str, char *s) {
    int count = Count(str, s);
    int *indexes = malloc(count * sizeof(int));
    char *buff = malloc(strlen(str) * sizeof(char));
    char *new_str = malloc(strlen(str) - (count * strlen(s)) * sizeof(char));

    char *elem;

    int len = strlen(str);

    indexes[0] = StringSearch(str, s);

    for (int i = 1; i <= count; i++) { //get indexes for old substrings
        char *base = str + indexes[i-1] * sizeof(char);
        indexes[i-1] = StringSearch(buff, s);
    }
    for (int j = 0; j < count; j++) { //remove s from the string
        elem = str + indexes[j] * sizeof(char);
        memcpy(buff, elem + strlen(s), strlen(s));
        memcpy(new_str, buff, (int)(elem + strlen(s)));
    }
    memcpy(new_str, str, (strlen(str) - count) * sizeof(char));
    return;
}

//add StringSort