#ifndef _CONFIG_H
#define _CONFIG_H

#include <stdint.h>

#define NAME_LENGTH 256
#define MAX_ENTRIES 512
#define CONFIG_MAPPING_NAME L"Local\\rwtheme_config"

typedef enum _theme_entry_type {
    THEME_ENTRY_TYPE_BORDERS,
    THEME_ENTRY_TYPE_RESOURCE_FONT,
    THEME_ENTRY_TYPE_RESOURCE_IMAGE,
    THEME_ENTRY_TYPE_RESOURCE_DLL,
    THEME_ENTRY_TYPE_COMPONENT_RECT,
    THEME_ENTRY_TYPE_COMPONENT_IMAGE,
    THEME_ENTRY_TYPE_COMPONENT_CAPTION,
    THEME_ENTRY_TYPE_COMPONENT_MINIMIZEBUTTON,
    THEME_ENTRY_TYPE_COMPONENT_MAXIMIZEBUTTON,
    THEME_ENTRY_TYPE_COMPONENT_CLOSEBUTTON,
    THEME_ENTRY_TYPE_COMPONENT_CUSTOMBUTTON,
    THEME_ENTRY_TYPE_LAST
} theme_entry_type;

typedef struct _theme_entry {
    theme_entry_type type;
    wchar_t name[NAME_LENGTH];
    wchar_t string_data[NAME_LENGTH];
    wchar_t string_data_ext[NAME_LENGTH];
    int32_t int_data[16];
    void *handle_data;
    struct _theme_entry *entry_data[2];
} theme_entry;

typedef struct _theme_config {
    uint32_t entry_count;
    char name[NAME_LENGTH];
    theme_entry entries[];
} theme_config;

typedef struct _theme_parse_result {
    int status;
    char error[NAME_LENGTH];
    theme_config *config;
} theme_parse_result;

#define MAX_CONFIG_SIZE (sizeof(theme_config) + MAX_ENTRIES * sizeof(theme_entry))

theme_parse_result parse_theme_config(wchar_t *filename);
wchar_t *parse_resolve_error(int error);

#endif
