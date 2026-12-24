// gcc -nostdlib elements.c -o element.fsl -lfsl -e BODY
#include <fslgui.h>

_control BODY = (_control){
    .type = -1, .id = "APP",
    .location = {0}, .size = {300, 100},
    .background = 0x00000000, .radius = 0,
    .visible = true, .color = 0x00000000,
    .hover_color = 0, .gradient = 0,
    .end_grad = 0, .sig = 0, .buffer = NULL
};

_control TITLE = (_control){
    .type = fsl_text, .id = "title",
    .location = {120, 20}, .size = {0, 0},
    .background = 0x00FF0000, .radius = 0,
    .visible = true, .color = 0x00FF0000,
    .hover_color = 0, .sig = 0, .buffer = "TITLE"
};

_control LABEL_BG = (_control){
    .type = fsl_textbox, .id = "bitch_field",
    .location = {10, 50}, .size = {280, 30},
    .background = 0x00FFFFFF, .radius = 10,
    .visible = true, .color = 0x00FFFFFF,
    .hover_color = 0, .gradient = 0,
    .end_grad = 0, .sig = 0,
    .buffer = 0
};

_control LABEL_VALUE = (_control){
    .type = fsl_text, .id = "hello_world",
    .location = {30, 58}, .size = {0, 0},
    .background = 0x00FF0000, .radius = 0,
    .visible = true, .color = 0x00FF0000,
    .hover_color = 0, .gradient = 0,
    .end_grad = 0, .sig = 0,
    .buffer = "Hello World"
};
