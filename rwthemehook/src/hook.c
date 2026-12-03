#define DLL 1

#include <dwmapi.h>
#include <windows.h>
#include <rwthemehook.h>

LRESULT CALLBACK rwtheme_hookproc(int nCode, WPARAM wParam, LPARAM lParam){
    if(nCode < 0){
        return CallNextHookEx(0, nCode, wParam, lParam);
    }

    if(nCode == HSHELL_WINDOWCREATED){
        HWND hWnd = (HWND)wParam;

        LONG_PTR style = GetWindowLongPtrW(hWnd, GWL_STYLE);

        if((style & WS_OVERLAPPED) != 0 && (style & WS_POPUP) != 0){
            return 0;
        }

        rwtheme_process_config();
        MessageBoxW(NULL, L"Hooked!", NULL, 0);

        LONG_PTR wndproc = GetWindowLongPtrW(hWnd, GWLP_WNDPROC);
        SetPropW(hWnd, WNDPROC_PROPERTY_NAME, (HANDLE)wndproc);

        SetWindowLongPtrW(hWnd, GWLP_WNDPROC, (LONG_PTR)rwtheme_wndproc);

        /* BOOL dwm; */
        /* DwmIsCompositionEnabled(&dwm); */

        /* if(dwm){ */
        /*     enum DWMNCRENDERINGPOLICY policy = DWMNCRP_DISABLED; */
        /*     DwmSetWindowAttribute(hWnd, DWMWA_NCRENDERING_POLICY, (LPVOID)&policy, sizeof(enum DWMNCRENDERINGPOLICY)); */

        /*     BOOL allow = TRUE; */
        /*     DwmSetWindowAttribute(hWnd, DWMWA_ALLOW_NCPAINT, (LPVOID)&allow, sizeof(BOOL)); */
        /* } */

        RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ALLCHILDREN | RDW_UPDATENOW);
    }

    return 0;
}
