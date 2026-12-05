#include "config.h"
#include <stdlib.h>
/* #include <wingdi.h> */
#define DLL 1

#include <windows.h>
#include <windowsx.h>
#include <rwthemehook.h>

#define color(x) RGB(GetBValue((x)), GetGValue((x)), GetRValue((x)))

int config_processed = 0;

typedef enum _coord {
    COORD_LEFT,
    COORD_RIGHT,
    COORD_TOP,
    COORD_BOTTOM
} coord;

static int32_t WINAPI relative_coord(coord type, int32_t value, int32_t width, int32_t height){
    switch(type){
        case COORD_LEFT: return value >= 0 ? value : width + value;
        case COORD_RIGHT: return value > 0 ? value : width + value;
        case COORD_TOP: return value >= 0 ? value : height + value;
        case COORD_BOTTOM: return value > 0 ? value : height + value;
    }

    return value;
}

/* static int32_t WINAPI absolute_coord(coord type, int32_t value, RECT *rc){ */
/*     switch(type){ */
/*         case COORD_LEFT: return rc->left + value; */
/*         case COORD_RIGHT: return value > 0 ? rc->left + value : rc->right - value; */
/*         case COORD_TOP: return rc->top + value; */
/*         case COORD_BOTTOM: return value > 0 ? rc->top + value : rc->bottom - value; */
/*     } */

/*     return value; */
/* } */

LRESULT CALLBACK rwtheme_wndproc(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam){
    WNDPROC wndproc = (WNDPROC)GetPropW(hWnd, WNDPROC_PROPERTY_NAME);

    if(!config_processed){
        rwtheme_process_config();
        config_processed = 1;
    }

    switch(msg){
        case WM_NCCALCSIZE:
            {
                if(!borders_entry){
                    MessageBoxW(hWnd, L"No borders_entry", NULL, MB_ICONERROR);
                    return 0;
                }

                int32_t menuheight = 0;

                MENUBARINFO mbi = {0};
                mbi.cbSize = sizeof(MENUBARINFO);

                if(GetMenuBarInfo(hWnd, OBJID_MENU, 0, &mbi)){
                    menuheight = mbi.rcBar.bottom - mbi.rcBar.top;
                }

                if(wParam){
                    LPNCCALCSIZE_PARAMS params = (LPNCCALCSIZE_PARAMS)lParam;
                    params->rgrc[0].left += borders_entry->int_data[COORD_LEFT];
                    params->rgrc[0].right -= borders_entry->int_data[COORD_RIGHT];
                    params->rgrc[0].top += borders_entry->int_data[COORD_TOP] + menuheight;
                    params->rgrc[0].bottom -= borders_entry->int_data[COORD_BOTTOM];
                }else{
                    PRECT rc = (PRECT)lParam;
                    rc->left += borders_entry->int_data[COORD_LEFT];
                    rc->right -= borders_entry->int_data[COORD_RIGHT];
                    rc->top += borders_entry->int_data[COORD_TOP] + menuheight;
                    rc->bottom -= borders_entry->int_data[COORD_BOTTOM];
                }

                return 0;
            }

        /* case WM_WINDOWPOSCHANGING: */
        /* case WM_WINDOWPOSCHANGED: */
        case WM_SETTEXT:
        case WM_SETICON:
        case WM_ACTIVATE:
        case WM_NCACTIVATE:
        /* case WM_KEYDOWN: */
        /* case WM_KEYUP: */
        /* case WM_SYSKEYDOWN: */
        /* case WM_SYSKEYUP: */
        /* case WM_LBUTTONDOWN: */
        /* case WM_LBUTTONUP: */
        /* case WM_LBUTTONDBLCLK: */
        /* case WM_RBUTTONDOWN: */
        /* case WM_RBUTTONUP: */
        /* case WM_RBUTTONDBLCLK: */
        /* case WM_MBUTTONDOWN: */
        /* case WM_MBUTTONUP: */
        /* case WM_MBUTTONDBLCLK: */
            {
                LRESULT result = wndproc ? CallWindowProcW(wndproc, hWnd, msg, wParam, lParam) : 0;

                RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ERASENOW | RDW_UPDATENOW); 
                return result;
            }

        case WM_NCHITTEST:
            {
                if(!borders_entry){
                    MessageBoxW(hWnd, L"No borders_entry", NULL, MB_ICONERROR);
                    return 0;
                }

                RECT rcWindow;
                GetWindowRect(hWnd, &rcWindow);

                int x = GET_X_LPARAM(lParam);
                int y = GET_Y_LPARAM(lParam);

                if(x < rcWindow.left || y < rcWindow.top || x > rcWindow.right || y > rcWindow.bottom){
                    return HTNOWHERE;
                }

                if(
                    x > rcWindow.left + borders_entry->int_data[COORD_LEFT] &&
                    x < rcWindow.right - borders_entry->int_data[COORD_RIGHT] &&
                    y > rcWindow.top + borders_entry->int_data[COORD_TOP] &&
                    y < rcWindow.bottom - borders_entry->int_data[COORD_BOTTOM]
                ){
                    return HTCLIENT;
                }
                
                if(y <= rcWindow.top + 4){
                    if(x <= rcWindow.left + 4) return HTTOPLEFT;
                    if(x >= rcWindow.right - 4) return HTTOPRIGHT;
                    return HTTOP;
                }

                if(y >= rcWindow.bottom - 4){
                    if(x <= rcWindow.left + 4) return HTBOTTOMLEFT;
                    if(x >= rcWindow.right - 4) return HTBOTTOMRIGHT;
                    return HTBOTTOM;
                }


                if(x <= rcWindow.left + 4){
                    return HTLEFT;
                }

                if(x >= rcWindow.right - 4){
                    return HTRIGHT;
                }

                
                return HTCAPTION;
            }

        case WM_NCLBUTTONDOWN:
            {
                /* POINT pt; */
                /* GetCursorPos(&pt); */

                /* RECT rcWindow; */
                /* GetWindowRect(hWnd, &rcWindow); */

                /* if(pt.x > rcWindow.right - 30){ */
                /*     SendMessage(hWnd, WM_CLOSE, 0, 0); */
                /*     return 0; */
                /* } */

                /* if(pt.x > rcWindow.right - 60){ */
                /*     if(IsZoomed(hWnd)){ */
                /*         ShowWindow(hWnd, SW_RESTORE); */
                /*     }else{ */
                /*         ShowWindow(hWnd, SW_MAXIMIZE); */
                /*     } */

                /*     return 0; */
                /* } */

                /* if(pt.x > rcWindow.right - 90){ */
                /*     if(IsIconic(hWnd)){ */
                /*         ShowWindow(hWnd, SW_RESTORE); */
                /*     }else{ */
                /*         ShowWindow(hWnd, SW_MINIMIZE); */
                /*     } */

                /*     return 0; */
                /* } */
            
                break;
            }

        case WM_NCPAINT:
            {
                DefWindowProcW(hWnd, WM_NCPAINT, wParam, lParam);
                /* CallWindowProcW(wndproc, hWnd, msg, wParam, lParam); */

                HDC hdc;
                hdc = GetWindowDC(hWnd);
                /* hdc = GetDCEx(hWnd, (HRGN)wParam, DCX_WINDOW | DCX_INTERSECTRGN); */

                RECT rcWindow;
                GetWindowRect(hWnd, &rcWindow);

                int32_t width = rcWindow.right - rcWindow.left;
                int32_t height = rcWindow.bottom - rcWindow.top;

                if(!config){
                    MessageBoxW(hWnd, L"config is null", NULL, 0);
                    break;
                }

                for(uint32_t i = 0; i < config->entry_count; i++){
                    switch((int)config->entries[i].type){
                        case THEME_ENTRY_TYPE_COMPONENT_RECT:
                            {
                                HBRUSH brush = CreateSolidBrush(color(config->entries[i].int_data[4]));

                                RECT rc;
                                rc.left = relative_coord(COORD_LEFT, config->entries[i].int_data[COORD_LEFT], width, height);
                                rc.right = relative_coord(COORD_RIGHT, config->entries[i].int_data[COORD_RIGHT], width, height);
                                rc.top = relative_coord(COORD_TOP, config->entries[i].int_data[COORD_TOP], width, height);
                                rc.bottom = relative_coord(COORD_BOTTOM, config->entries[i].int_data[COORD_BOTTOM], width, height);
                                DBGPRINT(L"L: %d, R: %d, T: %d, B: %d", rc.left, rc.right, rc.top, rc.bottom);

                                FillRect(hdc, &rc, brush);

                                DeleteObject(brush);

                                break;
                            }

                        case THEME_ENTRY_TYPE_COMPONENT_IMAGE:
                            {
                                HBITMAP hbitmap = (HBITMAP)config->entries[i].entry_data[0]->handle_data;
                                BITMAP bitmap;
                                if(!GetObjectW(hbitmap, sizeof(BITMAP), &bitmap)){
                                    MessageBoxW(NULL, L"GetObjectW for bitmap failed", NULL, 0);
                                    return 1;
                                }

                                HDC hdcmem = CreateCompatibleDC(hdc);
                                SelectObject(hdcmem, hbitmap);

                                int32_t mx = relative_coord(COORD_LEFT, config->entries[i].int_data[COORD_LEFT], width, height);
                                int32_t my = relative_coord(COORD_TOP, config->entries[i].int_data[COORD_TOP], width, height);
                                int32_t mw = relative_coord(COORD_RIGHT, config->entries[i].int_data[COORD_RIGHT], width, height) - mx;
                                int32_t mh = relative_coord(COORD_BOTTOM, config->entries[i].int_data[COORD_BOTTOM], width, height) - my;

                                BitBlt(hdc, mx, my, mw, mh, hdcmem, 0, 0, SRCCOPY);

                                DeleteDC(hdcmem);

                                break;
                            }

                        case THEME_ENTRY_TYPE_COMPONENT_CAPTION:
                            {
                                SetBkMode(hdc, TRANSPARENT);
                                HGDIOBJ oldfont = SelectObject(hdc, (HFONT)config->entries[i].entry_data[0]->handle_data);

                                RECT rc;
                                rc.left = relative_coord(COORD_LEFT, config->entries[i].int_data[COORD_LEFT] + config->entries[i].int_data[4 + COORD_LEFT], width, height);
                                rc.right = relative_coord(COORD_RIGHT, config->entries[i].int_data[COORD_RIGHT] - config->entries[i].int_data[4 + COORD_RIGHT], width, height);
                                rc.top = relative_coord(COORD_TOP, config->entries[i].int_data[COORD_TOP] + config->entries[i].int_data[4 + COORD_TOP], width, height);
                                rc.bottom = relative_coord(COORD_BOTTOM, config->entries[i].int_data[COORD_BOTTOM] - config->entries[i].int_data[4 + COORD_BOTTOM], width, height);

                                if(config->entries[i].int_data[9] != -1){
                                    SetTextColor(hdc, color(config->entries[i].int_data[9]));
                                }

                                int len = GetWindowTextLengthW(hWnd);
                                wchar_t *text = calloc(len + 1, sizeof(wchar_t));
                                InternalGetWindowText(hWnd, text, len + 1);

                                DrawTextW(hdc, text, -1, &rc, DT_LEFT);
                            
                                free(text);
                                SelectObject(hdc, oldfont);

                                break;
                            }
                    }
                }

                /* HBRUSH redBrush = CreateSolidBrush(RGB(255, 0, 0)); */
                /* HBRUSH greenBrush = CreateSolidBrush(RGB(0, 255, 0)); */
                /* HBRUSH blueBrush = CreateSolidBrush(RGB(0, 0, 255)); */
                /* HBRUSH yellowBrush = CreateSolidBrush(RGB(255, 255, 0)); */

                /* HGDIOBJ oldBrush = SelectObject(hdc, yellowBrush); */
                /* Rectangle(hdc, 0, 0, width - 90, 30); */

                /* SelectObject(hdc, greenBrush); */
                /* Rectangle(hdc, width - 90, 0, width - 60, 30); */

                /* SelectObject(hdc, blueBrush); */
                /* Rectangle(hdc, width - 60, 0, width - 30, 30); */

                /* SelectObject(hdc, redBrush); */
                /* Rectangle(hdc, width - 30, 0, width, 30); */

                /* SelectObject(hdc, oldBrush); */
                /* DeleteObject(redBrush); */
                /* DeleteObject(greenBrush); */
                /* DeleteObject(blueBrush); */
                /* DeleteObject(yellowBrush); */
                ReleaseDC(hWnd, hdc);

                return 0;
            }
    }

    LRESULT result = wndproc ? CallWindowProcW(wndproc, hWnd, msg, wParam, lParam) : 0;

    /* if (msg != WM_NCPAINT && msg != WM_NCCALCSIZE) */
    /* { */
    /*     /1* MessageBoxW(hWnd, L"anyone here?", NULL, 0); *1/ */

    /*     /1* RECT rc; *1/ */
    /*     /1* GetWindowRect(hWnd, &rc); *1/ */
    /*     /1* InvalidateRect(hWnd, &rc, TRUE); *1/ */
    /*     /1* UpdateWindow(hWnd); *1/ */
    /*     RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_ERASENOW | RDW_UPDATENOW); */ 
    /*     /1* SetWindowPos(hWnd, NULL, 0, 0, 0, 0, SWP_FRAMECHANGED | SWP_DRAWFRAME | SWP_NOSIZE | SWP_NOMOVE | SWP_NOACTIVATE); *1/ */
    /* } */

    return result;

    return 0;
}
