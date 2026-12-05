#include <config.h>
#include <errhandlingapi.h>
#include <memoryapi.h>
#include <rwthemehook.h>
#include <string.h>
#include <windows.h>
#include <wingdi.h>

#include <stdio.h>

theme_config *config;
theme_entry *borders_entry;
theme_entry *min_button_entry;
theme_entry *max_button_entry;
theme_entry *close_button_entry;

static theme_entry *get_resource(theme_entry_type type, wchar_t *name, theme_entry *entries, uint32_t count){
    for(uint32_t i = 0; i < count; i++){
        if(entries[i].type != type) continue;
        if(name && wcscmp(name, entries[i].name)) continue;
        return &entries[i];
    }
    
    return NULL;
}

void rwtheme_process_config(){
    HANDLE mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, CONFIG_MAPPING_NAME);

    if(!mapping){
        MessageBoxW(NULL, L"no mapping", NULL, 0);
        return;
    }

    uint32_t *entry_count = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, sizeof(uint32_t));
    
    if(!entry_count){
        MessageBoxW(NULL, L"no entry count", NULL, 0);
        return;
    }

    size_t size = sizeof(theme_config) + sizeof(theme_entry) * *entry_count;
    UnmapViewOfFile(entry_count);

    void *cfg = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, size);

    if(!cfg){
        MessageBoxW(NULL, L"no config", NULL, 0);
        return;
    }

    config = malloc(size);
    memcpy(config, cfg, size);
    UnmapViewOfFile(cfg);

    for(uint32_t i = 0; i < config->entry_count; i++){
        switch((uint32_t)config->entries[i].type){
            case THEME_ENTRY_TYPE_BORDERS: 
                {
                    borders_entry = &config->entries[i];
                    break;
                }

            case THEME_ENTRY_TYPE_COMPONENT_IMAGE:
                {
                    config->entries[i].entry_data[0] = get_resource(THEME_ENTRY_TYPE_RESOURCE_IMAGE, config->entries[i].name, config->entries, config->entry_count);
                    break;
                }

            case THEME_ENTRY_TYPE_COMPONENT_CAPTION:
                {
                    config->entries[i].entry_data[0] = get_resource(THEME_ENTRY_TYPE_RESOURCE_FONT, config->entries[i].name, config->entries, config->entry_count);
                    break;
                }

            case THEME_ENTRY_TYPE_COMPONENT_MINIMIZEBUTTON:
                {
                    config->entries[i].entry_data[0] = get_resource(THEME_ENTRY_TYPE_RESOURCE_IMAGE, config->entries[i].name, config->entries, config->entry_count);
                    min_button_entry = &config->entries[i];
                    break;
                }

            case THEME_ENTRY_TYPE_COMPONENT_MAXIMIZEBUTTON:
                {
                    config->entries[i].entry_data[0] = get_resource(THEME_ENTRY_TYPE_RESOURCE_IMAGE, config->entries[i].name, config->entries, config->entry_count);
                    max_button_entry = &config->entries[i];
                    break;
                }

            case THEME_ENTRY_TYPE_COMPONENT_CLOSEBUTTON:
                {
                    config->entries[i].entry_data[0] = get_resource(THEME_ENTRY_TYPE_RESOURCE_IMAGE, config->entries[i].name, config->entries, config->entry_count);
                    close_button_entry = &config->entries[i];
                    break;
                }

            case THEME_ENTRY_TYPE_RESOURCE_FONT:
                {
                    config->entries[i].handle_data = CreateFontW(config->entries[i].int_data[0], 0, 0, 0, config->entries[i].int_data[1], config->entries[i].int_data[2], config->entries[i].int_data[3], config->entries[i].int_data[4], 0, 0, 0, 0, 0, config->entries[i].string_data);
                    break;
                }

            case THEME_ENTRY_TYPE_RESOURCE_IMAGE:
                {
                    config->entries[i].handle_data = LoadImageW(NULL, config->entries[i].string_data, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);

                    if(!LoadImageW(NULL, config->entries[i].string_data, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE)){
                        wchar_t x[17];
                        _itow(GetLastError(), x, 10);
                        MessageBoxW(NULL, x, NULL, 0);
                    }

                    break;
                }
        }
    }
}
