/*
** EPITECH PROJECT, 2026
** render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include <gbdk/console.h>
#include <gbdk/font.h>
#include "render.h"

bool render_ctor(render_t *render)
{
    (void)render;
    font_init();
    font_set(font_load(font_ibm));
    return true;
}

void render_dtor(render_t *render)
{
    (void)render;
    return;
}

void render_begin(render_t *render)
{
    (void)render;
    return;
}

void render_end(render_t *render)
{
    (void)render;
    wait_vbl_done();
    return;
}

void render_draw_text(uint8_t tile_x, uint8_t tile_y, const char *text)
{
    uint8_t x = tile_x;

    if (!text)
        return;
    while (*text && x < 20) {
        gotoxy(x, tile_y);
        setchar(*text);
        x++;
        text++;
    }
}
