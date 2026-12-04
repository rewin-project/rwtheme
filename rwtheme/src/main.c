#include <windows.h>
#include <pathcch.h>
#include <psapi.h>
#include <wchar.h>

#include "rwtheme.h"

int wmain(int argc, WCHAR *argv[]){
    UNREFERENCED_PARAMETER(argc);
    UNREFERENCED_PARAMETER(argv);

    WCHAR dllname[MAX_PATH];
    WCHAR configname[MAX_PATH];
    GetModuleFileNameW(NULL, dllname, MAX_PATH);
    PathCchRemoveFileSpec(dllname, MAX_PATH);

    wcscpy(configname, dllname);
    PathCchAppend(dllname, MAX_PATH, DLL_NAME);
    PathCchAppend(configname, MAX_PATH, CONFIG_NAME);

    wprintf(L"loading config...\n");
    wchar_t *errmsg = load_config(configname);
    if(errmsg){
        wprintf(L"%S\n", errmsg);
        return 1;
    }
    wprintf(L"loaded config\n");

    wprintf(L"injecting dll\n");
    errmsg = inject_dll(dllname);
    if(errmsg){
        wprintf(L"%S\n", errmsg);
        return 1;
    }
    wprintf(L"injected dll\n");

    Sleep(INFINITE);

    return 0;
}
