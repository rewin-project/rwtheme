#include "config.h"
#include <stdlib.h>
/* #include <wingdi.h> */
#define DLL 1

#include <windows.h>
#include <windowsx.h>
#include <rwthemehook.h>

int config_processed = 0;

typedef enum _coord_type {
    COORD_TYPE_LEFT,
    COORD_TYPE_RIGHT,
    COORD_TYPE_TOP,
    COORD_TYPE_BOTTOM
} coord_type;

static int32_t WINAPI relative_coord(coord_type type, int32_t value, int32_t width, int32_t height){
    switch(type){
        case COORD_TYPE_LEFT: return value;
        case COORD_TYPE_RIGHT: return value > 0 ? value : width - value;
        case COORD_TYPE_TOP: return value;
        case COORD_TYPE_BOTTOM: return value > 0 ? value : height - value;
    }

    return value;
}

static int32_t WINAPI absolute_coord(coord_type type, int32_t value, RECT *rc){
    switch(type){
        case COORD_TYPE_LEFT: return rc->left + value;
        case COORD_TYPE_RIGHT: return value > 0 ? rc->left + value : rc->right - value;
        case COORD_TYPE_TOP: return rc->top + value;
        case COORD_TYPE_BOTTOM: return value > 0 ? rc->top + value : rc->bottom - value;
    }

    return value;
}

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

                if(wParam){
                    LPNCCALCSIZE_PARAMS params = (LPNCCALCSIZE_PARAMS)lParam;
                    params->rgrc[0].left += borders_entry->int_data[0];
                    params->rgrc[0].right += borders_entry->int_data[1];
                    params->rgrc[0].top += borders_entry->int_data[2];
                    params->rgrc[0].bottom += borders_entry->int_data[3];
                }else{
                    PRECT rc = (PRECT)lParam;
                    rc->left = borders_entry->int_data[0];
                    rc->right = borders_entry->int_data[1];
                    rc->top = borders_entry->int_data[2];
                    rc->bottom = borders_entry->int_data[3];
                }

                return 0;
            }

        case WM_ACTIVATE:
        case WM_NCACTIVATE:
            {
                RedrawWindow(hWnd, NULL, NULL, RDW_INVALIDATE | RDW_ERASE | RDW_FRAME | RDW_UPDATENOW);
                return TRUE;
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
                    x > rcWindow.left + borders_entry->int_data[0] &&
                    x < rcWindow.left + rcWindow.right - borders_entry->int_data[1] &&
                    y > rcWindow.top + borders_entry->int_data[2] &&
                    y < rcWindow.top + rcWindow.bottom - borders_entry->int_data[3]
                ){
                    return HTCLIENT;
                }

                return HTCAPTION;
            }

        case WM_NCLBUTTONDOWN:
            {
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

        case WM_NCPAINT:
            {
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
                                HBRUSH brush = CreateSolidBrush(RGB(GetBValue(config->entries[i].int_data[4]), GetGValue(config->entries[i].int_data[4]), GetRValue(config->entries[i].int_data[4])));
                                HGDIOBJ oldbrush = SelectObject(hdc, brush);

                                Rectangle(
                                    hdc,
                                    relative_coord(COORD_TYPE_LEFT, config->entries[i].int_data[0], width, height),
                                    relative_coord(COORD_TYPE_TOP, config->entries[i].int_data[2], width, height),
                                    relative_coord(COORD_TYPE_RIGHT, config->entries[i].int_data[1], width, height),
                                    relative_coord(COORD_TYPE_BOTTOM, config->entries[i].int_data[3], width, height)
                                );

                                SelectObject(hdc, oldbrush);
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

                                int32_t mx = relative_coord(COORD_TYPE_LEFT, config->entries[i].int_data[0], width, height);
                                int32_t my = relative_coord(COORD_TYPE_TOP, config->entries[i].int_data[2], width, height);
                                int32_t mw = relative_coord(COORD_TYPE_RIGHT, config->entries[i].int_data[1], width, height) - mx;
                                int32_t mh = relative_coord(COORD_TYPE_BOTTOM, config->entries[i].int_data[3], width, height) - my;

                                BitBlt(hdc, mx, my, mw, mh, hdcmem, 0, 0, SRCCOPY);

                                DeleteDC(hdcmem);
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

    return CallWindowProcW(wndproc, hWnd, msg, wParam, lParam);
}
