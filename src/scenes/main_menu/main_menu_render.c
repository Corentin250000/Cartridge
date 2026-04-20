/*
** EPITECH PROJECT, 2026
** main_menu_render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include "main_menu_scene.h"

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

void main_menu_scene_ctor(main_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = true;
    state->nb_of_options = 2;
    state->selected_option = 0;
    state->cursor_x = 16;
    state->cursor_y = 72;
    DISPLAY_OFF;
    BGP_REG = 0xFF;
    OBP0_REG = 0x00;
    SPRITES_8x8;
    set_bkg_data(0, 1, g_dark_bg_tile);
    set_bkg_tiles(0, 0, 20, 18, g_dark_bg_map);
    set_sprite_data(0, 1, g_white_sprite_tile);
    set_sprite_tile(0, 0);
    move_sprite(0, state->cursor_x, state->cursor_y);
    SHOW_BKG;
    SHOW_SPRITES;
    DISPLAY_ON;
}

void main_menu_scene_dtor(main_menu_state_t *state)
{
    if (!state)
        return;
    HIDE_SPRITES;
    state->initialized = false;
}

void main_menu_scene_render(main_menu_state_t *state)
{
    if (!state || !state->initialized)
        return;
    move_sprite(0, state->cursor_x, state->cursor_y);
}
