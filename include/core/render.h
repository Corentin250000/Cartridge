/*
** EPITECH PROJECT, 2026
** render.h
** File description:
** Cartridge_mirror
*/

#ifndef RENDER_H_
#define RENDER_H_

#include <stdbool.h>
#include <stdint.h>

typedef struct render_s {
    bool running;
} render_t;

bool render_ctor(render_t *render);
void render_dtor(render_t *render);
void render_begin(render_t *render);
void render_end(render_t *render);
void render_draw_text(uint8_t tile_x, uint8_t tile_y, const char *text);

#endif /* RENDER_H_ */
