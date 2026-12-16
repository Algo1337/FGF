#include "fslgui.h"

control_t create_control(ctrl_t typ, string id, sz_t size, location_t position, rgb_t bg, int r)
{
    return to_heap(&(_control){
        .type = typ,
        .id = str_dup(id),
        .location = position,
        .size = size,
        .background = bg,
        .color = bg,
        .hover_color = 0,
        .sig = 0,
        .buffer = allocate(0, 1024),
        .radius = r,
        .visible = true,
        .hover_color = 0,
        .OnPaint = 0,
        .OnClick = 0,
        .OnRelease = 0,
        .OnHover = 0,
        .OnLeave = 0,
        .OnKeyPress = 0,
        .OnKeyRelease = 0
    }, sizeof(_control));
}

public fn draw_content(control_t b, rgb_t color)
{
    glColor3ub(
        (color >> 16) & 0xFF,
        (color >>  8) & 0xFF,
        color & 0xFF
    );

    int x = b->location.x;
    int y = b->location.y;
    if(b->radius > 0)
    {
        if(b->radius > b->size.x / 2) b->radius = b->size.x / 2;
        if(b->radius > b->size.y / 2) b->radius = b->size.y / 2;

        const int segments = 12;

        float cx[] = { x+b->size.x-b->radius, x+b->size.x-b->radius, x+b->radius,   x+b->radius };
        float cy[] = { y+b->radius,   y+b->size.y-b->radius, y+b->size.y-b->radius, y+b->radius };
        float start[] = { -90, 0, 90, 180 };

        for(int corner = 0; corner < 4; corner++)
        {
            glBegin(GL_TRIANGLE_FAN);

                glVertex2f(cx[corner], cy[corner]);

                for(int i = 0; i <= segments; i++)
                {
                    float angle = (start[corner] + (90.0f * i / segments))
                                  * 3.14159265f / 180.0f;

                    glVertex2f(
                        cx[corner] + cosf(angle) * b->radius,
                        cy[corner] + sinf(angle) * b->radius
                    );
                }

            glEnd();
        }

        glBegin(GL_QUADS);
            glVertex2i(x+b->radius, y);
            glVertex2i(x+b->size.x-b->radius, y);
            glVertex2i(x+b->size.x-b->radius, y+b->size.y);
            glVertex2i(x+b->radius, y+b->size.y);

            glVertex2i(x, y+b->radius);
            glVertex2i(x+b->size.x, y+b->radius);
            glVertex2i(x+b->size.x, y+b->size.y-b->radius);
            glVertex2i(x, y+b->size.y-b->radius);
        glEnd();
    } else {
        glBegin(GL_QUADS);
            glVertex2i(b->location.x, b->location.y);
            glVertex2i(b->location.x + b->size.x, b->location.y);
            glVertex2i(b->location.x + b->size.x, b->location.y + b->size.y);
            glVertex2i(b->location.x, b->location.y + b->size.y);
        glEnd();
    }
}

public bool is_hovering(control_t b, int x, int y)
{ return x > b->location.x && x < b->location.x + b->size.x && y > b->location.y && y < b->location.y + b->size.y; }

public fn control_destruct(control_t c)
{
    if(!c)
        return;

    if(c->id)
        _pfree(c->id);

    if(c->buffer)
        _pfree(c->buffer);

    _pfree(c);
}