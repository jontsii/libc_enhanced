#include "libc_enhanced.h"
#include "data_structure.h"

EXPORT void MakeDir(char *path);
EXPORT void RemoveDir(char *path);
EXPORT void Delete(char *path);
EXPORT void Write(char *path, char *data);
EXPORT void Read(char *path, char *dest);
EXPORT list ListDir(char *path);
EXPORT bool Exists(char *path);
EXPORT char *GetCurrentWorkingDir();

typedef enum {PATH, HOME, DEBUG} environvarkind_t;
typedef enum {AMD_64, ARM_64, INTEL_86, X86_64, RISC_V} cpuarch_t;

EXPORT void AddEnvironVariable(char *name, environvarkind_t kind);
EXPORT void GetEnvironVariables(environvarkind_t kind);

EXPORT void RunShellCommand(char *command);
EXPORT char *ReadShell();


typedef struct {char *version; char *name;} OSData;
typedef struct {int coreCount; int RAM; int freeRAM;
				cpuarch_t architecture; OSData osData; int pageSize;} machinespecs_t;

EXPORT OSData GetOSInfo();
EXPORT machinespecs_t GetMachineInfo();