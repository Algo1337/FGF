#include "fslgui.h"

int KEEP_WINDOW_UP_FRONT = 0;

public fn toggle_window_front()
{
    KEEP_WINDOW_UP_FRONT = !KEEP_WINDOW_UP_FRONT;
    glfwSetWindowAttrib(_APP_->window, GLFW_FLOATING, KEEP_WINDOW_UP_FRONT);
}

public gui_t init_gui(int w, int h, const string title, u32 bg, const string font_path, int custom_window)
{
    App a;
    memzero(&a, sizeof(_guiapp));
    if(!glfwInit())
        return NULL;
    
    a.size.x = w;
    a.size.y = h;
    a.background = bg;
    a.controls = allocate(0, sizeof(control_t *));
    a.cc = 0;
    a.cursor = (location_t){0};
    if(custom_window) {
        glfwWindowHint(GLFW_DECORATED, GLFW_FALSE);
        glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
        glfwWindowHint(GLFW_FLOATING, GLFW_TRUE);
    }

    a.window = glfwCreateWindow(w, h, title, NULL, NULL);
    if(!a.window)
        return NULL;

    glfwSetWindowAttrib(a.window, GLFW_RESIZABLE, GLFW_FALSE);
    glfwMakeContextCurrent(a.window);
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glOrtho(0, w, h, 0, -1, 1);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if(font_path)
    {
        load_font(font_path);
        create_font();
    }

    _APP_ = to_heap(&a, sizeof(_guiapp));
    last_tick = glfwGetTime();

    if(custom_window)
    {
        append_control(_APP_, create_control(
            fsl_box, "cursor", (sz_t){w, 30}, 
            (location_t){0, 0},
            0x00FFFFFF, 0
        ));
    }

    return _APP_;
}

public int find_hovering_control(gui_t app, location_t cursor)
{
    if(!app)
        return -1;

    for(int i = app->cc; i != 0; i--)
    {
        if(app->controls[i]->visible && is_hovering(app->controls[i], cursor.x, cursor.y))
            return i;
    }

    return -1;
}

public int find_control(gui_t app, string id)
{
    if(!app || !id)
        return -1;

    for(int i = 0; i < app->cc; i++)
    {
        if(str_cmp(app->controls[i]->id, id))
            return i;
    }

    return -1;
}

public bool append_control(gui_t app, control_t c)
{
    if(!app || !c)
        return false;
        
    app->controls[app->cc++] = c;
    app->controls = reallocate(app->controls, sizeof(control_t *) * (app->cc + 1));

    return true;
}

public bool append_element(gui_t app, element_t e)
{
    if(!app || !e)
        return false;

    app->controls[app->cc++] = e->control;
    app->controls = reallocate(app->controls, sizeof(control_t *) * (app->cc + 1));

    app->controls[app->cc++] = e->sub;
    app->controls = reallocate(app->controls, sizeof(control_t *) * (app->cc + 1));

    return true;
}

public fn run_gui(gui_t app, void (*on_paint)())
{
    glfwSetWindowCloseCallback(app->window, handle_close);
    glfwSetMouseButtonCallback(app->window, handle_mouse);
    glfwSetKeyCallback(app->window, handle_key);
    while(!glfwWindowShouldClose(app->window))
    {
        glfwPollEvents();

        if(glfwWindowShouldClose(app->window)) {
            break;
        }

        if(on_paint)
            on_paint(app);
            
        handle_window(app);

        glfwSwapBuffers(app->window);
    }

    close_gui(app);
}

public fn handle_close(gui_window window)
{
    println("Exiting....!");
    __syscall__(0, 0, 0, 0, 0, 0, _SYS_EXIT_GROUP);
}

public fn close_gui(gui_t app)
{
    glfwDestroyWindow(app->window);
    glfwTerminate();
    _pfree(app);
}