#include "include/libc_enhanced.h"
#include "include/error_lib.h"
#include <stdio.h>
#include <stdlib.h>

error_t last_error;

error_t get_last_error() {
    return last_error;
}

void create_error(int code, char *msg, void *info) {
    last_error.code = code;
    last_error.msg = msg;
    last_error.additional_info = info;
}

void exit_with_error(error_t e) {
    printf("libc_enhanced error has been thrown\n");
    printf("code: %s\n", error_type_strs[e.code]);
    printf("error message: %s\n", e.msg);
    exit(1);
}