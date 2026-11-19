#ifndef _RWTHEMEHOOK_H
#define _RWTHEMEHOOK_H

#include <windows.h>

#ifdef DLL
    #define RWAPI __declspec(dllexport)
#else
    #define RWAPI __declspec(dllimport)
#endif

#define WNDPROC_PROPERTY_NAME L"rwtheme_wndproc"

LRESULT RWAPI CALLBACK rwtheme_hookproc(int nCode, WPARAM wParam, LPARAM lParam);
LRESULT CALLBACK rwtheme_wndproc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

#endif
