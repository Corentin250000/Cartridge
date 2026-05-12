/*
** EPITECH PROJECT, 2026
** qix_render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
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

void qix_game_ctor(qix_state_t *state)
{
    qix_sprite_t *player = NULL;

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
}
