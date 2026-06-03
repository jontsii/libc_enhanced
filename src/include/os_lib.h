#ifndef OS_H
#define OS_H
#include "libc_enhanced.h"
#include "data_structure.h"

EXPORT void make_dir(char *path);
EXPORT void remove_dir(char *path);
EXPORT void delete(char *path);
EXPORT void write(char *path, char *data);
EXPORT void read(char *path, char *dest);
EXPORT list list_dir(char *path);
EXPORT bool exists(char *path);
EXPORT char *get_current_working_dir();

typedef enum {PATH, HOME, DEBUG} environvarkind_t;
typedef enum {AMD_64, ARM_64, INTEL_86, X86_64, RISC_V} cpuarch_t;

EXPORT char *get_environ_variable(environvarkind_t kind);
EXPORT void set_environ_variable(char *name, char *val);

EXPORT void run_shell(char *command);


typedef struct {char *version; char *name;} osdata_t;
typedef struct {int core_count; int ram; int free_ram;
				cpuarch_t architecture; osdata_t os_data; int page_size;} machinespecs_t;

EXPORT machinespecs_t get_machine_info();
#endif