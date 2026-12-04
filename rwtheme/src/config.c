#include <windows.h>
#include <stdlib.h>

#include "config.h"

wchar_t *load_config(wchar_t *configname){
    theme_parse_result result = parse_theme_config(configname);

    if(result.status == 0){
        wchar_t *errmsg = calloc(NAME_LENGTH, sizeof(wchar_t));
        wcscpy(errmsg, L"Failed to read config: ");

        wchar_t buf[NAME_LENGTH];
        mbstowcs(buf, result.error, NAME_LENGTH);
        wcscat_s(errmsg, NAME_LENGTH, buf);

        return errmsg;
    }

    HANDLE mapping = CreateFileMappingW(INVALID_HANDLE_VALUE, NULL, PAGE_READWRITE, 0, MAX_CONFIG_SIZE, CONFIG_MAPPING_NAME);
    LPVOID memconfig = MapViewOfFile(mapping, FILE_MAP_WRITE, 0, 0, 0);

    memcpy(memconfig, result.config, sizeof(theme_config) + sizeof(theme_entry) * result.config->entry_count);

    /* UnmapViewOfFile(memconfig); */
    /* CloseHandle(mapping); */

    return NULL;
}
