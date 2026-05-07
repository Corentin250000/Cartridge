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

#define PERSONA_MENU_BG_TILE_START (CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT)
#define PERSONA_MENU_BG_TILE_COUNT 8u
#define PERSONA_MENU_BG_WIDTH 20u
#define PERSONA_MENU_BG_HEIGHT 18u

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

static const uint8_t g_persona_menu_bg_tiles[PERSONA_MENU_BG_TILE_COUNT][16u] = {
    {0x00, 0x00, 0x10, 0x00, 0x38, 0x00, 0x7C, 0x00,
        0x38, 0x00, 0x10, 0x00, 0x00, 0x00, 0x00, 0x00},
    {0x81, 0x81, 0x42, 0x42, 0x24, 0x24, 0x18, 0x18,
        0x18, 0x18, 0x24, 0x24, 0x42, 0x42, 0x81, 0x81},
    {0x3C, 0x00, 0x42, 0x00, 0x99, 0x00, 0xA5, 0x00,
        0xA5, 0x00, 0x99, 0x00, 0x42, 0x00, 0x3C, 0x00},
    {0x18, 0x18, 0x3C, 0x24, 0x7E, 0x42, 0xDB, 0x81,
        0xDB, 0x81, 0x7E, 0x42, 0x3C, 0x24, 0x18, 0x18},
    {0x7E, 0x7E, 0x81, 0x81, 0xBD, 0xA5, 0xA5, 0x99,
        0xA5, 0x99, 0xBD, 0xA5, 0x81, 0x81, 0x7E, 0x7E},
    {0x00, 0x00, 0xFF, 0x00, 0x24, 0x00, 0x42, 0x00,
        0x81, 0x00, 0x42, 0x00, 0x24, 0x00, 0xFF, 0x00},
    {0xFF, 0xFF, 0x81, 0x81, 0xA5, 0xA5, 0x81, 0x81,
        0x99, 0x99, 0x81, 0x81, 0xA5, 0xA5, 0xFF, 0xFF},
    {0x18, 0x00, 0x3C, 0x00, 0x7E, 0x00, 0xFF, 0x00,
        0xFF, 0x00, 0x7E, 0x00, 0x3C, 0x00, 0x18, 0x00}
};

static uint8_t g_persona_menu_bg_map[PERSONA_MENU_BG_WIDTH * PERSONA_MENU_BG_HEIGHT] = {0};

static persona_menu_text_cache_t g_text_cache = {0};
static bool g_options_drawn = false;
static bool g_last_save_data_exists = false;
static uint8_t g_last_selected_option = 0u;

static void persona_menu_build_background(void)
{
    for (uint8_t y = 0u; y < PERSONA_MENU_BG_HEIGHT; y++) {
        for (uint8_t x = 0u; x < PERSONA_MENU_BG_WIDTH; x++) {
            uint16_t index = (uint16_t)(y * PERSONA_MENU_BG_WIDTH + x);
            uint8_t tile = (uint8_t)(PERSONA_MENU_BG_TILE_START + 0u);

            if (y == 0u || y == (uint8_t)(PERSONA_MENU_BG_HEIGHT - 1u) ||
                x == 0u || x == (uint8_t)(PERSONA_MENU_BG_WIDTH - 1u))
                tile = (uint8_t)(PERSONA_MENU_BG_TILE_START + 6u);
            else if (y == 5u || y == 13u)
                tile = (uint8_t)(PERSONA_MENU_BG_TILE_START + 5u);
            else if (((uint8_t)(x * 3u + y) % 11u) == 0u)
                tile = (uint8_t)(PERSONA_MENU_BG_TILE_START + 1u);
            g_persona_menu_bg_map[index] = tile;
        }
    }
    g_persona_menu_bg_map[(uint16_t)(3u * PERSONA_MENU_BG_WIDTH + 3u)] =
        (uint8_t)(PERSONA_MENU_BG_TILE_START + 3u);
    g_persona_menu_bg_map[(uint16_t)(3u * PERSONA_MENU_BG_WIDTH + 16u)] =
        (uint8_t)(PERSONA_MENU_BG_TILE_START + 3u);
    g_persona_menu_bg_map[(uint16_t)(10u * PERSONA_MENU_BG_WIDTH + 14u)] =
        (uint8_t)(PERSONA_MENU_BG_TILE_START + 2u);
    g_persona_menu_bg_map[(uint16_t)(15u * PERSONA_MENU_BG_WIDTH + 4u)] =
        (uint8_t)(PERSONA_MENU_BG_TILE_START + 7u);
    g_persona_menu_bg_map[(uint16_t)(15u * PERSONA_MENU_BG_WIDTH + 15u)] =
        (uint8_t)(PERSONA_MENU_BG_TILE_START + 7u);
}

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

static void persona_menu_restore_bg_row(uint8_t row, uint8_t x, uint8_t width)
{
    if (row >= PERSONA_MENU_BG_HEIGHT || x >= PERSONA_MENU_BG_WIDTH)
        return;
    if ((uint8_t)(x + width) > PERSONA_MENU_BG_WIDTH)
        width = (uint8_t)(PERSONA_MENU_BG_WIDTH - x);
    set_bkg_tiles(x, row, width, 1u,
        &g_persona_menu_bg_map[(uint16_t)(row * PERSONA_MENU_BG_WIDTH + x)]);
}

static void persona_menu_restore_option_rows(void)
{
    for (uint8_t i = 0u; i < PERSONA_MENU_OPTION_COUNT; i++) {
        uint8_t row = (uint8_t)(PERSONA_MENU_FIRST_OPTION_ROW + i);

        persona_menu_restore_bg_row(row, PERSONA_MENU_OPTION_X,
            (uint8_t)(PERSONA_MENU_BG_WIDTH - PERSONA_MENU_OPTION_X));
    }
}

static void persona_menu_restore_cursor(uint8_t row)
{
    persona_menu_restore_bg_row(row, PERSONA_MENU_OPTION_X, 1u);
}

static void persona_menu_render_option(uint8_t row, const char *name, bool selected)
{
    if (!name)
        name = "?";
    if (selected)
        render_draw_text(PERSONA_MENU_OPTION_X, row, ">");
    render_draw_text((uint8_t)(PERSONA_MENU_OPTION_X + 2u), row, name);
}

static bool persona_menu_needs_full_redraw(const persona_menu_state_t *state)
{
    return !g_options_drawn || g_last_save_data_exists != state->save_data_exists;
}

static void persona_menu_update_cursor_only(const persona_menu_state_t *state)
{
    uint8_t last_row = (uint8_t)(PERSONA_MENU_FIRST_OPTION_ROW + g_last_selected_option);
    uint8_t row = (uint8_t)(PERSONA_MENU_FIRST_OPTION_ROW + state->selected_option);

    persona_menu_restore_cursor(last_row);
    render_draw_text(PERSONA_MENU_OPTION_X, row, ">");
}

static void persona_menu_save_draw_state(const persona_menu_state_t *state)
{
    g_options_drawn = true;
    g_last_save_data_exists = state->save_data_exists;
    g_last_selected_option = state->selected_option;
}

void persona_menu_scene_ctor(persona_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = true;
    g_text_cache.ready = false;
    state->save_data_exists = memory_save_exists(PERSONA_GAME_NAME);
    state->selected_option = state->save_data_exists ? 0 : 1;
    g_options_drawn = false;
    wait_vbl_done();
    DISPLAY_OFF;
    BGP_REG = 0xE4;
    set_bkg_data(0, 1, g_white_bg_tile);
    set_bkg_data(PERSONA_MENU_BG_TILE_START, PERSONA_MENU_BG_TILE_COUNT,
        (const uint8_t *)g_persona_menu_bg_tiles);
    persona_menu_build_background();
    set_bkg_tiles(0, 0, PERSONA_MENU_BG_WIDTH, PERSONA_MENU_BG_HEIGHT,
        g_persona_menu_bg_map);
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
    g_options_drawn = false;
}

void persona_menu_scene_render(persona_menu_state_t *state)
{
    uint8_t start_index = 0;
    uint8_t row = 0;

    if (!state || !state->initialized)
        return;
    if (!persona_menu_text_dirty(state))
        return;
    if (!persona_menu_needs_full_redraw(state)) {
        persona_menu_update_cursor_only(state);
        persona_menu_save_draw_state(state);
        return;
    }
    render_draw_text(7u, 2u, "PERSONA");
    render_draw_text(5u, 4u, "VELVET ROOM");
    persona_menu_restore_option_rows();
    if (!state->save_data_exists)
        start_index = 1u;
    for (uint8_t i = start_index; i < PERSONA_MENU_OPTION_COUNT; i++) {
        row = (uint8_t)(PERSONA_MENU_FIRST_OPTION_ROW + i);
        persona_menu_render_option(row, options[i], i == state->selected_option);
    }
    persona_menu_save_draw_state(state);
}
