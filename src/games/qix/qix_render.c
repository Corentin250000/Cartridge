/*
** EPITECH PROJECT, 2026
** qix_render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include <gb/drawing.h>
#include "qix_game.h"
#include "render.h"
#include "config.h"

static const unsigned char g_dark_bg_tile[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static const unsigned char g_player_sprite_tile[] = {
    0x10, 0x10, 0x28, 0x28,
    0x44, 0x44, 0x92, 0x92, 
    0x44, 0x44, 0x28, 0x28,
    0x10, 0x10, 0x00, 0x00
};

static unsigned char g_dark_bg_map[20 * 18] = {0};

/* precomputed 1-pixel horizontal line tiles for each possible y offset (0..7)
 * each tile is 8 rows x 8 pixels, encoded as 16 bytes (2 bytes per row)
 * row bytes are 0x00/0x00 except the line row which is 0xFF/0xFF to draw black pixels
 */
static const unsigned char g_line_tiles[8 * 16] = {
    /* offset 0 */
    0xFF,0xFF, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    /* offset 1 */
    0x00,0x00, 0xFF,0xFF, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    /* offset 2 */
    0x00,0x00, 0x00,0x00, 0xFF,0xFF, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    /* offset 3 */
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0xFF,0xFF,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    /* offset 4 */
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0xFF,0xFF, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    /* offset 5 */
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0xFF,0xFF, 0x00,0x00, 0x00,0x00,
    /* offset 6 */
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0xFF,0xFF, 0x00,0x00,
    /* offset 7 */
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0xFF,0xFF
};

void qix_game_ctor(qix_state_t *state)
{
    qix_sprite_t *player = NULL;
    uint8_t line_tile_start = (uint8_t)(CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT);

    if (!state)
        return;
    state->initialized = true;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].id = 0x00u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].tile = 0x00u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].x = ((QIX_MAX_X + 4u) >> 1) + 1u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].y = QIX_MAX_Y + 4u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].visible = true;
    state->nb_lifes = 0x03u;
    state->captured_zone = 0x00u;
    state->score = 0x0000u;
    BGP_REG = 0xE4;
    OBP0_REG = 0xE4;
    SPRITES_8x8;
    vsync();
    DISPLAY_OFF;
    set_bkg_data(0, 1, g_dark_bg_tile);
    set_bkg_data(line_tile_start, 8, g_line_tiles);
    set_bkg_tiles(0, 0, 20, 18, g_dark_bg_map);
    set_sprite_data(0, 1, g_player_sprite_tile);
    player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    set_sprite_tile(player->id, player->tile);
    if (player->visible)
        move_sprite(player->id, player->x, player->y);
    else
        move_sprite(player->id, 0, 0);
    DISPLAY_ON;
    SHOW_BKG;
    SHOW_SPRITES;
}

void qix_game_dtor(qix_state_t *state)
{
    if (!state)
        return;
    HIDE_SPRITES;
    state->initialized = false;
}

static void qix_game_topbar_render(qix_state_t *state)
{
    char captured_zone[4];
    char score[7];

    render_draw_text(0, 1, "QIX 75%");
    for (uint8_t i = 0; i < state->nb_lifes; i++) {
        set_sprite_tile(i + 1, 0);
        move_sprite(i + 1, 62u + ((i + 1) << 3), 24u);
    }
    render_draw_text(11, 1, uint8_to_str(state->captured_zone, captured_zone));
    render_draw_text(11 + my_strlen(captured_zone), 1, "%");
    uint16_to_str(state->score, score);
    render_draw_text(20 - my_strlen(score), 1, score);
}

static void qix_game_arena_render(void)
{
    uint8_t tile_x = 0u;
    uint8_t tile_x_end = (uint8_t)((QIX_MAX_X - 1) >> 3);
    uint8_t width = (uint8_t)(tile_x_end - tile_x + 1);
    uint8_t tile_y = (uint8_t)(QIX_ARENA_MIN_Y - 1u);
    uint8_t offset = (uint8_t)(QIX_ARENA_MIN_Y & 0x07u);
    uint8_t line_tile_start = (uint8_t)(CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT);
    uint8_t tile = (uint8_t)(line_tile_start + offset);
    uint8_t tiles[20];

    for (uint8_t i = 0; i < width; i++)
        tiles[i] = tile;
    set_bkg_tiles(tile_x, tile_y, width, 1, tiles);
}

void qix_game_render(qix_state_t *state)
{
    qix_sprite_t *player = NULL;

    if (!state || !state->initialized)
        return;
    player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    if (player->visible)
        move_sprite(player->id, player->x, player->y);
    else
        move_sprite(player->id, 0, 0);
    qix_game_topbar_render(state);
    qix_game_arena_render();
}
