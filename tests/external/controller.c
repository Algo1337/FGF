// gcc controller.c -o t libsamsung/lib/samsung.o -lfgf -lfsl -lfsl_glfw -lGL -lm -w $(python3-config --cflags --embed --ldflags) -ggdb && ./t
#include <fsl.h>
#include <fslgui.h>
#include <samsung.h>

int main()
{
    uninit_mem();
    set_heap_sz(_HEAP_PAGE_ * 10);
    init_mem();

    _enable_sig_handler(NULL);
    _PID_ = __syscall__(0, 0, 0, 0, 0, 0, _SYS_GETPID);
    lib_t lib = open_lib("element", "element.fsl");
    if(!lib) {
        println("Failed, Attemping again!");
        return;
    }

    control_t fnc = (lib->mmap + 0x00002000);
    gui_t a = init_gui(fnc->size.x, fnc->size.y, "TEST APP", fnc->background, "/home/algo/Desktop/Projects/FGF/assets/fonts/arial.ttf");

    toggle_window_front();
    for(int i = 0; i < 4; i++)
    {
        if(i != 0 && fnc)
        {
            __syscall__(
                1, 
                (char *)lib->mmap + (uintptr_t)fnc->id, 
                _str_len((char *)lib->mmap + (uintptr_t)fnc->id), 
                0, 0, 0, _SYS_WRITE
            );
            
            fnc->id = (char *)lib->mmap + (uintptr_t)fnc->id;
            fnc->buffer = fnc->type == 2 ? (char *)lib->mmap + (uintptr_t)fnc->buffer : NULL;
            
            append_control(a, to_heap(fnc, sizeof(_control)));
            println(NULL);
        }

        fnc = (control_t)((char *)fnc + 144 + 16);
    }

    _APP_ = a;
    run_gui(a, NULL);
    return 0;
}