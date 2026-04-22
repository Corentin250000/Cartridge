/*
** EPITECH PROJECT, 2026
** main_menu_render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include "main_menu_scene.h"
#include "render.h"
#include "game.h"

static const unsigned char g_white_bg_tile[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static unsigned char g_white_bg_map[20 * 18] = {0};

static uint8_t main_menu_scroll_offset(main_menu_state_t *state)
{
    if (!state)
        return 0;
    if (state->max_visible_games == 0 || state->game_count <= state->max_visible_games)
        return 0;
    if (state->selected_option <= state->max_visible_games / 2u)
        return 0;
    if (state->selected_option >= (uint8_t)(state->game_count - (state->max_visible_games / 2u) - 1u))
        return (uint8_t)(state->game_count - state->max_visible_games);
    return (uint8_t)(state->selected_option - (state->max_visible_games / 2u));
}

static void main_menu_render_option(uint8_t row, const char *name, bool selected)
{
    char line[19] = {0};
    uint8_t i = 0;

    line[0] = selected ? '>' : ' ';
    line[1] = ' ';
    if (!name)
        name = "?";
    while (name[i] && i < (uint8_t)(sizeof(line) - 3u)) {
        line[i + 2u] = name[i];
        i++;
    }
    while (i < (uint8_t)(sizeof(line) - 3u)) {
        line[i + 2u] = ' ';
        i++;
    }
    render_draw_text(MAIN_MENU_OPTION_X, row, line);
}

void main_menu_scene_ctor(main_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = true;
    state->game_count = (uint8_t)game_registry_count();
    state->first_option_row = 8;
    state->max_visible_games = 8;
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
    uint8_t visible_count = 0;
    uint8_t max_visible = 0;
    uint8_t i = 0;
    uint8_t row = 0;
    const game_descriptor_t *game = NULL;

    if (!state || !state->initialized)
        return;
    max_visible = state->max_visible_games;
    if (max_visible == 0)
        max_visible = 1;
    visible_count = (state->game_count < max_visible) ? state->game_count : max_visible;
    render_draw_text(MAIN_MENU_TITLE_X, MAIN_MENU_TITLE_Y, "CARTRIDGE");
    for (i = 0; i < visible_count; i++) {
        row = (uint8_t)(state->first_option_row + i);
        game = game_registry_get((size_t)i);
        if (!game)
            main_menu_render_option(row, "Unknown", i == state->selected_option);
        else
            main_menu_render_option(row, game->name, i == state->selected_option);
    }
}
