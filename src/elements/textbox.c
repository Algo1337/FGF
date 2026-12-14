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
        e->sub = create_control(fsl_text, buff, size, (location_t){position.x, position.y}, bg, r);
    } else {
        e->sub = create_control(fsl_text, id, size, (location_t){position.x, position.y - 15}, bg, r);
    }
    return e;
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

public fn btn_destruct(element_t b)
{
    if(!b)
        return;

    if(b->sub)
        control_destruct(b->sub);
    
    if(b->control)
        control_destruct(b->control);

    _pfree(b);
}