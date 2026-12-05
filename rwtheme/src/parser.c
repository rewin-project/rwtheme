#include <wchar.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <cJSON.h>

#include <config.h>

static void json_error(theme_parse_result *result){
    result->status = 0;
    strcpy_s(result->error, NAME_LENGTH, cJSON_GetErrorPtr());
    result->error[NAME_LENGTH - 1] = 0;
}

static void json_error_custom(theme_parse_result *result, char *error){
    result->status = 0;
    strcpy_s(result->error, NAME_LENGTH, error);
    result->error[NAME_LENGTH - 1] = 0;
}

static void json_error_size(theme_parse_result *result){
    result->status = 0;
    strcpy_s(result->error, NAME_LENGTH, "Configuration file is too large");
}

char *theme_entry_type_names[] = {
    "THEME_ENTRY_TYPE_BORDERS",
    "THEME_ENTRY_TYPE_RESOURCE_FONT",
    "THEME_ENTRY_TYPE_RESOURCE_IMAGE",
    "THEME_ENTRY_TYPE_RESOURCE_DLL",
    "THEME_ENTRY_TYPE_COMPONENT_RECT",
    "THEME_ENTRY_TYPE_COMPONENT_IMAGE",
    "THEME_ENTRY_TYPE_COMPONENT_CAPTION",
    "THEME_ENTRY_TYPE_COMPONENT_MINIMIZEBUTTON",
    "THEME_ENTRY_TYPE_COMPONENT_MAXIMIZEBUTTON",
    "THEME_ENTRY_TYPE_COMPONENT_CLOSEBUTTON",
    "THEME_ENTRY_TYPE_COMPONENT_CUSTOMBUTTON",
    "THEME_ENTRY_TYPE_LAST"
};

theme_parse_result parse_theme_config(wchar_t *filename){
    theme_parse_result result = {0};

    FILE *file = _wfopen(filename, L"r");
    fseek(file, 0, SEEK_END);
    long filesize = ftell(file);
    fseek(file, 0, SEEK_SET);

    char *filedata = calloc(filesize + 1, 1);
    fread(filedata, 1, filesize, file);
    filedata[filesize] = 0;
    fclose(file);

    cJSON *json = cJSON_Parse(filedata);
    if(json == NULL){
        json_error(&result);
        goto end;
    }

    theme_entry entries[MAX_ENTRIES];
    memset(&entries, 0, sizeof(theme_entry) * MAX_ENTRIES);

    int entry_count = 0;

    cJSON *resources = cJSON_GetObjectItemCaseSensitive(json, "resources");
    if(!cJSON_IsObject(resources)){
        json_error_custom(&result, "Missing mandatory resources key");
        goto end;
    }

    cJSON *borders = cJSON_GetObjectItemCaseSensitive(json, "borders");
    if(!cJSON_IsObject(borders)){
        json_error_custom(&result, "Missing mandatory borders key");
        goto end;
    }

    cJSON *components = cJSON_GetObjectItemCaseSensitive(json, "components");
    if(!cJSON_IsArray(components)){
        json_error_custom(&result, "Missing mandatory components key");
        goto end;
    }

    cJSON *fonts = cJSON_GetObjectItemCaseSensitive(resources, "fonts");
    if(cJSON_IsArray(fonts)){
        cJSON *font = NULL;
        cJSON_ArrayForEach(font, fonts){
            if(entry_count >= MAX_ENTRIES){
                json_error_size(&result);
                goto end;
            }

            cJSON *name = cJSON_GetObjectItemCaseSensitive(font, "name");
            cJSON *fontname = cJSON_GetObjectItemCaseSensitive(font, "fontName");
            cJSON *fontsize = cJSON_GetObjectItemCaseSensitive(font, "fontSize");
            cJSON *fontweight = cJSON_GetObjectItemCaseSensitive(font, "fontWeight");
            cJSON *italic = cJSON_GetObjectItemCaseSensitive(font, "italic");
            cJSON *underline = cJSON_GetObjectItemCaseSensitive(font, "underline");
            cJSON *strikeout = cJSON_GetObjectItemCaseSensitive(font, "strikeout");

            if(!cJSON_IsString(name) || !cJSON_IsString(fontname) || !cJSON_IsNumber(fontsize)){
                json_error_custom(&result, "Invalid font data in resource definition");
                goto end;
            }

            if(cJSON_IsNumber(fontweight)){
                entries[entry_count].int_data[1] = fontweight->valueint;
            }

            if(cJSON_IsBool(italic)){
                entries[entry_count].int_data[2] = italic->valueint;
            }

            if(cJSON_IsBool(underline)){
                entries[entry_count].int_data[3] = underline->valueint;
            }

            if(cJSON_IsBool(strikeout)){
                entries[entry_count].int_data[4] = strikeout->valueint;
            }

            entries[entry_count].type = THEME_ENTRY_TYPE_RESOURCE_FONT;
            entries[entry_count].int_data[0] = fontsize->valueint;
            mbstowcs(entries[entry_count].name, name->valuestring, NAME_LENGTH);
            mbstowcs(entries[entry_count].string_data, fontname->valuestring, NAME_LENGTH);
            entry_count++;
        }
    }

    cJSON *images = cJSON_GetObjectItemCaseSensitive(resources, "images");
    if(cJSON_IsArray(images)){
        cJSON *image = NULL;
        cJSON_ArrayForEach(image, images){
            if(entry_count >= MAX_ENTRIES){
                json_error_size(&result);
                goto end;
            }

            cJSON *name = cJSON_GetObjectItemCaseSensitive(image, "name");
            cJSON *file = cJSON_GetObjectItemCaseSensitive(image, "file");

            if(!cJSON_IsString(name) || !cJSON_IsString(file)){
                json_error_custom(&result, "Invalid image data in resource definition");
                goto end;
            }

            entries[entry_count].type = THEME_ENTRY_TYPE_RESOURCE_IMAGE;
            mbstowcs(entries[entry_count].name, name->valuestring, NAME_LENGTH);
            mbstowcs(entries[entry_count].string_data, file->valuestring, NAME_LENGTH);
            entry_count++;
        }
    }

    cJSON *dlls = cJSON_GetObjectItemCaseSensitive(resources, "dlls");
    if(cJSON_IsArray(dlls)){
        cJSON *dll = NULL;
        cJSON_ArrayForEach(dll, dlls){
            if(entry_count >= MAX_ENTRIES){
                json_error_size(&result);
                goto end;
            }

            cJSON *name = cJSON_GetObjectItemCaseSensitive(dll, "name");
            cJSON *file = cJSON_GetObjectItemCaseSensitive(dll, "file");

            if(!cJSON_IsString(name) || !cJSON_IsString(file)){
                json_error_custom(&result, "Invalid dll data in resource definition");
                goto end;
            }

            entries[entry_count].type = THEME_ENTRY_TYPE_RESOURCE_DLL;
            mbstowcs(entries[entry_count].name, name->valuestring, NAME_LENGTH);
            mbstowcs(entries[entry_count].string_data, file->valuestring, NAME_LENGTH);
            entry_count++;
        }
    }
    
    if(entry_count >= MAX_ENTRIES){
        json_error_size(&result);
        goto end;
    }

    cJSON *borderleft = cJSON_GetObjectItemCaseSensitive(borders, "left");
    cJSON *borderright = cJSON_GetObjectItemCaseSensitive(borders, "right");
    cJSON *bordertop = cJSON_GetObjectItemCaseSensitive(borders, "top");
    cJSON *borderbottom = cJSON_GetObjectItemCaseSensitive(borders, "bottom");

    if(!cJSON_IsNumber(borderleft) || !cJSON_IsNumber(borderright) || !cJSON_IsNumber(bordertop) || !cJSON_IsNumber(borderbottom)){
        json_error_custom(&result, "Invalid borders data");
        goto end;
    }

    entries[entry_count].type = THEME_ENTRY_TYPE_BORDERS;
    entries[entry_count].int_data[0] = borderleft->valueint;
    entries[entry_count].int_data[1] = borderright->valueint;
    entries[entry_count].int_data[2] = bordertop->valueint;
    entries[entry_count].int_data[3] = borderbottom->valueint;
    entry_count++;

    cJSON *component = NULL;
    cJSON_ArrayForEach(component, components){
        if(entry_count >= MAX_ENTRIES){
            json_error_size(&result);
            goto end;
        }

        cJSON *type = cJSON_GetObjectItemCaseSensitive(component, "type");
        if(!cJSON_IsString(type)){
            json_error_custom(&result, "Invalid component type");
            goto end;
        }

        if(!strcmp(type->valuestring, "rect")){
            entries[entry_count].type = THEME_ENTRY_TYPE_COMPONENT_RECT;

            cJSON *color = cJSON_GetObjectItemCaseSensitive(component, "color");
            if(!cJSON_IsNumber(color)){
                json_error_custom(&result, "Invalid color for rect component");
                goto end;
            }

            entries[entry_count].int_data[4] = color->valueint;
        }else if(!strcmp(type->valuestring, "image")){
            entries[entry_count].type = THEME_ENTRY_TYPE_COMPONENT_IMAGE;

            cJSON *image = cJSON_GetObjectItemCaseSensitive(component, "image");
            if(!cJSON_IsString(image)){
                json_error_custom(&result, "Invalid image data for image component");
                goto end;
            }

            mbstowcs(entries[entry_count].name, image->valuestring, NAME_LENGTH);
        }else if(!strcmp(type->valuestring, "caption")){
            entries[entry_count].type = THEME_ENTRY_TYPE_COMPONENT_CAPTION;

            cJSON *font = cJSON_GetObjectItemCaseSensitive(component, "font");
            if(!cJSON_IsString(font)){
                json_error_custom(&result, "Invalid font data for caption component");
                goto end;
            }

            mbstowcs(entries[entry_count].name, font->valuestring, NAME_LENGTH);

            cJSON *padding = cJSON_GetObjectItemCaseSensitive(component, "padding");
            if(cJSON_IsObject(padding)){
                cJSON *left = cJSON_GetObjectItemCaseSensitive(padding, "left");
                cJSON *right = cJSON_GetObjectItemCaseSensitive(padding, "right");
                cJSON *top = cJSON_GetObjectItemCaseSensitive(padding, "top");
                cJSON *bottom = cJSON_GetObjectItemCaseSensitive(padding, "bottom");

                if(!cJSON_IsNumber(left) || !cJSON_IsNumber(right) || !cJSON_IsNumber(top) || !cJSON_IsNumber(bottom)){
                    json_error_custom(&result, "Invalid padding data for caption component");
                    goto end;
                }

                entries[entry_count].int_data[4] = left->valueint;
                entries[entry_count].int_data[5] = right->valueint;
                entries[entry_count].int_data[6] = top->valueint;
                entries[entry_count].int_data[7] = bottom->valueint;
            }

            cJSON *backcolor = cJSON_GetObjectItemCaseSensitive(component, "backColor");
            if(cJSON_IsNumber(backcolor)){
                entries[entry_count].int_data[8] = backcolor->valueint;
            }else{
                entries[entry_count].int_data[8] = -1;
            }

            cJSON *textcolor = cJSON_GetObjectItemCaseSensitive(component, "textColor");
            if(cJSON_IsNumber(textcolor)){
                entries[entry_count].int_data[9] = textcolor->valueint;
            }else{
                entries[entry_count].int_data[9] = -1;
            }
        }else if(!strcmp(type->valuestring, "minimizeButton")){
            entries[entry_count].type = THEME_ENTRY_TYPE_COMPONENT_MINIMIZEBUTTON;

            cJSON *image = cJSON_GetObjectItemCaseSensitive(component, "image");
            if(cJSON_IsString(image)){
                mbstowcs(entries[entry_count].name, image->valuestring, NAME_LENGTH);
            }

            cJSON *backcolor = cJSON_GetObjectItemCaseSensitive(component, "backColor");
            if(cJSON_IsNumber(backcolor)){
                entries[entry_count].int_data[4] = backcolor->valueint; 
            }else{
                entries[entry_count].int_data[4] = -1;
            }
        }else if(!strcmp(type->valuestring, "maximizeButton")){
            entries[entry_count].type = THEME_ENTRY_TYPE_COMPONENT_MAXIMIZEBUTTON;
 
            cJSON *image = cJSON_GetObjectItemCaseSensitive(component, "image");
            if(cJSON_IsString(image)){
                mbstowcs(entries[entry_count].name, image->valuestring, NAME_LENGTH);
            }

            cJSON *backcolor = cJSON_GetObjectItemCaseSensitive(component, "backColor");
            if(cJSON_IsNumber(backcolor)){
                entries[entry_count].int_data[4] = backcolor->valueint; 
            }else{
                entries[entry_count].int_data[4] = -1;
            }       
        }else if(!strcmp(type->valuestring, "closeButton")){
            entries[entry_count].type = THEME_ENTRY_TYPE_COMPONENT_CLOSEBUTTON;

            cJSON *image = cJSON_GetObjectItemCaseSensitive(component, "image");
            if(cJSON_IsString(image)){
                mbstowcs(entries[entry_count].name, image->valuestring, NAME_LENGTH);
            }

            cJSON *backcolor = cJSON_GetObjectItemCaseSensitive(component, "backColor");
            if(cJSON_IsNumber(backcolor)){
                entries[entry_count].int_data[4] = backcolor->valueint; 
            }else{
                entries[entry_count].int_data[4] = -1;
            }
        }else if(!strcmp(type->valuestring, "customButton")){
            entries[entry_count].type = THEME_ENTRY_TYPE_COMPONENT_CUSTOMBUTTON;

            cJSON *image = cJSON_GetObjectItemCaseSensitive(component, "image");
            if(cJSON_IsString(image)){
                mbstowcs(entries[entry_count].name, image->valuestring, NAME_LENGTH);
            }

            cJSON *backcolor = cJSON_GetObjectItemCaseSensitive(component, "backColor");
            if(cJSON_IsNumber(backcolor)){
                entries[entry_count].int_data[4] = backcolor->valueint; 
            }else{
                entries[entry_count].int_data[4] = -1;
            }

            cJSON *dll = cJSON_GetObjectItemCaseSensitive(component, "dll");
            if(cJSON_IsString(dll)){
                mbstowcs(entries[entry_count].string_data, dll->valuestring, NAME_LENGTH);

                cJSON *callback = cJSON_GetObjectItemCaseSensitive(component, "callback");
                if(cJSON_IsString(callback)){
                    mbstowcs(entries[entry_count].string_data_ext, callback->valuestring, NAME_LENGTH);
                }
            }
        }else{
            json_error_custom(&result, "Invalid component type");
            goto end;
        }

        cJSON *left = cJSON_GetObjectItemCaseSensitive(component, "left");
        cJSON *right = cJSON_GetObjectItemCaseSensitive(component, "right");
        cJSON *top = cJSON_GetObjectItemCaseSensitive(component, "top");
        cJSON *bottom = cJSON_GetObjectItemCaseSensitive(component, "bottom");

        if(!cJSON_IsNumber(left) || !cJSON_IsNumber(right) || !cJSON_IsNumber(top) || !cJSON_IsNumber(bottom)){
            json_error_custom(&result, "Invalid component coordinates");
            goto end;
        }

        entries[entry_count].int_data[0] = left->valueint;
        entries[entry_count].int_data[1] = right->valueint;
        entries[entry_count].int_data[2] = top->valueint;
        entries[entry_count].int_data[3] = bottom->valueint;
        entry_count++;
    }

    result.status = 1;
    result.config = calloc(1, sizeof(theme_config) + sizeof(theme_entry) * entry_count);
    result.config->entry_count = entry_count;
    memcpy(result.config->entries, entries, sizeof(theme_entry) * entry_count);

end:
    free(filedata);
    cJSON_Delete(json);
    return result;
}
