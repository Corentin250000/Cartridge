/*
** EPITECH PROJECT, 2026
** render.h
** File description:
** Cartridge_mirror
*/

/**
 * @file render.h
 * @brief Text, palette transition, and typewriter rendering helpers.
 */

#ifndef RENDER_H_
#define RENDER_H_

#include <stdbool.h>
#include <stdint.h>
#include "scene_manager.h"

/** @brief First tile index reserved for the shared custom font. */
#define CUSTOM_FONT_TILE_START 1u
/** @brief Tile index for a space glyph in the custom font. */
#define CUSTOM_FONT_TILE_SPACE 0u
/** @brief Tile offset for the menu arrow glyph. */
#define CUSTOM_FONT_TILE_ARROW 1u
#define CUSTOM_FONT_TILE_PERCENT 2u
/** @brief First tile offset for digit glyphs. */
#define CUSTOM_FONT_TILE_DIGIT_START 3u
/** @brief First tile offset for uppercase alphabet glyphs. */
#define CUSTOM_FONT_TILE_ALPHA_START (CUSTOM_FONT_TILE_DIGIT_START + 10u)
#define CUSTOM_FONT_TILE_COLON (CUSTOM_FONT_TILE_ALPHA_START + 26u)
#define CUSTOM_FONT_TILE_DASH (CUSTOM_FONT_TILE_COLON + 1u)
#define CUSTOM_FONT_TILE_QUESTION (CUSTOM_FONT_TILE_DASH + 1u)
#define CUSTOM_FONT_TILE_DOT (CUSTOM_FONT_TILE_QUESTION + 1u)
#define CUSTOM_FONT_TILE_AMPERSAND (CUSTOM_FONT_TILE_DOT + 1u)
#define CUSTOM_FONT_TILE_COUNT (CUSTOM_FONT_TILE_AMPERSAND + 1u)

#define RENDER_CLEAR_ROW_MAX 20u
#define RENDER_CLEAR_ROW "                    "

/** @brief Render subsystem state. */
typedef struct render_s {
    /** @brief True while rendering has been initialized. */
    bool running;
} render_t;

/** @brief State for progressive text reveal effects. */
typedef struct render_typewriter_s {
    /** @brief Number of characters currently revealed. */
    uint8_t revealed;
    /** @brief Frame counter used to pace character reveal. */
    uint8_t tick;
    /** @brief Frames to wait before revealing the next character. */
    uint8_t delay;
} render_typewriter_t;

/** @brief Initialize the render subsystem. */
bool render_ctor(render_t *render);
/** @brief Shut down the render subsystem. */
void render_dtor(render_t *render);
/** @brief Prepare one frame and apply transition palette state. */
void render_begin(render_t *render, scene_manager_t *scene_manager);
/** @brief Finish one rendered frame. */
void render_end(render_t *render, scene_manager_t *scene_manager);
/** @brief Upload the shared font tiles into VRAM. */
void render_reload_custom_font(render_t *render);
/** @brief Draw a null-terminated string at tile coordinates. */
void render_draw_text(uint8_t tile_x, uint8_t tile_y, const char *text);
/** @brief Clear a run of background tiles with spaces. */
void render_clear_text(uint8_t tile_x, uint8_t tile_y, uint8_t length);
/** @brief Reset a typewriter cursor and reveal delay. */
void render_typewriter_reset(render_typewriter_t *typewriter, uint8_t delay);
/** @brief Advance a typewriter cursor by elapsed frames. */
void render_typewriter_update(render_typewriter_t *typewriter, uint8_t total_chars);
/** @brief Reveal every character in a typewriter block immediately. */
void render_typewriter_finish(render_typewriter_t *typewriter, uint8_t total_chars);
/** @brief Check whether a typewriter block has fully revealed. */
bool render_typewriter_done(const render_typewriter_t *typewriter, uint8_t total_chars);
/** @brief Draw centered lines while honoring a typewriter reveal count. */
void render_typewriter_draw_centered_lines(char *const *rows, uint8_t width,
    const char *const *lines, uint8_t line_count, const render_typewriter_t *typewriter);
/** @brief Convert a supported ASCII character to a custom font tile. */
uint8_t render_custom_font_tile_for_char(char character);

#endif /* RENDER_H_ */
