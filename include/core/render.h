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
#include "scene_manager.h"

#define CUSTOM_FONT_TILE_START 1u
#define CUSTOM_FONT_TILE_SPACE 0u
#define CUSTOM_FONT_TILE_ARROW 1u
#define CUSTOM_FONT_TILE_PERCENT 2u
#define CUSTOM_FONT_TILE_DIGIT_START 3u
#define CUSTOM_FONT_TILE_ALPHA_START (CUSTOM_FONT_TILE_DIGIT_START + 10u)
#define CUSTOM_FONT_TILE_COUNT (CUSTOM_FONT_TILE_ALPHA_START + 26u)

typedef struct render_s {
    bool running;
} render_t;

bool render_ctor(render_t *render);
void render_dtor(render_t *render);
void render_begin(render_t *render, scene_manager_t *scene_manager);
void render_end(render_t *render, scene_manager_t *scene_manager);
void render_reload_custom_font(render_t *render);
void render_draw_text(uint8_t tile_x, uint8_t tile_y, const char *text);

#endif /* RENDER_H_ */
