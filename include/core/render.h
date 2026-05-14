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
#define CUSTOM_FONT_TILE_DIGIT_START 2u
#define CUSTOM_FONT_TILE_ALPHA_START (CUSTOM_FONT_TILE_DIGIT_START + 10u)
#define CUSTOM_FONT_TILE_COLON (CUSTOM_FONT_TILE_ALPHA_START + 26u)
#define CUSTOM_FONT_TILE_DASH (CUSTOM_FONT_TILE_COLON + 1u)
#define CUSTOM_FONT_TILE_QUESTION (CUSTOM_FONT_TILE_DASH + 1u)
#define CUSTOM_FONT_TILE_DOT (CUSTOM_FONT_TILE_QUESTION + 1u)
#define CUSTOM_FONT_TILE_AMPERSAND (CUSTOM_FONT_TILE_DOT + 1u)
#define CUSTOM_FONT_TILE_COUNT (CUSTOM_FONT_TILE_AMPERSAND + 1u)

#define RENDER_CLEAR_ROW_MAX 20u
#define RENDER_CLEAR_ROW "                    "

typedef struct render_s {
    bool running;
} render_t;

typedef struct render_typewriter_s {
    uint8_t revealed;
    uint8_t tick;
    uint8_t delay;
} render_typewriter_t;

bool render_ctor(render_t *render);
void render_dtor(render_t *render);
void render_begin(render_t *render, scene_manager_t *scene_manager);
void render_end(render_t *render, scene_manager_t *scene_manager);
void render_reload_custom_font(render_t *render);
void render_draw_text(uint8_t tile_x, uint8_t tile_y, const char *text);
void render_clear_text(uint8_t tile_x, uint8_t tile_y, uint8_t length);
void render_typewriter_reset(render_typewriter_t *typewriter, uint8_t delay);
void render_typewriter_update(render_typewriter_t *typewriter, uint8_t total_chars);
void render_typewriter_finish(render_typewriter_t *typewriter, uint8_t total_chars);
bool render_typewriter_done(const render_typewriter_t *typewriter, uint8_t total_chars);
void render_typewriter_draw_centered_lines(char *const *rows, uint8_t width,
    const char *const *lines, uint8_t line_count, const render_typewriter_t *typewriter);
uint8_t render_custom_font_tile_for_char(char character);

#endif /* RENDER_H_ */
