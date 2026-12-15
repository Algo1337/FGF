#include <fsl.h>
#include <fslgui.h>

typedef struct { int x, y } _info;
typedef _info Location;

Location Cursor;
Location Window;

GLFWcursor *arrow;
GLFWcursor *hand;
GLFWcursor *text;

gui_t _APP_ = NULL;

int ppid = 0;
u64 TICKS = 0;
double last_tick;
public fn handle_window(gui_t a)
{
    ClearColor(a->background);
    glClear(GL_COLOR_BUFFER_BIT);

    double x, y;
    glfwGetWindowPos(a->window, a->location.x, a->location.y);
    glfwGetCursorPos(a->window, &x, &y);
    u64 xx = (u64)x, yy = (u64)y;

    int found = -1;
    for(int i = 0; a->controls[i] != NULL; i++)
    {        
        if(is_hovering(a->controls[i], xx, yy)) {
            a->focused = a->controls[i];
            if(_APP_->focused->OnHover) {
                if(_APP_->focused->OnHover(_APP_, _APP_->focused)) {
                    println("SKIPPING");
                    continue;
                }
            }

            found = i;
        } else {
            if(a->controls[i]->OnLeave)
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
        _APP_->hovering = true;
        _APP_->focused = NULL;
    } else if(found == -1) {
        _APP_->hovering = false;
        _APP_->focused = NULL;
    }

    // _usleep(30000);
}

void handle_mouse(gui_window window, int button, int action, int mods)
{
    double x, y;
    glfwGetCursorPos(window, &x, &y);

    if(button == GLFW_MOUSE_BUTTON_LEFT)
    {
        if(action == GLFW_PRESS)
        {
            if(_APP_->focused) {
                _printf("Clicked On: %s\n", _APP_->focused->id);

                if(_APP_->focused->OnClick)
                    _APP_->focused->OnClick(_APP_->focused);
            } else if((int)x > _APP_->location.x && (int)x < _APP_->location.x + _APP_->size.x && (int)y > _APP_->location.y && (int)y < _APP_->location.y + _APP_->size.y)
            {
                println("Hovering over GUI");
            }
        }

        if(action == GLFW_RELEASE)
        {
            if(_APP_->focused) {
                _printf("Released On: %s\n", _APP_->focused->id);
                if(_APP_->focused->OnClick)
                    _APP_->focused->OnClick(_APP_->focused);
            } else if((int)x > _APP_->location.x && (int)x < _APP_->location.x + _APP_->size.x && (int)y > _APP_->location.y && (int)y < _APP_->location.y + _APP_->size.y)
            {
                println("Hovering over GUI");
            }
        }
    }
}

#define is_ctrlc_keybind(key) \
    key == GLFW_KEY_C && (mods & GLFW_MOD_CONTROL)

/* Check if a capital character has been pressed */
#define is_capital_key_pressed(key) \
    key >= GLFW_KEY_A && key <= GLFW_KEY_Z && (mods & GLFW_MOD_SHIFT)

#define is_num_symbol_pressed(key) \
    key >= GLFW_KEY_0 && key <= GLFW_KEY_9 && (mods & GLFW_MOD_SHIFT)

#define is_ascii_key_press(key) \
    key >= GLFW_KEY_A && key <= GLFW_KEY_Z

#define is_num_key_pressed(key) \
    key >= GLFW_KEY_0 && key <= GLFW_KEY_9

public fn handle_key(gui_window window, int key, int scancode, int action, int mods)
{
    if(_APP_->focused == NULL)
        return;

    if(_APP_->focused->type != fsl_textbox)
        return;

    if(is_ctrlc_keybind(key)) {
        println("Exiting....!");
        __syscall__(ppid, 9, 0, 0, 0, 0, _SYS_KILL);
    }

    if(action != GLFW_PRESS)
        return;

    int pos = find_control(_APP_, _APP_->focused->id);
    if(!_APP_->controls[pos + 1]->buffer)
        return;

    int len = _str_len(_APP_->controls[pos + 1]->buffer);
    if(key == GLFW_KEY_BACKSPACE)
    {
        _APP_->controls[pos + 1]->buffer[len - 1] = '\0';
        _APP_->controls[pos + 2]->location.x = gui_text_width(_APP_->controls[pos + 1]->buffer) + 20;
        return;
    }

    if(is_capital_key_pressed(key))
    {
        _APP_->controls[pos + 1]->buffer[len] = key;
        print("Capital Character Key Pressed: "), printc(key), println(NULL);
    } else if(is_num_symbol_pressed(key))
    {
        // _APP_->controls[pos + 1]->buffer[len - 1] = 97 + (key - 65);
        print("Symbol Key Pressed: "), printc(key), println(NULL);
    } else if(is_ascii_key_press(key))
    {
        _APP_->controls[pos + 1]->buffer[len] = 97 + (key - 65);
        print("Character Key Pressed: "), printc(97 + (key - 65)), println(NULL);
    } else if(is_num_key_pressed(key))
    {
        _APP_->controls[pos + 1]->buffer[len] = key;
        print("Number Key Pressed: "), printc(key), println(NULL);
    } else if(key == GLFW_KEY_SPACE)
    {
        _APP_->controls[pos + 1]->buffer[len] = key;
        println("Space Key Pressed");
    }
    
    _APP_->controls[pos + 2]->location.x = gui_text_width(_APP_->controls[pos + 1]->buffer) + 20;
}

/* On Hover */
int cursor_on_hover(gui_t app, control_t c)
{
    _printf(">> Hovering %s -> %s\n", c->id, _APP_->controls[2]->id);
    double now = glfwGetTime();
    if(now - last_tick >= 1.0)
    {
        println("CursorHover");
        last_tick = now;
        _APP_->controls[2]->visible = !_APP_->controls[2]->visible;

        println(_APP_->controls[2]->visible ? "ON" : "OFF");
    }

    draw_content(_APP_->controls[2],
        _APP_->controls[2]->visible ? _APP_->controls[2]->background : _APP_->controls[0]->background
    );

    draw_content(c, c->background);
    return 1;
}

/* Leave Hover */
int cursor_on_leave(gui_t app, control_t c)
{
    draw_content(c, c->background);
    return 1;
}

/* 
    * OnHover Example *

void Button_OnHover(gui_t app, control_t c)
{
    // adjust component or buffer etc
    draw_content(c, c->background); // Draw Content
    return 1;
}

void Button_OnLeave(gui_t app, control_t c)
{
    draw_content(c, c->background); // Draw Content
    return 1;
}

    * OnClick Example *
void Button_OnClick(gui_t app, control_t c)
{
    // adjust component or buffer etc
    draw_content(c, c->background); //  // Draw Content
    return 1;
}

void Button_OnRelease(gui_t app, control_t c)
{
    draw_content(c, c->background); // Draw Content
    return 1;
}
*/
int main()
{
    last_tick = glfwGetTime();
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 10);
    init_mem();

    ppid = __syscall__(0, 0, 0, 0, 0, 0, _SYS_GETPID);
    gui_t a = init_gui(300, 100, "Textbox Test", 0x00000000, "assets/fonts/arial.ttf");

    arrow = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
    hand = glfwCreateStandardCursor(GLFW_HAND_CURSOR);
    text  = glfwCreateStandardCursor(GLFW_IBEAM_CURSOR);

    append_control(a, create_control(fsl_textbox, "text_box", (sz_t){a->size.x - 20, 30}, (location_t){10, 50}, 0x00171717, 0));
    append_control(a, create_control(
        fsl_text, "text_field", (sz_t){145, 30}, 
        (location_t){20, a->controls[0]->location.y + 6}, 0x00FF0000, 0
    ));
    a->controls[1]->buffer = str_dup("APPLICATION");
    a->controls[1]->end_grad = 0x00EF6810;
    
    append_control(a, create_control(
        fsl_box, "cursor", (sz_t){2, 23}, 
        (location_t){a->controls[1]->location.x + a->controls[1]->size.x + 1, a->controls[1]->location.y - 4},
        0x00FFFFFF, 0
    ));

    a->controls[0]->OnHover = cursor_on_hover;
    a->controls[0]->OnLeave = cursor_on_leave;
    _APP_ = a;
    glfwSetMouseButtonCallback(a->window, handle_mouse);
    glfwSetKeyCallback(a->window, handle_key);
    run_gui(a, handle_window);
    close_gui(a);

    return 0;
}
