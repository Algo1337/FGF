<div aligned="center">
    <h1>FGF</h1>
    <p>A Graphical User Interface Framework</p>
</div>

# Install Library
```bash
sudo apt install build-essential libgl1-mesa-dev libglu1-mesa-dev mesa-common-dev libglfw3-dev libglew-dev -y
wget https://raw.githubusercontent.com/Algo1337/FGF/refs/heads/main/build/libfgf.a
wget https://raw.githubusercontent.com/Algo1337/FGF/refs/heads/main/build/libfsl.a
wget https://raw.githubusercontent.com/Algo1337/FGF/refs/heads/main/build/loader.o
```

# Install From Source
```bash
sudo git clone https://github.com/algo1337/FGF.git
cd FGF
sudo make
```

# Example
```c
#include <fsl.h>
#include <fslgui.h>

// Event Handler Example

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

// OnClick Example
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
```