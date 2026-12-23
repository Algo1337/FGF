#include "../fslgui.h"

public element_t create_label(string id, sz_t sz, location_t location, rgb_t bg, rgb_t color, int r)
{
    if(id)
    {
        int len = _str_len(id);
        char BUFF[len + 7];

        mem_cpy(BUFF, id, len);
        mem_cpy(BUFF + len, "_value", 6);

        return to_heap(
            &(_element){
                .control = create_control(
                    fsl_box, id, sz, location, bg, r
                ),
                .sub = create_control(
                    fsl_text, BUFF, (sz_t){0, 0}, (location_t){location.x, location.y - 15}, color, 0
                )
            }, 
            sizeof(_element)
        );
    }

    return to_heap(
        &(_element){
            .control = create_control(
                fsl_box, id, sz, location, bg, r
            ),
            .sub = create_control(
                fsl_text, "_value", (sz_t){0, 0}, (location_t){location.x, location.y - 15}, color, 0
            )
        }, 
        sizeof(_element)
    );
}