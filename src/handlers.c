#include "fslgui.h"

int _PID_ = 0;
double last_tick;
gui_t _APP_ = NULL;
public fn handle_window(gui_t a)
{
    ClearColor(a->background);
    glClear(GL_COLOR_BUFFER_BIT);

    double x, y;
    glfwGetWindowPos(a->window, (ptr)&a->location.x, (ptr)&a->location.y);
    glfwGetCursorPos(a->window, &x, &y);
    u64 xx = (u64)x, yy = (u64)y;

    a->cursor.x = xx; a->cursor.y = yy;

    int found = -1;
    for(int i = 0; a->controls[i] != NULL; i++)
    {        
        if(a->controls[i]->visible && is_hovering(a->controls[i], xx, yy)) {
            a->hovering = a->controls[i];
            if(_APP_->hovering->OnHover) {
                if(_APP_->hovering->OnHover(_APP_, _APP_->hovering)) {
                    continue;
                }
            }

            found = i;
        // }
        } else {
            if(a->controls[i]->visible && a->controls[i]->OnLeave)
            {
                if(a->controls[i]->OnLeave(_APP_, a->controls[i]))
                {
                    continue;
                }
            }
        }

        if(a->controls[i]->type == fsl_text &&a->controls[i]->visible && a->controls[i]->buffer) {
            if(a->controls[i]->hover_color > 0x00100000 && is_hovering(a->controls[i], xx, yy)) {
                gui_draw_text(a->controls[i]->buffer, a->controls[i]->location.x, a->controls[i]->location.y + 16, a->controls[i]->hover_color);
            } else if(a->controls[i]->end_grad > 0x00100000) {
                gui_draw_text_gradient(a->controls[i]->buffer, a->controls[i]->location.x, a->controls[i]->location.y + 16, a->controls[i]->background, a->controls[i]->end_grad);
            }else {
                gui_draw_text(a->controls[i]->buffer, a->controls[i]->location.x, a->controls[i]->location.y + 16, a->controls[i]->background);
            }

            continue;
        }


        if(a->controls[i]->visible) {
            draw_content(a->controls[i], a->controls[i]->background);
        }
    }

    if(found == -1 && (int)x > _APP_->location.x && (int)x < _APP_->location.x + _APP_->size.x && (int)y > _APP_->location.y && (int)y < _APP_->location.y + _APP_->size.y) {
        _APP_->hovering = NULL;
    } else if(found == -1) {
        _APP_->hovering = NULL;
    }

    // _usleep(30000);
}

public fn handle_mouse(gui_window window, int button, int action, int mods)
{
    double x, y;
    glfwGetCursorPos(window, &x, &y);
    u64 xx = (u64)x, yy = (u64)y;

    if(action == GLFW_REPEAT) return;
    if(button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if(action == GLFW_PRESS)
        {
            // if(_APP_->focused)
            //     _APP_->focused->OnLeave(_APP_, _APP_->focused);

            int found = -1;
            for(int i = 0; _APP_->controls[i] != NULL; i++)
            {        
                if(_APP_->controls[i]->visible && is_hovering(_APP_->controls[i], xx, yy)) {
                    _APP_->focused = _APP_->controls[i];
                    found = i;
                    break;
                }
            }

            if(found == -1) {
                _APP_->focused = NULL;
                return;
            }

            if(_APP_->focused) {
                if(_APP_->focused->OnClick)
                    _APP_->focused->OnClick(_APP_->focused);
            } else if((int)x > _APP_->location.x && (int)x < _APP_->location.x + _APP_->size.x && (int)y > _APP_->location.y && (int)y < _APP_->location.y + _APP_->size.y)
            {
                _APP_->focused = NULL;
                println("Hovering over GUI");
            }

            return;
        }

        if(action == GLFW_RELEASE)
        {
            if(_APP_->focused) {
                if(_APP_->focused->OnRelease) {
                    _APP_->focused->OnRelease(_APP_->focused);
                }
            } else if((int)x > _APP_->location.x && (int)x < _APP_->location.x + _APP_->size.x && (int)y > _APP_->location.y && (int)y < _APP_->location.y + _APP_->size.y)
            {
                println("Hovering over GUI");
            }
        }
    }
}

/* Handle On Press For Event Handlers */
public fn handle_key(gui_window window, int key, int scancode, int action, int mods)
{
    if(_APP_->focused == NULL)
        return;

    if(action != GLFW_PRESS)
        return;

    if(!_APP_->focused)
        return;

    if(_APP_->focused->OnKeyPress) {
        _APP_->focused->OnKeyPress(_APP_, _APP_->focused, key, scancode, action, mods);
    }
}