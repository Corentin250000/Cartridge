/*
** EPITECH PROJECT, 2026
** render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include "render.h"

bool render_ctor(render_t *render)
{
    (void)render;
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
