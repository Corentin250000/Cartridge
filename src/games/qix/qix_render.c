/*
** EPITECH PROJECT, 2026
** qix_render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include "qix_game.h"

static const unsigned char g_dark_bg_tile[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static const unsigned char g_white_sprite_tile[] = {
    0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0xFF, 0xFF
};

static unsigned char g_dark_bg_map[20 * 18] = {0};

void qix_game_ctor(qix_state_t *state)
{
    if (!state)
        return;
    state->initialized = true;
    state->player_x = 84;
    state->player_y = 88;
    DISPLAY_OFF;
    BGP_REG = 0xFF;
    OBP0_REG = 0x00;
    SPRITES_8x8;
    set_bkg_data(0, 1, g_dark_bg_tile);
    set_bkg_tiles(0, 0, 20, 18, g_dark_bg_map);
    set_sprite_data(0, 1, g_white_sprite_tile);
    set_sprite_tile(0, 0);
    move_sprite(0, state->player_x, state->player_y);
    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;
}

void qix_game_dtor(qix_state_t *state)
{
    if (!state)
        return;
    HIDE_SPRITES;
    state->initialized = false;
}

void qix_game_render(qix_state_t *state)
{
    if (!state || !state->initialized)
        return;
    move_sprite(0, state->player_x, state->player_y);
}
