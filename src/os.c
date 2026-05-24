#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#include <stdio.h>
#include "include/libc_enhanced.h"
#include "include/os_lib.h"
#include <string.h>

#pragma comment(lib, "dxgi.lib")

typedef LONG (WINAPI *RtlGetVersionPtr)(PRTL_OSVERSIONINFOW);

EXPORT machinespecs_t GetMachineInfo() {
    machinespecs_t specs;
    specs.osData.name = malloc(16 * sizeof(char*)); specs.osData.name = "windows";
    //               |
    //get OS version v

    HMODULE hMod = GetModuleHandleW(L"ntdll.dll");
    RtlGetVersionPtr rtl_get_version = (RtlGetVersionPtr)GetProcAddress(hMod, "RtlGetVersion");

    RTL_OSVERSIONINFOW rovi = {0};
    rovi.dwOSVersionInfoSize = sizeof(rovi);
    
    if (rtl_get_version && RtlGetVersion(&rovi) == 0) { 
        strcat((char*)rovi.dwMajorVersion, ".");
        strcat((char*)rovi.dwMajorVersion, (char*)rovi.dwMinorVersion);

        FreeLibrary(hMod);
        free(rtl_get_version);
        specs.osData.version = (char*)rovi.dwMajorVersion;
        
    }

    SYSTEM_INFO si;
    GetNativeSystemInfo(&si);

    //get CPU info
    
    if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_AMD64) specs.architecture = AMD_64;
    else if (si.wProcessorArchitecture == PROCESSOR_ARCHITECTURE_ARM64) specs.architecture = ARM_64;
    else specs.architecture = X86_64;

    specs.coreCount = si.dwNumberOfProcessors;

    //get RAM info
    specs.pageSize = si.dwPageSize;
    
    MEMORYSTATUSEX statex;
    statex.dwLength = sizeof(statex);

    specs.RAM = statex.ullTotalPhys;
    specs.freeRAM = statex.ullAvailPhys;

    return specs;
}

EXPORT void MakeDir(char *path) {
    LPCSTR name = path;

    CreateDirectory(name, NULL);
    return;
}

EXPORT void RemoveDir(char *path) {
    LPCSTR name = path;

    RemoveDirectory(name);
    return;
}

EXPORT void Delete(char *path) {
    LPCSTR name = path;

    DeleteFile(name);
    return;
}

EXPORT void MakeFile(char *path) {
    HANDLE hFile = CreateFile(path, GENERIC_WRITE, 0, NULL, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, NULL);
}

EXPORT void Write(char *path, char *text) {
    FILE *f = fopen(path, "w");
    fprintf(f, text);
}

EXPORT void Read(char *path, char *dest) {
    FILE *f = fopen(path, "r");
    
    fseek(f, 0, SEEK_END);

    long len = ftell(f);
    fseek(f, 0, SEEK_SET);

    char *data = malloc(len * sizeof(char));
    fread(data, sizeof(char), len, f);
    memcpy(dest, data, sizeof(char) * len);
    return;
}

EXPORT list ListDir(char *path) {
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

EXPORT bool Exists(char *path) {
    DWORD attr = GetFileAttributes(path);
    if (attr == INVALID_FILE_ATTRIBUTES) return false;
    else return true;
}

EXPORT char *GetCurrentWorkingDir(char *path) {
    char buffer[MAX_PATH];

    GetCurrentDirectory(MAX_PATH, buffer);

    return buffer;
}

EXPORT char *GetEnvironVariable(environvarkind_t kind) {
    char buffer[1024];
    switch (kind) {
        case PATH:
            GetEnvironmentVariable("PATH", buffer, sizeof(buffer));
            return buffer;
            break;
        case HOME:
            GetEnvironmentVariable("HOME", buffer, sizeof(buffer));
            return buffer;
            break;
        case DEBUG:
            GetEnvironmentVariable("DEBUG", buffer, sizeof(buffer));
            return buffer;
            break;
        default:
            return NULL;
            break;
    }
}

EXPORT void SetEnvironVariable(char *name, char *val) {
    SetEnvironmentVariable(name, val);
}

#elif defined(__linux__)
#include <sys/stat.h>
#include <string.h>
#include <stdlib.h>
#include <dirent.h>
#include <unistd.h>
#include <sys/sysinfo.h>
#include <limits.h>
#include <fcntl.h>
#include "libc_enhanced.h"

EXPORT void MakeDir(char *path) {
    mkdir(path, 0775);
    return;
}

EXPORT void RemoveDir(char *path) {
    rmdir(path);
    return;
}

EXPORT void Delete(char *path) {
    remove(path);
    return;
}

EXPORT list ListDir(char *path) {
    list files = list_create(64, sizeof(char));

    DIR *d = opendir(path);

    struct dirent *entry;
    while ((entry = readdir(d)) != NULL) {
        ListAdd(&files, &entry->d_name);
    }
    closedir(d);
}

EXPORT bool Exists() {
    if (access(path, F_OK) == 0) return true;
    else return false;
}

EXPORT char *GetCurrentWorkingDir() {
    char cwd[PATH_MAX];
    getcwd(cwd, sizeof(cwd));
    return cwd;
}

EXPORT machineSpecs GetMachineInfo() {
    machineSpecs specs;
    struct utsname buff;
    uname(&buff);

    specs.OSData.name = malloc(sizeof(char) * 16);
    specs.OSData.name = buff.sysname;
    specs.OSData.version = buff.version;

    struct sysinfo info;
    sysinfo(&info);
    specs.RAM = info.totalRAM * info.mem_unit;
    specs.freeRAM = info.freeram * info.mem_unit;
    if (strcmp(info.machine, "x86_64") == 0) specs.architecture = X86_64;
    else if (strcmp(info.machine, "aarch64") == 0) specs.architecture = ARM_64;
    else if (strcmp(info.machine, "riscv") == 0) specs.architecture = RISC_V;
    else if (strcmp(info.machine, "i386") == 0 || strcmp(info.machine, "i486") == 0 ||
             strcmp(info.machine, "i586") == 0 || strcmp(info.machine, "i686") == 0) specs.architecture = INTEL_86;

    return specs;
}

EXPORT void Write(char *path, char *text) {
    FILE *f = fopen(path, "w");
    fprintf(f, text);
}

EXPORT void Read(char *path, char *dest) {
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

#include <stdlib.h>

void RunShell(char *command) {
    system(command);
    return;
}

