#pragma once
#include <fsl.h>

// GLFW3 Requirements
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <GLFW/glfw3.h>
#include <GL/gl.h>
#include <math.h>

#ifndef _FSL_GUI_H
#define _FSL_GUI_H


// Version Format VV:YY:MM:EE. ex: 01.26.12.5
// Version 1.26.29
#define _FSL_GUI_1_26_12_5_

typedef GLFWwindow *gui_window;
typedef u32 rgb_t;

typedef enum
{
    fsl_null = 0,
    fsl_box,
    fsl_text,
    fsl_button,
    fsl_textbox
} ctrl_t;

typedef struct { int x, y; } _pos;

typedef _pos sz_t;
typedef _pos location_t;

typedef struct
{
    ctrl_t      type;
    string      id;
    location_t  location;
    sz_t        size;
    rgb_t       background;
    u32         radius;
    bool        visible;
    rgb_t       color;
    rgb_t       hover_color;
    bool        gradient;
    rgb_t       end_grad;

    u64         sig;
    string      buffer;

    void        (*DefaultBehavior)();
    void        (*OnPaint)();
    void        (*OnClick)();
    void        (*OnRelease)();
    int         (*OnHover)();
    int         (*OnLeave)();

    void        (*OnKeyPress)();
    void        (*OnKeyRelease)();
} _control __attribute__((packed));

typedef _control *control_t;
typedef _control **controls_t;
typedef _control *btn_t;

#define btn_allocate() \
    allocate(0, sizeof(_control) * 2);

#define get_btn_text(p) \
    p + sizeof(_control);

typedef struct
{
    control_t   control;
    control_t   sub;
} _element;

typedef _element *element_t;
typedef _element **elements_t;

typedef struct 
{
    gui_window  window;
    rgb_t       background;
    sz_t        size;
    location_t  location;
    control_t   hovering;
    control_t   focused;
    controls_t  controls;
    len_t       cc; // control count
    location_t  cursor;
} _guiapp;

typedef _guiapp *gui_t;
typedef _guiapp App;

extern int _PID_;
extern double last_tick;
extern gui_t _APP_;
extern int KEEP_WINDOW_UP_FRONT;

#define CTRL(n, t, i, x, y, w, h, bg, r, fg, buf) \
_control n = (_control){                         \
    .type = t,                                   \
    .id = i,                                     \
    .location = {x, y},                          \
    .size = {w, h},                              \
    .background = bg,                            \
    .radius = r,                                 \
    .visible = true,                             \
    .color = fg,                                 \
    .hover_color = 0,                            \
    .gradient = 0,                               \
    .end_grad = 0,                               \
    .sig = 0,                                    \
    .buffer = buf,                               \
    0, 0, 0, 0, 0, 0, 0                          \
};


#define set_cursor(c) glfwCreateStandardCursor(c)

// init.c
public fn           toggle_window_front();
public gui_t        init_gui(int w, int h, const string title, u32 bg, const string font_path, int custom_window);
public int          find_hovering_control(gui_t app, location_t cursor);
public int          find_control(gui_t app, string id);
public bool         append_control(gui_t app, control_t c);
public bool         append_element(gui_t app, element_t e);
public fn           run_gui(gui_t app, void (*on_paint)());
public fn           handle_close(gui_window window);
public fn           close_gui(gui_t app);

// handlers.c
public fn           handle_window(gui_t a);
public fn           handle_mouse(gui_window window, int button, int action, int mods);
public fn           handle_key(gui_window window, int key, int scancode, int action, int mods);

// control.c
public control_t    create_control(ctrl_t typ, string id, sz_t size, location_t position, rgb_t bg, int r);
public fn           draw_content(control_t b, rgb_t color);
public bool         is_hovering(control_t b, int x, int y);
public fn           control_destruct(control_t c);

// font.c
public fn           load_font(const string path);
public fn           create_font();
public int          gui_text_width(const char *text);
public fn           gui_draw_text(const char *text, float x, float y, rgb_t color);
public fn           gui_draw_text_gradient(const char *text, float x, float y, rgb_t start_color, rgb_t end_color);

// utils.c
/* Check ctrl+c Key */
#define is_ctrlc_keybind(key) \
    key == GLFW_KEY_C && (mods & GLFW_MOD_CONTROL)

/* Check capital character key */
#define is_capital_key_pressed(key) \
    key >= GLFW_KEY_A && key <= GLFW_KEY_Z && (mods & GLFW_MOD_SHIFT)

/* Check number symbol (shift + num) */
#define is_num_symbol_pressed(key) \
    key >= GLFW_KEY_0 && key <= GLFW_KEY_9 && (mods & GLFW_MOD_SHIFT)

/* Check ASCII Key */
#define is_ascii_key_press(key) \
    key >= GLFW_KEY_A && key <= GLFW_KEY_Z

/* Check Num Key */
#define is_num_key_pressed(key) \
    key >= GLFW_KEY_0 && key <= GLFW_KEY_9

public fn           ClearColor(u32 color);

/*
        [ element/element.c ]
*/
public fn           textbox_destruct(element_t b);

/* 
        [ element/textbox.c ]
*/
public element_t    create_textbox(string id, sz_t size, location_t position, rgb_t bg, rgb_t txt_color, int r);

/* Event Handlers */
public bool         set_txtbox_hover_handlers(element_t e, int (*on_hover)(), int (*on_leave)());
public bool         set_txtbox_mouse_handlers(element_t e, void (*on_click)(), void (*on_release)());
public bool         set_txtbox_key_handlers(element_t e, void (*on_key_press)(), void (*on_key_release)());
public bool         set_text_hover_handlers(element_t e, int (*on_hover)(), int (*on_leave)());
public bool         set_text_mouse_handlers(element_t e, void (*on_click)(), void (*on_release)());
public bool         set_text_key_handlers(element_t e, void (*on_key_press)(), void (*on_key_release)());

/* Utils */
public fn           set_text_sz(element_t e, sz_t size);
public fn           change_color(element_t e, rgb_t color, rgb_t bg);
public bool         set_text_gradient(element_t e, rgb_t start, rgb_t end);
public location_t   get_cursor_position(element_t e);
public location_t   get_default_text_location(element_t e);
public bool         change_txtbox_field(element_t b, string q);
#endif