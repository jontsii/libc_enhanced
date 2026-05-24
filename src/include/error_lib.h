#include "libc_enhanced.h"

typedef enum {PATH_NONEXISTENT, BAD_INPUT, PROCESS_NONEXISTENT, SYSCALL_FAILURE,
              IO_FAILURE, DEVICE_NONEXISTENT, RAM_OVERFLOW, WRONG_FORMAT, WRONG_DATATYPE} errortype_t;

const char *error_type_strs[] = {"PATH_NONEXISTENT", "BAD_INPUT", "PROCESS_NONEXISTENT", 
                                 "SYSCALL_FAILURE", "IO_FAILURE", "DEVICE_NONEXISTENT", "RAM_OVERFLOW",
                                 "WRONG_FORMAT", "WRONG_DATATYPE"};

typedef struct {errortype_t code;
                const char *msg;
                const void *additional_info;
                } error_t;

void create_error(errortype_t code, char *msg, void *info);
EXPORT void exit_with_error(error_t e);
EXPORT error_t get_last_error();