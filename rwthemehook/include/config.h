#ifndef _CONFIG_H
#define _CONFIG_H

#define NAME_LENGTH 256

typedef enum _ui_component_type {
    UI_COMPONENT_TYPE_UNKNOWN,
    UI_COMPONENT_TYPE_TITLEBAR,
    UI_COMPONENT_TYPE_BUTTON
} ui_component_type;

typedef struct _ui_component {
    ui_component_type type;
    int x;
    int y;
    int width;
    int height;
    char fontname[NAME_LENGTH];
    int fontsize;
    char text[NAME_LENGTH];
    void *param;
} ui_component;

typedef struct _theme_config {
    char name[NAME_LENGTH];
    int component_count;
    ui_component components[];
} theme_config;

#endif
