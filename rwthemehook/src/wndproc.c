#define DLL 1

#include <windows.h>
#include <windowsx.h>
#include <rwthemehook.h>

LRESULT CALLBACK rwtheme_wndproc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam){
    WNDPROC wndproc = (WNDPROC)GetPropW(hWnd, WNDPROC_PROPERTY_NAME);

    switch(msg){
        case WM_NCCALCSIZE: {

            if(wParam){
                LPNCCALCSIZE_PARAMS params = (LPNCCALCSIZE_PARAMS)lParam;
                params->rgrc[0].top += 30;
                /* params->rgrc[0].left = params->lppos->x; */
                /* params->rgrc[0].top = params->lppos->y + 30; */
                /* params->rgrc[0].right = params->lppos->x + params->lppos->cx; */
                /* params->rgrc[0].bottom = params->lppos->y + params->lppos->cy; */

            }else{
                PRECT rc = (PRECT)lParam;
                rc->top += 30;
            }

            return 0;
        }

        case WM_ACTIVATE:
        case WM_NCACTIVATE: {
            RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_UPDATENOW);
            return TRUE;
        }

        case WM_NCHITTEST: {
            RECT rcWindow;
            GetWindowRect(hWnd, &rcWindow);

            int x = GET_X_LPARAM(lParam);
            int y = GET_Y_LPARAM(lParam);

            if(x < rcWindow.left || y < rcWindow.top || x > rcWindow.right || y > rcWindow.bottom){
                return HTNOWHERE;
            }

            if(y > rcWindow.top + 30){
                return HTCLIENT;
            }

            return HTCAPTION;

/*             if(x < rcWindow.right){ */
/*                 return HTCAPTION; */
/*             } */

/*             if(x < rcWindow.right - 60){ */
/*                 return HTMINBUTTON; */
/*             } */

/*             if(x < rcWindow.right - 30){ */
/*                 return HTMAXBUTTON; */
/*             } */

/*             return HTCLOSE; */
        }

        case WM_NCLBUTTONDOWN: {
            POINT pt;
            GetCursorPos(&pt);

            RECT rcWindow;
            GetWindowRect(hWnd, &rcWindow);

            if(pt.x > rcWindow.right - 30){
                SendMessage(hWnd, WM_CLOSE, 0, 0);
                return 0;
            }

            if(pt.x > rcWindow.right - 60){
                if(IsZoomed(hWnd)){
                    ShowWindow(hWnd, SW_RESTORE);
                }else{
                    ShowWindow(hWnd, SW_MAXIMIZE);
                }

                return 0;
            }

            if(pt.x > rcWindow.right - 90){
                if(IsIconic(hWnd)){
                    ShowWindow(hWnd, SW_RESTORE);
                }else{
                    ShowWindow(hWnd, SW_MINIMIZE);
                }

                return 0;
            }
        
            break;             
        }

        case WM_NCPAINT: {
            HDC hdc;
            hdc = GetWindowDC(hWnd);
            /* hdc = GetDCEx(hWnd, (HRGN)wParam, DCX_WINDOW | DCX_INTERSECTRGN); */

            RECT rcWindow;
            GetWindowRect(hWnd, &rcWindow);

            int width = rcWindow.right - rcWindow.left;

            HBRUSH redBrush = CreateSolidBrush(RGB(255, 0, 0));
            HBRUSH greenBrush = CreateSolidBrush(RGB(0, 255, 0));
            HBRUSH blueBrush = CreateSolidBrush(RGB(0, 0, 255));
            HBRUSH yellowBrush = CreateSolidBrush(RGB(255, 255, 0));

            HGDIOBJ oldBrush = SelectObject(hdc, yellowBrush);
            Rectangle(hdc, 0, 0, width - 90, 30);

            SelectObject(hdc, greenBrush);
            Rectangle(hdc, width - 90, 0, width - 60, 30);

            SelectObject(hdc, blueBrush);
            Rectangle(hdc, width - 60, 0, width - 30, 30);

            SelectObject(hdc, redBrush);
            Rectangle(hdc, width - 30, 0, width, 30);

            SelectObject(hdc, oldBrush);
            DeleteObject(redBrush);
            DeleteObject(greenBrush);
            DeleteObject(blueBrush);
            DeleteObject(yellowBrush);
            ReleaseDC(hWnd, hdc);

            return 0;
        }
    }

    return CallWindowProcW(wndproc, hWnd, msg, wParam, lParam);
}
