#include <config.h>
#include <rwthemehook.h>
#include <windows.h>
#include <wingdi.h>

theme_config *config;
theme_entry *borders_entry;
theme_entry *min_button_entry;
theme_entry *max_button_entry;
theme_entry *close_button_entry;

static theme_entry WINAPI *get_resource(theme_entry_type type, wchar_t *name, theme_entry *entries, uint32_t count){
    for(uint32_t i = 0; i < count; i++){
        if(entries[i].type != type) continue;
        if(name && wcscmp(name, entries[i].name)) continue;
        return &entries[i];
    }
    
    return NULL;
}

void WINAPI rwtheme_process_config(){
    HANDLE mapping = OpenFileMappingW(FILE_MAP_READ, FALSE, CONFIG_MAPPING_NAME);
    uint32_t *entry_count = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, sizeof(uint32_t));
    size_t size = sizeof(theme_config) + sizeof(theme_entry) * *entry_count;
    UnmapViewOfFile(entry_count);
    MessageBoxW(NULL, L"Hooked!", NULL, 0);

    config = MapViewOfFile(mapping, FILE_MAP_READ, 0, 0, size);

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
                    config->entries[i].handle_data = CreateFontW(config->entries[i].int_data[0], 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, config->entries[i].string_data);
                    break;
                }

            case THEME_ENTRY_TYPE_RESOURCE_IMAGE:
                {
                    config->entries[i].handle_data = LoadImageW(NULL, config->entries[i].string_data, IMAGE_BITMAP, 0, 0, LR_LOADFROMFILE);
                    break;
                }
        }
    }
}
