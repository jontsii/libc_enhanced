#ifndef ERROR_H
#define ERROR_H

#include "libc_enhanced.h" 

#ifdef __cplusplus
extern "C" {
#endif
typedef enum {PATH_NONEXISTENT, BAD_INPUT, PROCESS_NONEXISTENT, SYSCALL_FAILURE,
              IO_FAILURE, DEVICE_NONEXISTENT, RAM_OVERFLOW, WRONG_FORMAT, WRONG_DATATYPE} errortype_t;

extern const char *error_type_strs[];

typedef struct {errortype_t code;
                const char *msg;
                const void *additional_info;
                } error_t;

void create_error(errortype_t code, char *msg, void *info);
EXPORT void exit_with_error(error_t e);
EXPORT error_t get_last_error();

#ifdef __cplusplus
}
#endif
#endif