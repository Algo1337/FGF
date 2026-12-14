/* GLFW test w/ FSL, in preparation of fsl-gui-lib */
#include "src/fslgui.h"

// GUI Lib Above

gui_t _APP_ = NULL;
int TICKS = 0;

/* Important Controls */
control_t IP_ADDR_TXTBOX = NULL;
GLFWcursor *arrow;
GLFWcursor *hand;
GLFWcursor *text;

void update_window(gui_t app)
{
    ClearColor(_APP_->background);
    glClear(GL_COLOR_BUFFER_BIT);

    double x, y;
    glfwGetCursorPos(_APP_->window, &x, &y);
    glfwGetWindowPos(_APP_->window, _APP_->location.x, _APP_->location.y);
    u64 xx = (u64)x, yy = (u64)y;

    int found = -1;
    for(int i = 0; _APP_->controls[i] != NULL; i++)
    {
        if(is_hovering(_APP_->controls[i], xx, yy)) {
            _APP_->focused = _APP_->controls[i];
            if(_APP_->focused->OnHover)
                _APP_->focused->OnHover(_APP_->focused);
                
            found = i;
        }

        if((_APP_->controls[i]->type == fsl_box || _APP_->controls[i]->type == fsl_textbox) &&_APP_->controls[i]->visible) {
            if(_APP_->controls[i]->hover_color && is_hovering(_APP_->controls[i], xx, yy)) {
                draw_content(_APP_->controls[i], _APP_->controls[i]->hover_color);
            } else {
                draw_content(_APP_->controls[i], _APP_->controls[i]->background);
            }
        }

        if(_APP_->controls[i]->type == fsl_text &&_APP_->controls[i]->visible && _APP_->controls[i]->buffer)
            if(_APP_->controls[i]->hover_color > 0x00100000 && is_hovering(_APP_->controls[i], xx, yy)) {
                gui_draw_text(_APP_->controls[i]->buffer, _APP_->controls[i]->location.x, _APP_->controls[i]->location.y + 16, _APP_->controls[i]->hover_color);
            } else if(_APP_->controls[i]->end_grad > 0x00100000) {
                gui_draw_text_gradient(_APP_->controls[i]->buffer, _APP_->controls[i]->location.x, _APP_->controls[i]->location.y + 16, _APP_->controls[i]->background, _APP_->controls[i]->end_grad);
            }else {
                gui_draw_text(_APP_->controls[i]->buffer, _APP_->controls[i]->location.x, _APP_->controls[i]->location.y + 16, _APP_->controls[i]->background);
            }
    }

    if(found == -1 && (int)x > _APP_->location.x && (int)x < _APP_->location.x + _APP_->size.x && (int)y > _APP_->location.y && (int)y < _APP_->location.y + _APP_->size.y) {
        _APP_->hovering = true;
    } else if(found == -1) {
        _APP_->hovering = false;
        _APP_->focused = NULL;
    }

    TICKS++;
}

void handle_key(gui_window window, int button, int action, int mods)
{
    double x, y;
    glfwGetCursorPos(window, &x, &y);

    if(button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if(action == GLFW_PRESS)
        {
            if(_APP_->focused) {
                _printf("Clicked On: %s\n", _APP_->focused->id);
                if(str_cmp(_APP_->focused->id, "connect_btn")) {
                    if(_APP_->focused->sig)
                    {
                        _APP_->focused->sig = 0;
                        memzero(_APP_->controls[_APP_->cc - 3]->buffer + 8, 17);
                        mem_cpy(_APP_->controls[_APP_->cc - 3]->buffer + 8, "Off", 3);
                    } else {
                        _APP_->focused->sig = 1;
                        memzero(_APP_->controls[_APP_->cc - 3]->buffer + 8, 17);
                        mem_cpy(_APP_->controls[_APP_->cc - 3]->buffer + 8, "On", 2);
                    }
                }
            } else if((int)x > _APP_->location.x && (int)x < _APP_->location.x + _APP_->size.x && (int)y > _APP_->location.y && (int)y < _APP_->location.y + _APP_->size.y)
            {
                println("Hovering over GUI");
            }
        }

        if(action == GLFW_RELEASE)
        {
            if(_APP_->focused) {
                _printf("Released On: %s\n", _APP_->focused->id);
            }
        }
    }
}

static char DICK[200];
int main()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 20);
    init_mem();
    
    gui_t a = init_gui(300, 280, "Samsung App", 0x00171717, "assets/fonts/arial.ttf");
    if(!a)
        return 1;

    arrow = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
    hand = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
    text  = glfwCreateStandardCursor(GLFW_IBEAM_CURSOR);

    /* TV Control */
    append_control(a, create_control(fsl_text, "title", (sz_t){0}, (location_t){105, 15}, 0x00FFFFFF, 0));
    a->controls[0]->buffer = str_dup("TV Control");

    /* IP Address Textbox */
    append_control(a, create_control(fsl_box, "ip_addr_txtbox", (sz_t){a->size.x - 20, 30}, (location_t){10, 50}, 0x00171717, 0));
    append_control(a, create_control(fsl_text, "ip_addr_txt_field", (sz_t){0}, (location_t){20, a->controls[1]->location.y + 8}, 0x00FFFFFF, 0));
    a->controls[2]->buffer = str_dup("IP Address");

    /* Textbox Borders */
    append_control(a, create_control(fsl_box, "ip_addr_top_border", (sz_t){a->controls[1]->size.x, 5}, (location_t){a->controls[1]->location.x, a->controls[1]->location.y}, 0x00505050, 3));
    append_control(a, create_control(fsl_box, "ip_addr_left_border", (sz_t){5, a->controls[1]->size.y}, (location_t){a->controls[1]->location.x, a->controls[1]->location.y}, 0x00505050, 3));
    append_control(a, create_control(fsl_box, "ip_addr_right_border", (sz_t){5, a->controls[1]->size.y}, (location_t){a->controls[1]->location.x + a->controls[1]->size.x - 5, a->controls[1]->location.y}, 0x00505050, 3));
    append_control(a, create_control(fsl_box, "ip_addr_bottom_border", (sz_t){a->controls[1]->size.x, 5}, (location_t){a->controls[1]->location.x, a->controls[1]->location.y + a->controls[1]->size.y - 2}, 0x00505050, 3));

    /* Connect Button */
    append_control(a, create_control(fsl_box, "connect_btn", (sz_t){a->controls[1]->size.x - 50, a->controls[1]->size.y + 5}, (location_t){a->controls[1]->location.x + 20, a->controls[1]->location.y + a->controls[1]->size.y + 20}, 0x00242424, 8));
    a->controls[a->cc - 1]->hover_color = 0x00505050;
    append_control(a, create_control(fsl_text, "connect_label", (sz_t){0}, (location_t){110, a->controls[7]->location.y + 10}, 0x00FFFFFF, 0));
    a->controls[a->cc - 1]->buffer = str_dup("Connect");

    append_control(a, create_control(fsl_text, "status_label", (sz_t){0}, (location_t){100, a->controls[8]->location.y + 40}, 0x00FFFFFF, 0));
    a->controls[a->cc - 1]->buffer = allocate(0, 25);
    mem_cpy(a->controls[a->cc - 1]->buffer, "Status: Off", 11);

    IP_ADDR_TXTBOX = a->controls[1];

    append_element(a, create_textbox("dick", (sz_t){a->size.x - 30, 50}, (location_t){15, a->size.y - 60}, 0x00000000, 0x00FF0000, 7));
    a->controls[a->cc - 1]->buffer = "TEST BUTTON";
    a->controls[a->cc - 1]->location.y += 15;

    int CENTER = (a->size.x / 2);
    a->controls[a->cc - 1]->location.x += (a->controls[a->cc - 1]->size.x / 2);
    a->controls[a->cc - 1]->location.x -= _str_len(a->controls[a->cc - 1]->buffer) * 6;
    a->controls[a->cc - 1]->background = 0x00FF0000;
    a->controls[a->cc - 1]->hover_color = 0x00FFFFFF;
    a->controls[a->cc - 1]->end_grad = 0x00FFFFFF;
    a->controls[a->cc - 1]->size.x = 200;
    a->controls[a->cc - 1]->size.y = 25;

    glfwSetMouseButtonCallback(a->window, handle_key);

    _APP_ = a;
    run_gui(a, update_window);

    close_gui(a);
    return 0;
}