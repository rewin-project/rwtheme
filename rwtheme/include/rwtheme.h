#ifndef _RWTHEME_H
#define _RWTHEME_H

#include <wchar.h>

wchar_t *load_config(wchar_t *configname);
wchar_t *inject_dll(wchar_t *dllname);

#ifndef DLL_NAME
    #define DLL_NAME L"rwthemehook.dll"
#endif

#ifndef CONFIG_NAME
    #define CONFIG_NAME L"resources\\theme.json"
#endif

#define PROC_NAME "rwtheme_hookproc"

#endif
