#include <stdarg.h>
#include <windows.h>

void rwtheme_dbgprint(wchar_t *fmt, ...){
    va_list args;
    va_start(args, fmt);

    wchar_t buffer[256];
    wvsprintfW(buffer, fmt, args);
    OutputDebugStringW(buffer);

    va_end(args);
}
