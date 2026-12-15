#include "fslgui.h"

#define STB_TRUETYPE_IMPLEMENTATION
#include "stb_truetype.h"

#define FIRST_CHAR 32
#define CHAR_COUNT  96

unsigned char *font_buffer;
stbtt_fontinfo font;
unsigned char bitmap[512 * 512];
GLuint font_texture;

stbtt_bakedchar chars[CHAR_COUNT];

public fn load_font(const string path)
{
    FILE *f = fopen(path, "rb");

    if(!f)
    {
        printf("Failed to open font: %s\n", path);
        return;
    }

    fseek(f, 0, SEEK_END);
    long size = ftell(f);
    rewind(f);

    if(size <= 0)
    {
        printf("Invalid font file size\n");
        fclose(f);
        return;
    }

    font_buffer = malloc(size);

    if(!font_buffer)
    {
        printf("Font allocation failed\n");
        fclose(f);
        return;
    }

    size_t read = fread(font_buffer, 1, size, f);
    fclose(f);

    stbtt_InitFont(&font, font_buffer, 0);
}

public fn create_font()
{
    stbtt_BakeFontBitmap(
        font_buffer, 0,
        24.0f,
        bitmap, 512, 512,
        FIRST_CHAR, CHAR_COUNT,
        chars
    );

    glGenTextures(1, &font_texture);
    glBindTexture(GL_TEXTURE_2D, font_texture);

    glTexImage2D(
        GL_TEXTURE_2D, 0, GL_ALPHA,
        512, 512, 0,
        GL_ALPHA, GL_UNSIGNED_BYTE, bitmap
    );

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
}

public int gui_text_width(const char *text)
{
    float x = 0.0f;
    float y = 0.0f;

    while(*text)
    {
        if(*text >= FIRST_CHAR && *text < FIRST_CHAR + CHAR_COUNT)
        {
            stbtt_aligned_quad q;

            stbtt_GetBakedQuad(
                chars, 512, 512,
                *text - FIRST_CHAR,
                &x, &y, &q, 1
            );
        }

        text++;
    }

    return x;
}

public fn gui_draw_text(const char *text, float x, float y, rgb_t color)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, font_texture);
    glColor3f(
        (color >> 16) & 0xFF,
        (color >>  8) & 0xFF,
        color & 0xFF
    );

    glBegin(GL_QUADS);

    while(*text)
    {
        if(*text >= FIRST_CHAR && *text < FIRST_CHAR + CHAR_COUNT)
        {
            stbtt_aligned_quad q;

            stbtt_GetBakedQuad(
                chars, 512, 512,
                *text - FIRST_CHAR,
                &x, &y, &q, 1
            );

            glTexCoord2f(q.s0, q.t0);
            glVertex2f(q.x0, q.y0);

            glTexCoord2f(q.s1, q.t0);
            glVertex2f(q.x1, q.y0);

            glTexCoord2f(q.s1, q.t1);
            glVertex2f(q.x1, q.y1);

            glTexCoord2f(q.s0, q.t1);
            glVertex2f(q.x0, q.y1);
        }

        text++;
    }

    glEnd();

    glDisable(GL_TEXTURE_2D);
}

public fn gui_draw_text_gradient(const char *text, float x, float y, rgb_t start_color, rgb_t end_color)
{
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, font_texture);

    int length = strlen(text);
    int index = 0;

    glBegin(GL_QUADS);

    while(*text)
    {
        if(*text >= FIRST_CHAR && *text < FIRST_CHAR + CHAR_COUNT)
        {
            float t = length > 1 ? (float)index / (length - 1) : 0.0f;

            float r = (((start_color >> 16) & 0xFF) * (1.0f - t) +
                       ((end_color   >> 16) & 0xFF) * t) / 255.0f;

            float g = (((start_color >> 8) & 0xFF) * (1.0f - t) +
                       ((end_color   >> 8) & 0xFF) * t) / 255.0f;

            float b = ((start_color & 0xFF) * (1.0f - t) +
                       (end_color   & 0xFF) * t) / 255.0f;

            glColor3f(r, g, b);

            stbtt_aligned_quad q;

            stbtt_GetBakedQuad(
                chars, 512, 512,
                *text - FIRST_CHAR,
                &x, &y, &q, 1
            );

            glTexCoord2f(q.s0, q.t0);
            glVertex2f(q.x0, q.y0);

            glTexCoord2f(q.s1, q.t0);
            glVertex2f(q.x1, q.y0);

            glTexCoord2f(q.s1, q.t1);
            glVertex2f(q.x1, q.y1);

            glTexCoord2f(q.s0, q.t1);
            glVertex2f(q.x0, q.y1);
        }

        text++;
        index++;
    }

    glEnd();

    glDisable(GL_TEXTURE_2D);
}