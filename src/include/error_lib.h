#include "libc_enhanced.h"

typedef enum {PATH_NONEXISTENT, BAD_INPUT, PROCESS_NONEXISTENT, SYSCALL_FAILURE,
              IO_FAILURE, DEVICE_NONEXISTENT, RAM_OVERFLOW} error_type;

const char *error_type_strs[] = {"PATH_NONEXISTENT", "BAD_INPUT", "PROCESS_NONEXISTENT", 
                                 "SYSCALL_FAILURE", "IO_FAILURE", "DEVICE_NONEXISTENT", "RAM_OVERFLOW"};

typedef struct {error_type code;
                const char *msg;
                const void *additional_info;
                } error_t;

EXPORT void exit_with_error(error_t e);
EXPORT error_t get_last_error();