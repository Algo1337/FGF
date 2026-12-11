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

typedef GLFWwindow *gui_window;

typedef u32 rgb_t;

typedef enum
{
    fsl_null = 0,
    fsl_box,
    fsl_text,
    fsl_button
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
    rgb_t       hover_color;

    int         sig;
    string      buffer;
} _control;

typedef _control *control_t;
typedef _control **controls_t;

typedef _control btn;
typedef _control *btn_t;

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
} _guiapp;

typedef _guiapp *gui_t;
typedef _guiapp App;

// init.c
public gui_t        init_gui(int w, int h, const string title, u32 bg, const string font_path);
public int          find_hovering_control(gui_t app, location_t cursor);
public int          find_control(gui_t app, string id);
public bool         append_control(gui_t app, control_t c);
public fn           run_gui(gui_t app, void (*update)());
public fn           close_gui(gui_t app);

// control.c
public control_t    create_control(ctrl_t typ, string id, sz_t size, location_t position, rgb_t bg, int r);
public fn           draw_content(control_t b, rgb_t color);
public bool         is_hovering(control_t b, int x, int y);

// font.c
public fn           load_font(const string path);
public fn           create_font();
public fn           gui_draw_text(const char *text, float x, float y);

// utils.c
public fn           ClearColor(u32 color);
#endif