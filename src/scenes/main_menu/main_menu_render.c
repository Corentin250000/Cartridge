/*
** EPITECH PROJECT, 2026
** main_menu_render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include "main_menu_scene.h"
#include "render.h"

static const unsigned char g_white_bg_tile[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static unsigned char g_white_bg_map[20 * 18] = {0};

void main_menu_scene_ctor(main_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = true;
    state->nb_of_options = 2;
    state->selected_option = 0;
    DISPLAY_OFF;
    BGP_REG = 0xE4;
    set_bkg_data(0, 1, g_white_bg_tile);
    set_bkg_tiles(0, 0, 20, 18, g_white_bg_map);
    SHOW_BKG;
    DISPLAY_ON;
}

void main_menu_scene_dtor(main_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = false;
}

void main_menu_scene_render(main_menu_state_t *state)
{
    if (!state || !state->initialized)
        return;
    render_draw_text(6, 4, "CARTRIDGE");
    render_draw_text(5, 9, state->selected_option == 0 ? "> Qix" : "  Qix");
    render_draw_text(5, 11, state->selected_option == 1 ? "> Exit" : "  Exit");
}
