#include "../fslgui.h"

public element_t create_textbox(string id, sz_t size, location_t position, rgb_t bg, rgb_t txt_color, int r)
{
    element_t e = allocate(0, sizeof(_element));

    e->control = create_control(fsl_textbox, id, size, position, bg, r);

    if(id)
    {
        int len = _str_len(id);

        char buff[len + 7];
        memzero(buff, len + 7);
        mem_cpy(buff, id, len);
        mem_cpy(buff + len, "_value", 6);
        e->sub = create_control(fsl_text, str_dup(buff), size, (location_t){position.x, position.y}, txt_color, r);
    } else {
        e->sub = create_control(fsl_text, id, size, (location_t){position.x, position.y - 15}, txt_color, r);
    }

    return e;
}

public fn change_color(element_t e, rgb_t color, rgb_t bg)
{
    e->control->background = bg;
    e->sub->background = color;
}

public location_t get_txtbox_position(element_t e)
{
    return (location_t){gui_text_width(e->sub->buffer) + 2, e->control->size.y};
}

public location_t get_text_location(element_t e)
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