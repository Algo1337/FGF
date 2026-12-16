#include "../fslgui.h"

public fn element_Destruct(element_t b)
{
    if(!b)
        return;

    if(b->sub)
        control_destruct(b->sub);
    
    if(b->control)
        control_destruct(b->control);

    _pfree(b);
}