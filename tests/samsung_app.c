// gcc tests/t.c -o t ../libsamsung/lib/samsung.o -lfgf -lfsl -lfsl_glfw -lGL -lm -w $(python3-config --cflags --embed --ldflags) -ggdb && ./t

#include <fsl.h>
#include <samsung.h>
#include <fslgui.h>

GLFWcursor *arrow;
GLFWcursor *hand;
GLFWcursor *text;

map_t COMMANDS = NULL;
control_t status;
samsung_tv tv;

#define CONNECTED_STATUS "Status: Connected"
#define DISCONNECTED_STATUS "Status: Disconnected"
#define RECONNECTING_STATUS "Status: Reconnecting"

public map_t setup_cmds()
{
    map_t cmds = init_map();
    map_append(cmds, "vlu",     "KEY_VOLUP");
    map_append(cmds, "vld",     "KEY_VOLDOWN");
    map_append(cmds, "up",      "KEY_UP");
    map_append(cmds, "down",    "KEY_DOWN");
    map_append(cmds, "left",    "KEY_LEFT");
    map_append(cmds, "right",   "KEY_RIGHT");
    map_append(cmds, "ret",     "KEY_RETURN");
    map_append(cmds, "ok",      "KEY_OK");
    map_append(cmds, "home",    "KEY_HOME");
    map_append(cmds, "mute",    "KEY_VOLMUTE");

    return cmds;
}

/*
*   Textbox 
*/

/* On Hover */
int txtbox_on_hover(gui_t app, control_t c)
{
    glfwSetCursor(app->window, text);
    if(!_APP_->controls[1]->sig) return 0;
    c->sig = true;
    double now = glfwGetTime();
    if(_APP_->controls[1]->sig && now - last_tick >= 1.0)
    {
        last_tick = now;
        _APP_->controls[2]->visible = !_APP_->controls[2]->visible;

        // println(_APP_->controls[2]->visible ? "Cursor Blinker: ON" : "Cursor Blinker: OFF");
    }

    draw_content(_APP_->controls[2], _APP_->controls[0]->background);
    draw_content(c, c->background);
    return 1;
}

/* Leave Hover */
int txtbox_on_leave(gui_t app, control_t c)
{
    if(c->sig) {
        glfwSetCursor(app->window, arrow);
        _APP_->controls[1]->sig = false;
        _APP_->controls[2]->visible = false;
        c->sig = false;
    }

    return 0;
}

/*
*   Text In Textbox
*/
void textfield_on_click(control_t c)
{
    _APP_->controls[1]->sig = true;
}


void connect_on_click(control_t c)
{
    if(!_APP_->controls[1]->buffer)
    {
        println("Enter the TV's IP Address!");
        return;

    }

    recoverable(connect_on_click, c, NULL);
    if(__SEGFAULT__)
    {
        println("FAILED, SEG FAULT CAUGHT");
        return;
    }

    if(str_cmp(_APP_->controls[_APP_->cc - 1]->buffer, "Connect"))
    {
        _printf("[ + ] Attempting to connect to SamsungTV: %s\n", _APP_->controls[_APP_->cc - 1]->buffer);
        memzero(&tv, sizeof(tv));
        AUTO string copy = to_heap(_APP_->controls[1]->buffer, 1024);
        if(samsung_tv_init(&tv, "/home/algo/tv-token.txt", copy) != 0) {
            println("Failed to connect!");
            return;
        }

        mem_cpy(_APP_->controls[_APP_->cc - 1]->buffer, "Disconnect", 10);
        _APP_->controls[_APP_->cc - 1]->location.x -= 10;
        println("[ + ] Connected to TV!");
        // mem_cpy(status->buffer, CONNECTED_STATUS, sizeof(CONNECTED_STATUS));
    } else if(str_cmp(_APP_->controls[_APP_->cc - 1]->buffer, "Disconnect"))
    {
        println("[ + ] Disconnecting from SamsungTV!");
        samsung_tv_close(&tv);
        memzero(_APP_->controls[_APP_->cc - 1]->buffer, 1024);
        mem_cpy(_APP_->controls[_APP_->cc - 1]->buffer, "Connect", 7);
        println("[ + ] Disconnected");
        _APP_->controls[_APP_->cc - 1]->location.x += 10;

        memzero(&tv, sizeof(samsung_tv));
        // mem_cpy(status->buffer, DISCONNECTED_STATUS, sizeof(DISCONNECTED_STATUS));
    } else {
        println("Something went wrong with this button's handler!");
        memzero(&tv, sizeof(tv));
        memzero(_APP_->controls[_APP_->cc - 1]->buffer, 1024);
        mem_cpy(_APP_->controls[_APP_->cc - 1]->buffer, "Connect", 7);
        _APP_->controls[_APP_->cc - 1]->location.x += 10;
        // mem_cpy(_APP_->controls[a->cc - 1] ->buffer, RECONNECTING_STATUS, sizeof(RECONNECTING_STATUS));
    }
}

/* Key Press Used for both text control and textbox control */
void textfield_key_press(gui_t app, control_t c, int key, int scancode, int action, int mods)
{
    if(is_ctrlc_keybind(key)) {
        println("Exiting....!");
        __syscall__(_PID_, 9, 0, 0, 0, 0, _SYS_KILL);
    }

    int len = _str_len(_APP_->controls[1]->buffer);
    switch(key)
    {
        case GLFW_KEY_UP:
            if(mods & GLFW_MOD_CONTROL) {
                samsung_tv_send_key(&tv, "KEY_VOLUP");
                return;
            }

            samsung_tv_send_key(&tv, "KEY_UP");
            return;
        case GLFW_KEY_DOWN:
            if(mods & GLFW_MOD_CONTROL) {
                samsung_tv_send_key(&tv, "KEY_VOLDOWN");
                return;
            }

            samsung_tv_send_key(&tv, "KEY_DOWN");
            return;
        case GLFW_KEY_RIGHT:
            samsung_tv_send_key(&tv, "KEY_RIGHT");
            return;
        case GLFW_KEY_LEFT:
            samsung_tv_send_key(&tv, "KEY_LEFT");
            return;
        case GLFW_KEY_ESCAPE:
            samsung_tv_send_key(&tv, "KEY_RETURN");
            return;
        case GLFW_KEY_ENTER:
            samsung_tv_send_key(&tv, "KEY_OK");
            return;
        case GLFW_KEY_HOME:
            samsung_tv_send_key(&tv, "KEY_HOME");
            return;
        case GLFW_KEY_BACKSPACE:
            if(mods & GLFW_MOD_CONTROL)
            {
                memzero(_APP_->controls[1]->buffer, 1024);
                _APP_->controls[2]->location.x = _APP_->controls[1]->location.x;
                return;
            }

            if(!tv.connected)
            {
                if(len == 0)
                    return;

                _APP_->controls[1]->buffer[len - 1] = '\0';
                _APP_->controls[2]->location.x = gui_text_width(_APP_->controls[1]->buffer) + 20;
                return;
            }
            samsung_tv_send_key(&tv, "KEY_RETURN");
            return;
    }


    if(key == GLFW_KEY_ENTER)
    {
        for(int i = 0; _APP_->controls[1]->buffer[i] != '\0'; i++)
            _APP_->controls[_APP_->cc - 2]->buffer[i] = _APP_->controls[1]->buffer[i];

        return;
    }

    if(is_capital_key_pressed(key))
    {
        _APP_->controls[1]->buffer[len] = key;
    } else if(is_num_symbol_pressed(key))
    {
        _APP_->controls[1]->buffer[len - 1] = key;
    } else if(key == GLFW_KEY_COMMA || key == GLFW_KEY_PERIOD)
    {
        _APP_->controls[1]->buffer[len] = key;
    } else if(is_ascii_key_press(key))
    {
        _APP_->controls[1]->buffer[len] = 97 + (key - 65);
    } else if(is_num_key_pressed(key))
    {
        _APP_->controls[1]->buffer[len] = key;
    } else if(key == GLFW_KEY_SPACE)
    {
        _APP_->controls[1]->buffer[len] = key;
    }
    
    /* Adjust the Custom Cursor For the Textbox */
    _APP_->controls[2]->location.x = gui_text_width(_APP_->controls[1]->buffer) + 20;

    /* Adjust The Text Width Upon Adding Key To Buffer for Event Handlers to work correctly like OnHover */
    _APP_->controls[1]->size.x = gui_text_width(_APP_->controls[1]->buffer);
}

char BUFFER[1024];
int main()
{
    last_tick = glfwGetTime();
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 10);
    init_mem();

    COMMANDS = setup_cmds();
    _PID_ = __syscall__(0, 0, 0, 0, 0, 0, _SYS_GETPID);
    gui_t a = init_gui(300, 120, "Samsung App", 0x00000000, "/home/algo/Desktop/Projects/FGF/assets/fonts/arial.ttf");

    toggle_window_front();
    arrow = set_cursor(GLFW_ARROW_CURSOR);
    hand = set_cursor(GLFW_HAND_CURSOR);
    text  = set_cursor(GLFW_IBEAM_CURSOR);

    element_t txtbox = create_textbox("testing", (sz_t){a->size.x - 20, 30}, (location_t){10, 20}, 0x002b2b2b, 0x00FFFFFF, 8);
    append_element(a, txtbox);

    memcpy(BUFFER, "IP Address", 10);
    a->controls[1]->buffer = BUFFER;

    set_text_sz(txtbox, get_cursor_position(txtbox));
    a->controls[1]->location = get_default_text_location(txtbox);
    
    /* Setup a fake cursor to use upon textboxes */
    append_control(a, create_control(
        fsl_box, "cursor", (sz_t){2, 23}, 
        (location_t){a->controls[1]->location.x + a->controls[1]->size.x + 1, a->controls[1]->location.y - 4},
        0x00FFFFFF, 0
    ));
    a->controls[a->cc - 1]->visible = false;

    set_text_mouse_handlers(txtbox, textfield_on_click, NULL);
    set_txtbox_mouse_handlers(txtbox, textfield_on_click, NULL);

    /* Textbox OnHover & OnLeave */
    set_txtbox_hover_handlers(txtbox, txtbox_on_hover, txtbox_on_leave);
    /* Text OnClick */
    set_text_mouse_handlers(txtbox, textfield_on_click, NULL);
    /* Text Key Press */
    set_text_key_handlers(txtbox, textfield_key_press, NULL);
    a->controls[0]->OnKeyPress = textfield_key_press;

    // append_control(a, &controls[0]);
    /* Connect Button */
    append_control(a, create_control(fsl_box, "connect_btn", (sz_t){a->controls[0]->size.x - 50, a->controls[0]->size.y + 5}, (location_t){a->controls[0]->location.x + 20, a->controls[0]->location.y + a->controls[0]->size.y + 20}, 0x002b2b2b, 8));
    a->controls[a->cc - 1]->hover_color = 0x00505050;
    
    append_control(a, create_control(fsl_text, "connect_label", (sz_t){0}, (location_t){110, a->controls[a->cc - 1]->location.y + 10}, 0x00FFFFFF, 0));
    a->controls[a->cc - 1]->buffer = str_dup("Connect");

    a->controls[a->cc - 2]->OnClick = connect_on_click;

    // control_t title = create_control(fsl_text, "title", (sz_t){0, 0}, (location_t){40, 15}, 0x00FFFFFF, 0);
    // title->buffer = "Samsung TV Controller";
    // title->end_grad = 0x00EF6810;
    // append_control(a, title);

    // status = create_control(fsl_text, "ststus", (sz_t){0, 0}, (location_t){100, 150}, 0x00FFFFFF, 0);
    // status->buffer = "Status: N/A";
    // append_control(a, status);


    _APP_ = a;
    run_gui(a, NULL);

    return 0;
}
