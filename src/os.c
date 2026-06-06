#include <stdlib.h>
#include "include/error_lib.h"
#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#include <stdio.h>
#include "include/libc_enhanced.h"
#include "include/os_lib.h"
#include <string.h>

typedef LONG (WINAPI *RtlGetVersionPtr)(PRTL_OSVERSIONINFOW);

EXPORT machinespecs_t set_machine_info() {
    machinespecs_t specs;
    specs.os_data.name = malloc(16 * sizeof(char*));
    if (specs.os_data.name == NULL) create_error(SYSCALL_FAILURE, "In function get_machine_info, allocation failed", NULL);
    return;

    specs.os_data.name = "windows";
    //               |
    //get OS version v

    HMODULE hMod = GetModuleHandleW(L"ntdll.dll");
    RtlGetVersionPtr rtl_get_version = (RtlGetVersionPtr)GetProcAddress(hMod, "RtlGetVersion");

    RTL_OSVERSIONINFOW rovi = {0};
    rovi.dwOSVersionInfoSize = sizeof(rovi);
    
    if (rtl_get_version(&rovi) == 0) { 
        specs.os_data.version = malloc(sizeof(char) * 64);
        sprintf(specs.os_data.version, "%lu.%lu.%lu.", rovi.dwMajorVersion, rovi.dwMinorVersion, rovi.dwBuildNumber);

        free(rtl_get_version);
    }

    SYSTEM_INFO si;
    GetNativeSystemInfo(&si);

    //get CPU info
    
    if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64) specs.architecture = AMD_64;
    else if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64) specs.architecture = ARM_64;
    else specs.architecture = X86_64;

    specs.core_count = si.dwNumberOfProcessors;

    //get RAM info
    specs.page_size = si.dwPageSize;
    
    MEMORYSTATUSEX statex;
    statex.dwLength = sizeof(statex);

    specs.ram = statex.ullTotalPhys;
    specs.free_ram = statex.ullAvailPhys;

    return specs;
}

EXPORT void make_dir(char *path) {
    LPCSTR name = path;

    CreateDirectory(name, NULL);
    return;
}

EXPORT void remove_dir(char *path) {
    LPCSTR name = path;

    RemoveDirectory(name);
    return;
}

EXPORT void delete(char *path) {
    LPCSTR name = path;

    DeleteFile(name);
    return;
}

EXPORT void make_file(char *path) {
    CreateFile(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
}

EXPORT void write(char *path, char *text) {
    FILE *f = fopen(path, "w");
    fprintf(f, text);
}

EXPORT void read(char *path, char *dest) {
    FILE *f = fopen(path, "r");
    
    fseek(f, 0, SEEK_END);

    long len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *data = malloc(len * sizeof(char));
    fread(data, sizeof(char), len, f);
    memcpy(dest, data, sizeof(char) * len);
    return;
}

EXPORT list list_dir(char *path) {
    list files = list_create(64, sizeof(char*));

    WIN32_FIND_DATA findData;

    char *s = malloc(strlen(path) * sizeof(char));
    strcat(s, "/*");

    HANDLE hFind = FindFirstFile(s, &findData);

    do {
        list_add(&files, findData.cFileName);
    } while (FindNextFile(hFind, &findData));

    free(s);

    FindClose(hFind);

    return files;
}

EXPORT bool exists(char *path) {
    DWORD attr = GetFileAttributes(path);
    if (attr == INVALID_FILE_ATTRIBUTES) return false;
    else return true;
}

EXPORT char *get_current_working_dir(char *path) {
    char buffer[MAX_PATH];

    GetCurrentDirectory(MAX_PATH, buffer);

    return buffer;
}

EXPORT char *get_environ_variable(environvarkind_t kind) {
    char *buff = malloc(sizeof(char) * 1024);
    switch (kind) {
        case PATH:
            GetEnvironmentVariable("PATH", buff, 1024);
            return buff;
            break;
        case HOME:
            GetEnvironmentVariable("HOME", buff, 1024);
            return buff;
            break;
        case DEBUG:
            GetEnvironmentVariable("DEBUG", buff, 1024);
            return buff;
            break;
        default:
            return NULL;
            break;
    }
}

EXPORT void set_environ_variable(char *name, char *val) {
    SetEnvironmentVariable(name, val);
}

#elif defined(__linux__)
#include <sys/stat.h>
#include <string.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <limits.h>
#include <fcntl.h>
#include "include/libc_enhanced.h"

EXPORT void make_dir(char *path) {
    mkdir(path, 0775);
    return;
}

EXPORT void remove_dir(char *path) {
    rmdir(path);
    return;
}

EXPORT void delete(char *path) {
    remove(path);
    return;
}

EXPORT list list_dir(char *path) {
    list files = list_create(64, sizeof(char));

    DIR *d = opendir(path);

    struct dirent *entry;
    while ((entry = readdir(d)) != NULL) {
        ListAdd(&files, &entry->d_name);
    }
    closedir(d);
}

EXPORT bool exists() {
    if (access(path, F_OK) == 0) return true;
    else return false;
}

EXPORT char *get_current_working_dir() {
    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));
    return cwd;
}

EXPORT machineSpecs get_machine_info() {
    machineSpecs specs;
    struct utsname buff;
    uname(&buff);

    specs.os_data.name = malloc(sizeof(char) * 16);
    specs.os_data.name = buff.sysname;
    specs.os_data.version = buff.version;

    struct sysinfo info;
    sysinfo(&info);
    specs.ram = info.totalRAM * info.mem_unit;
    specs.free_ram = info.freeram * info.mem_unit;
    if (strcmp(info.machine, "x86_64") == 0) specs.architecture = X86_64;
    else if (strcmp(info.machine, "aarch64") == 0) specs.architecture = ARM_64;
    else if (strcmp(info.machine, "riscv") == 0) specs.architecture = RISC_V;
    else if (strcmp(info.machine, "i386") == 0 || strcmp(info.machine, "i486") == 0 ||
             strcmp(info.machine, "i586") == 0 || strcmp(info.machine, "i686") == 0) specs.architecture = INTEL_86;

    return specs;
}

EXPORT void write(char *path, char *text) {
    FILE *f = fopen(path, "w");
    fprintf(f, text);
}

EXPORT void read(char *path, char *dest) {
    FILE *f = fopen(path, "r");
    
    fseek(f, 0, SEEK_END);

    long len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *data = malloc(len * sizeof(char));
    fread(data, sizeof(char), len, f);
    memcpy(dest, data, sizeof(char) * len);
    return;
}

EXPORT void MakeFile(char *path) {
    open(path, O_CREAT, 0755);
}


#endif

void run_shell(char *command) {
    system(command);
    return;
}

