#include <windows.h>
#include <stdlib.h>
#include <wchar.h>

#include "rwtheme.h"

wchar_t *inject_dll(wchar_t *dllname){
    HMODULE dll = LoadLibraryW(dllname);

    if(dll == NULL){
        wchar_t *errmsg = calloc(MAX_PATH * 2, sizeof(wchar_t));
        swprintf(errmsg, MAX_PATH * 2, L"Could not load library: %S (error code 0x%lx)", dllname, GetLastError());
        return errmsg;
    }

    HOOKPROC hookproc = GetProcAddress(dll, PROC_NAME);

    MINIMIZEDMETRICS mm = {0};
    mm.cbSize = sizeof(MINIMIZEDMETRICS);
    mm.iArrange = ARW_HIDE;
    SystemParametersInfoW(SPI_SETMINIMIZEDMETRICS, 0, (PVOID)&mm, SPIF_SENDCHANGE);

    SetWindowsHookExW(WH_SHELL, hookproc, dll, 0);

    return NULL;
}
