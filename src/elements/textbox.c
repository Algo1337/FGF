#include "../fslgui.h"

public element_t create_textbox(string id, sz_t size, location_t position, rgb_t bg, rgb_t txt_color, int r)
{
    if(!id)
        return NULL;
        
    element_t e = allocate(0, sizeof(_element));
    e->control = create_control(fsl_textbox, id, size, position, bg, r);

    if(size.x < 10 || size.y < 10)
        return NULL;

    if(id)
    {
        int len = _str_len(id);

        char buff[len + 7];
        memzero(buff, len + 7);
        mem_cpy(buff, id, len);
        mem_cpy(buff + len, "_value", 6);
        e->sub = create_control(fsl_text, str_dup(buff), size, (location_t){position.x, position.y}, txt_color, 0);
    } else {
        e->sub = create_control(fsl_text, id, size, (location_t){position.x, position.y - 15}, txt_color, 0);
    }

    return e;
}

/* Key Press Used for both text control and textbox control */
// void textfield_key_press(gui_t app, control_t c, int key, int scancode, int action, int mods)
// {
//     if(is_ctrlc_keybind(key)) {
//         println("Exiting....!");
//         __syscall__(_PID_, 9, 0, 0, 0, 0, _SYS_KILL);
//     }

//     int len = _str_len(_APP_->controls[1]->buffer);
//     if(key == GLFW_KEY_BACKSPACE)
//     {
//         if(len == 0)
//             return;

//         _APP_->controls[1]->buffer[len - 1] = '\0';
//         _APP_->controls[2]->location.x = gui_text_width(_APP_->controls[1]->buffer) + 20;
//         return;
//     }


//     if(key == GLFW_KEY_ENTER)
//     {
//         for(int i = 0; _APP_->controls[1]->buffer[i] != '\0'; i++)
//             _APP_->controls[_APP_->cc - 2]->buffer[i] = _APP_->controls[1]->buffer[i];

//         return;
//     }

//     if(is_capital_key_pressed(key))
//     {
//         _APP_->controls[1]->buffer[len] = key;
//     } else if(is_num_symbol_pressed(key))
//     {
//         _APP_->controls[1]->buffer[len - 1] = key;
//     } else if(key == GLFW_KEY_COMMA || key == GLFW_KEY_PERIOD)
//     {
//         _APP_->controls[1]->buffer[len] = key;
//     } else if(is_ascii_key_press(key))
//     {
//         _APP_->controls[1]->buffer[len] = 97 + (key - 65);
//     } else if(is_num_key_pressed(key))
//     {
//         _APP_->controls[1]->buffer[len] = key;
//     } else if(key == GLFW_KEY_SPACE)
//     {
//         _APP_->controls[1]->buffer[len] = key;
//     }
    
//     /* Adjust the Custom Cursor For the Textbox */
//     _APP_->controls[2]->location.x = gui_text_width(_APP_->controls[1]->buffer) + 20;

//     /* Adjust The Text Width Upon Adding Key To Buffer for Event Handlers to work correctly like OnHover */
//     _APP_->controls[1]->size.x = gui_text_width(_APP_->controls[1]->buffer);
// }

/* Textbox background */
public bool set_txtbox_hover_handlers(element_t e, int (*on_hover)(), int (*on_leave)())
{
    if(!e)
        return false;

    e->control->OnHover = on_hover;
    e->control->OnLeave = on_leave;
    return true;
}


public bool set_txtbox_mouse_handlers(element_t e, void (*on_click)(), void (*on_release)())
{
    if(!e)
        return false;

    e->control->OnClick = on_click;
    e->control->OnRelease = on_release;
    return true;
}

public bool set_txtbox_key_handlers(element_t e, void (*on_key_press)(), void (*on_key_release)())
{
    if(!e)
        return false;

    e->control->OnKeyPress = on_key_press;
    e->control->OnKeyRelease = on_key_release;
    return true;
}

/* Text field of text box */
public bool set_text_hover_handlers(element_t e, int (*on_hover)(), int (*on_leave)())
{
    if(!e)
        return false;

    e->sub->OnHover = on_hover;
    e->sub->OnLeave = on_leave;
    return true;
}

public bool set_text_mouse_handlers(element_t e, void (*on_click)(), void (*on_release)())
{
    if(!e)
        return false;

    e->sub->OnClick = on_click;
    e->sub->OnRelease = on_release;
    return true;
}

public bool set_text_key_handlers(element_t e, void (*on_key_press)(), void (*on_key_release)())
{
    if(!e)
        return false;

    e->sub->OnKeyPress = on_key_press;
    e->sub->OnKeyRelease = on_key_release;
    return true;
}

public fn set_text_sz(element_t e, sz_t size)
{
    if(!e)
        return;

    if(!size.x || !size.y)
        return;

    e->sub->size.x = size.x == -1 ? e->sub->size.x : size.x;
    e->sub->size.y = size.y == -1 ? e->sub->size.y : size.y;
}

public fn change_color(element_t e, rgb_t color, rgb_t bg)
{
    if(color != -1)
        e->sub->background = color;

    if(bg != -1)
        e->control->background = bg;
}

public bool set_text_gradient(element_t e, rgb_t start, rgb_t end)
{
    if(!e)
        return false;

    if(start != -1)
        e->sub->background = start;

    if(end != -1)
        e->sub->end_grad = end;

    return true;
}

/* 
    This returns the position after the text for cursor 
    Make a Cursor for this, Example size ofr cursor; 2:23 
*/
public location_t get_cursor_position(element_t e)
{
    return (location_t){gui_text_width(e->sub->buffer) + 2, e->control->size.y};
}

public location_t get_default_text_location(element_t e)
{
    return (location_t){20, e->control->location.y + 6};
}

/* Click Default Behavior */
public fn click_default_behavior()
{

}

public bool change_txtbox_field(element_t b, string q)
{
    if(!b || !q)
        return false;

    if(b->sub->buffer)
        _pfree(b->sub->buffer);

    b->sub->buffer = str_dup(q);
    return true;
}