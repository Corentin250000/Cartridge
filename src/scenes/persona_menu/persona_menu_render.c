/*
** EPITECH PROJECT, 2026
** persona_menu_render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include "persona_menu_scene.h"
#include "render.h"
#include "memory.h"
#include "persona_game.h"

static const char *const options[PERSONA_MENU_OPTION_COUNT] = {
    "Continue",
    "New Game",
    "Back"
};

static const unsigned char g_white_bg_tile[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static unsigned char g_white_bg_map[20 * 18] = {0};

static persona_menu_text_cache_t g_text_cache = {0};

static bool persona_menu_text_dirty(const persona_menu_state_t *state)
{
    bool dirty = false;

    if (!state)
        return false;
    if (!g_text_cache.ready)
        dirty = true;
    if (g_text_cache.save_data_exists != state->save_data_exists)
        dirty = true;
    if (g_text_cache.selected_option != state->selected_option)
        dirty = true;
    g_text_cache.save_data_exists = state->save_data_exists;
    g_text_cache.selected_option = state->selected_option;
    g_text_cache.ready = true;
    return dirty;
}

static void persona_menu_render_option(uint8_t row, const char *name, bool selected)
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
    render_draw_text(PERSONA_MENU_OPTION_X, row, line);
}

void persona_menu_scene_ctor(persona_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = true;
    g_text_cache.ready = false;
    state->save_data_exists = memory_save_exists(PERSONA_GAME_NAME);
    state->selected_option = state->save_data_exists ? 0 : 1;
    wait_vbl_done();
    DISPLAY_OFF;
    BGP_REG = 0xE4;
    set_bkg_data(0, 1, g_white_bg_tile);
    set_bkg_tiles(0, 0, 20, 18, g_white_bg_map);
    SHOW_BKG;
    wait_vbl_done();
    DISPLAY_ON;
}

void persona_menu_scene_dtor(persona_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = false;
    g_text_cache.ready = false;
}

void persona_menu_scene_render(persona_menu_state_t *state)
{
    uint8_t start_index = 0;
    uint8_t row = 0;

    if (!state || !state->initialized)
        return;
    if (!persona_menu_text_dirty(state))
        return;
    if (!state->save_data_exists)
        start_index = 1u;
    for (uint8_t i = start_index; i < PERSONA_MENU_OPTION_COUNT; i++) {
        row = (uint8_t)(PERSONA_MENU_FIRST_OPTION_ROW + i);
        persona_menu_render_option(row, options[i], i == state->selected_option);
    }
}
