#include <libloaderapi.h>
#include <windows.h>
#include <pathcch.h>
#include <psapi.h>
#include <wchar.h>


#ifndef DLL_NAME
    #define DLL_NAME L"rwthemehook.dll"
#endif

#define PROC_NAME "rwtheme_hookproc"

int wmain(int argc, WCHAR *argv[]){
    UNREFERENCED_PARAMETER(argc);
    UNREFERENCED_PARAMETER(argv);

    WCHAR dllname[MAX_PATH];
    GetModuleFileNameW(NULL, dllname, MAX_PATH);
    PathCchRemoveFileSpec(dllname, MAX_PATH);
    PathCchAppend(dllname, MAX_PATH, DLL_NAME);

    HMODULE dll = LoadLibraryW(dllname);

    if(dll == NULL){
        wprintf(L"Could not load library: %S (error code 0x%lx)", dllname, GetLastError());
        return 1;
    }

    HOOKPROC hookproc = GetProcAddress(dll, PROC_NAME);

    MINIMIZEDMETRICS mm = {0};
    mm.cbSize = sizeof(MINIMIZEDMETRICS);
    mm.iArrange = ARW_HIDE;
    SystemParametersInfoW(SPI_SETMINIMIZEDMETRICS, 0, (PVOID)&mm, SPIF_SENDCHANGE);

    SetWindowsHookExW(WH_SHELL, hookproc, dll, 0);

    Sleep(INFINITE);

    return 0;
}
