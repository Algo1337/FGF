/* GLFW test w/ FSL, in preparation of fsl-gui-lib */
#include <fslgui.h>

/* Important Controls */
control_t IP_ADDR_TXTBOX = NULL;

static char DICK[200];
int main()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 20);
    init_mem();
    
    gui_t a = init_gui(300, 280, "Samsung App", 0x00171717, "assets/fonts/arial.ttf");
    if(!a)
        return 1;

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


    _APP_ = a;
    run_gui(a);

    close_gui(a);
    return 0;
}