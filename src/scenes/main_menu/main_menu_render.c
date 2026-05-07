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

static const uint8_t g_main_menu_bg_tiles[MAIN_MENU_BG_TILE_COUNT][16u] = {
    {0x00, 0x00, 0x80, 0x00, 0x00, 0x00, 0x08, 0x00,
        0x00, 0x00, 0x02, 0x00, 0x00, 0x00, 0x20, 0x00},
    {0x11, 0x00, 0x22, 0x00, 0x44, 0x00, 0x88, 0x00,
        0x11, 0x00, 0x22, 0x00, 0x44, 0x00, 0x88, 0x00},
    {0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00,
        0xFF, 0x00, 0x00, 0x00, 0xFF, 0x00, 0x00, 0x00},
    {0xFF, 0xFF, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
        0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0xFF, 0xFF},
    {0xFF, 0xFF, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
        0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0xFF, 0xFF},
    {0x3C, 0x00, 0x7E, 0x00, 0xDB, 0x00, 0xFF, 0x00,
        0xFF, 0x00, 0xDB, 0x00, 0x7E, 0x00, 0x3C, 0x00}
};

static uint8_t g_main_menu_bg_map[MAIN_MENU_BG_WIDTH * MAIN_MENU_BG_HEIGHT] = {0};

static main_menu_text_cache_t g_text_cache = {0};
static bool g_options_drawn = false;
static uint8_t g_last_selected_option = 0u;
static uint8_t g_last_offset = 0u;
static uint8_t g_last_visible_count = 0u;
static uint8_t g_last_game_count = 0u;
static uint8_t g_last_first_option_row = 0u;
static uint8_t g_last_max_visible_games = 0u;

static void main_menu_build_background(void)
{
    for (uint8_t y = 0u; y < MAIN_MENU_BG_HEIGHT; y++) {
        for (uint8_t x = 0u; x < MAIN_MENU_BG_WIDTH; x++) {
            uint16_t index = (uint16_t)(y * MAIN_MENU_BG_WIDTH + x);
            uint8_t tile = (uint8_t)(MAIN_MENU_BG_TILE_START + 0u);

            if (y == 0u || y == (uint8_t)(MAIN_MENU_BG_HEIGHT - 1u))
                tile = (uint8_t)(MAIN_MENU_BG_TILE_START + 2u);
            else if (x == 0u)
                tile = (uint8_t)(MAIN_MENU_BG_TILE_START + 3u);
            else if (x == (uint8_t)(MAIN_MENU_BG_WIDTH - 1u))
                tile = (uint8_t)(MAIN_MENU_BG_TILE_START + 4u);
            else if (((uint8_t)(x + y) % 7u) == 0u)
                tile = (uint8_t)(MAIN_MENU_BG_TILE_START + 1u);
            g_main_menu_bg_map[index] = tile;
        }
    }
    g_main_menu_bg_map[(uint16_t)(3u * MAIN_MENU_BG_WIDTH + 4u)] =
        (uint8_t)(MAIN_MENU_BG_TILE_START + 5u);
    g_main_menu_bg_map[(uint16_t)(5u * MAIN_MENU_BG_WIDTH + 15u)] =
        (uint8_t)(MAIN_MENU_BG_TILE_START + 5u);
    g_main_menu_bg_map[(uint16_t)(14u * MAIN_MENU_BG_WIDTH + 5u)] =
        (uint8_t)(MAIN_MENU_BG_TILE_START + 5u);
}

static bool main_menu_text_dirty(const main_menu_state_t *state)
{
    bool dirty = false;

    if (!state)
        return false;
    if (!g_text_cache.ready)
        dirty = true;
    if (g_text_cache.game_count != state->game_count)
        dirty = true;
    if (g_text_cache.first_option_row != state->first_option_row)
        dirty = true;
    if (g_text_cache.max_visible_games != state->max_visible_games)
        dirty = true;
    if (g_text_cache.selected_option != state->selected_option)
        dirty = true;
    g_text_cache.game_count = state->game_count;
    g_text_cache.first_option_row = state->first_option_row;
    g_text_cache.max_visible_games = state->max_visible_games;
    g_text_cache.selected_option = state->selected_option;
    g_text_cache.ready = true;
    return dirty;
}

static void main_menu_restore_bg_row(uint8_t row, uint8_t x, uint8_t width)
{
    if (row >= MAIN_MENU_BG_HEIGHT || x >= MAIN_MENU_BG_WIDTH)
        return;
    if ((uint8_t)(x + width) > MAIN_MENU_BG_WIDTH)
        width = (uint8_t)(MAIN_MENU_BG_WIDTH - x);
    set_bkg_tiles(x, row, width, 1u,
        &g_main_menu_bg_map[(uint16_t)(row * MAIN_MENU_BG_WIDTH + x)]);
}

static void main_menu_restore_option_rows(const main_menu_state_t *state)
{
    uint8_t rows = state->max_visible_games;

    if (rows == 0u)
        rows = 1u;
    for (uint8_t i = 0u; i < rows; i++) {
        uint8_t row = (uint8_t)(state->first_option_row + i);

        if (row >= MAIN_MENU_BG_HEIGHT)
            break;
        main_menu_restore_bg_row(row, MAIN_MENU_OPTION_X,
            (uint8_t)(MAIN_MENU_BG_WIDTH - MAIN_MENU_OPTION_X));
    }
}

static void main_menu_restore_cursor(uint8_t row)
{
    main_menu_restore_bg_row(row, MAIN_MENU_OPTION_X, 1u);
}

static void main_menu_render_option(uint8_t row, const char *name, bool selected)
{
    if (!name)
        name = "?";
    if (selected)
        render_draw_text(MAIN_MENU_OPTION_X, row, ">");
    render_draw_text((uint8_t)(MAIN_MENU_OPTION_X + 2u), row, name);
}

static bool main_menu_needs_full_redraw(const main_menu_state_t *state,
    uint8_t offset, uint8_t visible_count)
{
    return !g_options_drawn ||
        g_last_offset != offset ||
        g_last_visible_count != visible_count ||
        g_last_game_count != state->game_count ||
        g_last_first_option_row != state->first_option_row ||
        g_last_max_visible_games != state->max_visible_games;
}

static void main_menu_update_cursor_only(const main_menu_state_t *state)
{
    uint8_t last_row = (uint8_t)(state->first_option_row +
        (uint8_t)(g_last_selected_option - g_last_offset));
    uint8_t row = (uint8_t)(state->first_option_row +
        (uint8_t)(state->selected_option - g_last_offset));

    main_menu_restore_cursor(last_row);
    render_draw_text(MAIN_MENU_OPTION_X, row, ">");
}

static void main_menu_save_draw_state(const main_menu_state_t *state,
    uint8_t offset, uint8_t visible_count)
{
    g_options_drawn = true;
    g_last_selected_option = state->selected_option;
    g_last_offset = offset;
    g_last_visible_count = visible_count;
    g_last_game_count = state->game_count;
    g_last_first_option_row = state->first_option_row;
    g_last_max_visible_games = state->max_visible_games;
}

void main_menu_scene_ctor(main_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = true;
    g_text_cache.ready = false;
    state->game_count = (uint8_t)game_registry_count();
    state->first_option_row = 8;
    state->max_visible_games = 8;
    state->selected_option = 0;
    g_options_drawn = false;
    wait_vbl_done();
    DISPLAY_OFF;
    BGP_REG = 0xE4;
    set_bkg_data(0, 1, g_white_bg_tile);
    set_bkg_data(MAIN_MENU_BG_TILE_START, MAIN_MENU_BG_TILE_COUNT,
        (const uint8_t *)g_main_menu_bg_tiles);
    main_menu_build_background();
    set_bkg_tiles(0, 0, MAIN_MENU_BG_WIDTH, MAIN_MENU_BG_HEIGHT, g_main_menu_bg_map);
    SHOW_BKG;
    wait_vbl_done();
    DISPLAY_ON;
}

void main_menu_scene_dtor(main_menu_state_t *state)
{
    if (!state)
        return;
    state->initialized = false;
    g_text_cache.ready = false;
    g_options_drawn = false;
}

void main_menu_scene_render(main_menu_state_t *state)
{
    uint8_t visible_count = 0;
    uint8_t max_visible = 0;
    uint8_t offset = 0;
    uint8_t i = 0;
    uint8_t index = 0;
    uint8_t row = 0;
    const game_descriptor_t *game = NULL;

    if (!state || !state->initialized)
        return;
    if (!main_menu_text_dirty(state))
        return;
    max_visible = state->max_visible_games;
    if (max_visible == 0)
        max_visible = 1;
    visible_count = (state->game_count < max_visible) ? state->game_count : max_visible;
    if (state->selected_option < visible_count)
        offset = 0;
    else
        offset = (uint8_t)(state->selected_option - visible_count + 1u);
    if (offset > state->game_count - visible_count)
        offset = (uint8_t)(state->game_count - visible_count);
    if (!main_menu_needs_full_redraw(state, offset, visible_count)) {
        main_menu_update_cursor_only(state);
        main_menu_save_draw_state(state, offset, visible_count);
        return;
    }
    render_draw_text(MAIN_MENU_TITLE_X, MAIN_MENU_TITLE_Y, "CARTRIDGE");
    main_menu_restore_option_rows(state);
    for (i = 0; i < visible_count; i++) {
        row = (uint8_t)(state->first_option_row + i);
        index = (uint8_t)(offset + i);
        game = game_registry_get((size_t)index);
        if (!game)
            main_menu_render_option(row, "Unknown", index == state->selected_option);
        else
            main_menu_render_option(row, game->name, index == state->selected_option);
    }
    main_menu_save_draw_state(state, offset, visible_count);
}
