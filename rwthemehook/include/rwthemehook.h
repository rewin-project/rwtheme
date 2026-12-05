#ifndef _RWTHEMEHOOK_H
#define _RWTHEMEHOOK_H

#include <windows.h>
#include <config.h>

#ifdef DLL
    #define RWAPI __declspec(dllexport)
#else
    #define RWAPI __declspec(dllimport)
#endif

#ifdef DEBUG
    #define DBGPRINT(...) rwtheme_dbgprint(__VA_ARGS__)
#else
    #define DBGPRINT(...)
#endif

extern theme_config *config;
extern theme_entry *borders_entry;
extern theme_entry *min_button_entry;
extern theme_entry *max_button_entry;
extern theme_entry *close_button_entry;

#define WNDPROC_PROPERTY_NAME L"rwtheme_wndproc"

LRESULT RWAPI CALLBACK rwtheme_hookproc(int nCode, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK rwtheme_wndproc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);
void rwtheme_process_config();
void rwtheme_dbgprint(wchar_t *fmt, ...);

#endif
