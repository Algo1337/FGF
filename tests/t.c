#include <fsl.h>
#include <fslgui.h>

typedef _pos Location;

Location Cursor;
Location Window;

GLFWcursor *arrow;
GLFWcursor *hand;
GLFWcursor *text;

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

        println(_APP_->controls[2]->visible ? "Cursor Blinker: ON" : "Cursor Blinker: OFF");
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
    println("Textbox Clicked");
    _APP_->controls[1]->sig = true;
}

int CURSOR_POS = 0;

/* Key Press Used for both text control and textbox control */
void textfield_key_press(gui_t app, control_t c, int key, int scancode, int action, int mods)
{
    if(is_ctrlc_keybind(key)) {
        println("Exiting....!");
        __syscall__(_PID_, 9, 0, 0, 0, 0, _SYS_KILL);
    }

    int len = _str_len(_APP_->controls[1]->buffer);
    if(key == GLFW_KEY_BACKSPACE)
    {
        if(len == 0) {
            println("HERE");
            return;
        }
        _APP_->controls[1]->buffer[len - 1] = '\0';
        _APP_->controls[2]->location.x = gui_text_width(_APP_->controls[1]->buffer) + 20;
        return;
    }

    if(key == GLFW_KEY_ENTER)
    {
        // Process Data
        // println("HERE");
        for(int i = 0; _APP_->controls[1]->buffer[i] != '\0'; i++)
            _APP_->controls[_APP_->cc - 2]->buffer[i] = _APP_->controls[1]->buffer[i];

        return;
    }

    if(key == GLFW_KEY_LEFT)
    {
        char n[CURSOR_POS + 1];
        memzero(n, CURSOR_POS + 1);
        mem_cpy(n, _APP_->controls[1]->buffer, CURSOR_POS);

        _APP_->controls[2]->location.x = gui_text_width(n) + 20;
        if(CURSOR_POS != 0) CURSOR_POS--;
        return;
    }

    if(key == GLFW_KEY_RIGHT)
    {
        char n[CURSOR_POS + 1];
        memzero(n, CURSOR_POS + 1);
        mem_cpy(n, _APP_->controls[1]->buffer, CURSOR_POS);

        _APP_->controls[2]->location.x = gui_text_width(n) + 20;
        
        if(CURSOR_POS != len) CURSOR_POS++;
        return;
    }

    if(is_capital_key_pressed(key))
    {
        _APP_->controls[1]->buffer[len] = key;
        print("Capital Character Key Pressed: "), printc(key), println(NULL);
    } else if(is_num_symbol_pressed(key))
    {
        // _APP_->controls[pos + 1]->buffer[len - 1] = 97 + (key - 65);
        print("Symbol Key Pressed: "), printc(key), println(NULL);
    } else if(is_ascii_key_press(key))
    {
        _APP_->controls[1]->buffer[len] = 97 + (key - 65);
        print("Character Key Pressed: "), printc(97 + (key - 65)), println(NULL);
    } else if(is_num_key_pressed(key))
    {
        _APP_->controls[1]->buffer[len] = key;
        print("Number Key Pressed: "), printc(key), println(NULL);
    } else if(key == GLFW_KEY_SPACE)
    {
        _APP_->controls[1]->buffer[len] = key;
        println("Space Key Pressed");
    }
    
    /* Adjust the Custom Cursor For the Textbox */
    _APP_->controls[2]->location.x = gui_text_width(_APP_->controls[1]->buffer) + 20;

    /* Adjust The Text Width Upon Adding Key To Buffer for Event Handlers to work correctly like OnHover */
    _APP_->controls[1]->size.x = gui_text_width(_APP_->controls[1]->buffer);
    CURSOR_POS++;
}

void _test() { println("Triggered"); }
int _on_hover(gui_t app, control_t c) { c->sig = true; glfwSetCursor(_APP_->window, hand); return 0; }
int _on_leave(gui_t app, control_t c)
{
    if(c->sig)
    {
        glfwSetCursor(_APP_->window, NULL);
        c->sig = false;
    } 
    
    return 0;
}

_control controls[] = {
    {fsl_box, "test_box", (sz_t){100, 10}, (location_t){100, 10}, 0x00FFFFFF, 3, true, 0x00FFFFFF, 0, false, 0, 0, NULL, 0, _test, 0, _on_hover, _on_leave, 0, 0},
    0
};

char BUFFER[1024];
int main()
{
    last_tick = glfwGetTime();
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 10);
    init_mem();

    _PID_ = __syscall__(0, 0, 0, 0, 0, 0, _SYS_GETPID);
    gui_t a = init_gui(300, 150, "Textbox Test", 0x00000000, "assets/fonts/arial.ttf");

    arrow = set_cursor(GLFW_ARROW_CURSOR);
    hand = set_cursor(GLFW_HAND_CURSOR);
    text  = set_cursor(GLFW_IBEAM_CURSOR);

    element_t txtbox = create_textbox("testing", (sz_t){a->size.x - 20, 30}, (location_t){10, 50}, 0x002b2b2b, 0x00FF0000, 8);
    append_element(a, txtbox);

    memcpy(BUFFER, "Text box", 8);
    CURSOR_POS = 8;
    a->controls[1]->buffer = BUFFER;

    set_text_gradient(txtbox, -1, 0x00EF6810);
    set_text_sz(txtbox, get_cursor_position(txtbox));
    a->controls[1]->location = get_default_text_location(txtbox);
    
    /* Setup a fake cursor to use upon textboxes*/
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

    append_control(a, &controls[0]);

    _APP_ = a;
    run_gui(a, NULL);
    close_gui(a);

    return 0;
}
