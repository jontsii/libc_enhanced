#if defined(_WIN32) || defined(_WIN64)
#include <windows.h>
#include "libc_enhanced.h"
#include <string.h>
#include <dxgi.h>

#pragma comment(lib, "dxgi.lib")

typedef LONG (WINAPI *RtlGetVersionPtr)(PRTL_OSVERSIONINFOW);

machineSpecs GetMachineInfo() {
    machineSpecs specs;
    specs.osData.name = malloc(16 * sizeof(char*)); specs.osData.name = "windows";
    //               |
    //get OS version v

    HMODULE hMod = GetModuleHandleW(L"ntdll.dll");
    RtlGetVersionPtr rtl_get_version = (RtlGetVersionPtr)GetProcAddress(hMod, "RtlGetVersion");

    RTL_OSVERSIONINFOW rovi = {0};
    rovi.dwOSVersionInfoSize = sizeof(rovi);
    
    if (rtl_get_version && RtlGetVersion(&rovi) == 0) { 
        strcat(rovi.dwMajorVersion, ".");
        strcat(rovi.dwMajorVersion, rovi.dwMinorVersion);

        FreeLibrary(hMod);
        free(rtl_get_version);
        specs.osData.version = rovi.dwMajorVersion;
        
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



#elif defined(__linux__)

#endif