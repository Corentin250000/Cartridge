/*
** EPITECH PROJECT, 2026
** termina_menu_render.c
** File description:
** Cartridge_mirror
*/

/**
 * @file termina_menu_render.c
 * @brief Termina menu video setup, leaderboard rendering, and save loading.
 */

#include <gb/gb.h>
#include <string.h>
#include "termina_menu_scene.h"
#include "termina_menu_data.h"
#include "memory.h"
#include "render.h"

#define TERMINA_MENU_GENERATED_TILE_START ((uint8_t)39u)

static const unsigned char g_blank_bg_tile[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static const char *g_menu_labels[TERMINA_MENU_OPTION_COUNT] = {
    "NEW GAME",
    "LEAVE"
};

static termina_menu_text_cache_t g_text_cache;
static bool g_video_ready = false;

static void termina_menu_set_default_save(termina_save_t *data)
{
    if (!data)
        return;
    memset(data, 0, sizeof(*data));
    data->current_tag[0] = 'A';
    data->current_tag[1] = 'B';
    data->current_tag[2] = 'C';
}

static void termina_menu_sanitize_current_tag(termina_save_t *data)
{
    uint8_t i = 0;

    if (!data)
        return;
    for (i = 0; i < TERMINA_TAG_SIZE; i++) {
        if (data->current_tag[i] < 'A' || data->current_tag[i] > 'Z') {
            data->current_tag[0] = 'A';
            data->current_tag[1] = 'B';
            data->current_tag[2] = 'C';
            return;
        }
    }
}

static void termina_menu_write_u8(char *line, uint8_t offset, uint8_t value)
{
    uint8_t hundreds = 0u;
    uint8_t tens = 0u;

    while (value >= 100u) {
        hundreds++;
        value = (uint8_t)(value - 100u);
    }
    while (value >= 10u) {
        tens++;
        value = (uint8_t)(value - 10u);
    }
    line[offset] = (char)('0' + hundreds);
    line[(uint8_t)(offset + 1u)] = (char)('0' + tens);
    line[(uint8_t)(offset + 2u)] = (char)('0' + value);
}

static void termina_menu_draw_line(uint8_t row, uint8_t index,
    uint8_t selected_option)
{
    char line[2u];

    line[0] = (index == selected_option) ? '>' : ' ';
    line[1] = '\0';
    render_draw_text(10u, row, line);
    render_draw_text(11u, row, g_menu_labels[index]);
}

static void termina_menu_draw_options(termina_menu_state_t *state)
{
    uint8_t i = 0;

    render_draw_text(12u, 1u, "TERMINA");
    for (i = 0; i < TERMINA_MENU_OPTION_COUNT; i++)
        termina_menu_draw_line((uint8_t)(4u + (i << 1u)), i,
            state->editing_tag ? 0xFFu : state->selected_option);
}

static uint8_t termina_menu_save_dirty(termina_menu_state_t *state)
{
    uint8_t i = 0u;
    uint8_t j = 0u;

    if (!g_text_cache.ready)
        return 1u;
    for (i = 0u; i < TERMINA_TAG_SIZE; i++) {
        if (g_text_cache.current_tag[i] != state->data.current_tag[i])
            return 1u;
    }
    for (i = 0u; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++) {
        if (g_text_cache.slots[i].wave != state->data.slots[i].wave)
            return 1u;
        for (j = 0u; j < TERMINA_TAG_SIZE; j++) {
            if (g_text_cache.slots[i].tag[j] != state->data.slots[i].tag[j])
                return 1u;
        }
    }
    return 0u;
}

static uint8_t termina_menu_dirty(termina_menu_state_t *state)
{
    if (!state)
        return 0u;
    if (!g_text_cache.ready)
        return 1u;
    if (state->selected_option != g_text_cache.selected_option)
        return 1u;
    if (state->editing_tag != g_text_cache.editing_tag)
        return 1u;
    if (state->selected_tag_char != g_text_cache.selected_tag_char)
        return 1u;
    return termina_menu_save_dirty(state);
}

static void termina_menu_save_cache(termina_menu_state_t *state,
    uint8_t score_count)
{
    uint8_t i = 0u;
    uint8_t j = 0u;

    if (!state)
        return;
    g_text_cache.ready = true;
    g_text_cache.selected_option = state->selected_option;
    g_text_cache.editing_tag = state->editing_tag;
    g_text_cache.selected_tag_char = state->selected_tag_char;
    g_text_cache.score_count = score_count;
    for (i = 0u; i < TERMINA_TAG_SIZE; i++)
        g_text_cache.current_tag[i] = state->data.current_tag[i];
    for (i = 0u; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++) {
        g_text_cache.slots[i].wave = state->data.slots[i].wave;
        for (j = 0u; j < TERMINA_TAG_SIZE; j++)
            g_text_cache.slots[i].tag[j] = state->data.slots[i].tag[j];
    }
}

static void termina_menu_draw_edit_prompt(uint8_t row)
{
    render_draw_text(11u, row, "B");
    render_draw_text(12u, row, ":");
    render_draw_text(13u, row, " EDIT");
}

static void termina_menu_draw_tag(termina_menu_state_t *state,
    uint8_t score_count)
{
    char letter[2u] = {0};
    uint8_t i = 0u;
    uint8_t prompt_row = (uint8_t)(11u + score_count);
    uint8_t tag_row = (uint8_t)(prompt_row + 1u);

    termina_menu_draw_edit_prompt(prompt_row);
    for (i = 0u; i < TERMINA_TAG_SIZE; i++) {
        render_draw_text((uint8_t)(11u + (i << 1u)), tag_row,
            state->editing_tag && i == state->selected_tag_char ? ">" : " ");
        letter[0] = state->data.current_tag[i];
        render_draw_text((uint8_t)(12u + (i << 1u)), tag_row, letter);
    }
}

static uint8_t termina_menu_draw_leaderboard(termina_menu_state_t *state)
{
    termina_save_slot_t sorted[TERMINA_LEADERBOARD_ENTRY_COUNT];
    termina_save_slot_t temp;
    char line[8u];
    uint8_t i = 0u;
    uint8_t j = 0u;
    uint8_t displayed = 0u;

    if (!state)
        return 0u;
    for (i = 0u; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++)
        sorted[i] = state->data.slots[i];
    for (i = 0u; i < (uint8_t)(TERMINA_LEADERBOARD_ENTRY_COUNT - 1u); i++) {
        for (j = 0u;
            j < (uint8_t)(TERMINA_LEADERBOARD_ENTRY_COUNT - i - 1u);
            j++) {
            if (sorted[j].wave < sorted[(uint8_t)(j + 1u)].wave) {
                temp = sorted[j];
                sorted[j] = sorted[(uint8_t)(j + 1u)];
                sorted[(uint8_t)(j + 1u)] = temp;
            }
        }
    }
    if (sorted[0].wave == 0u)
        return 0u;
    line[3] = ' ';
    line[7] = '\0';
    for (i = 0u; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++) {
        if (sorted[i].wave == 0u)
            continue;
        termina_menu_write_u8(line, 0u, sorted[i].wave);
        line[4] = sorted[i].tag[0];
        line[5] = sorted[i].tag[1];
        line[6] = sorted[i].tag[2];
        render_clear_text(11u, (uint8_t)(10u + displayed), 7u);
        render_draw_text(11u, (uint8_t)(10u + displayed), line);
        displayed++;
    }
    return displayed;
}

static void termina_menu_draw_cached(termina_menu_state_t *state)
{
    uint8_t score_count = 0u;
    uint8_t i = 0u;

    if (!termina_menu_dirty(state))
        return;
    termina_menu_draw_options(state);
    score_count = termina_menu_draw_leaderboard(state);
    if (g_text_cache.ready && score_count < g_text_cache.score_count) {
        for (i = score_count; i < g_text_cache.score_count; i++)
            render_clear_text(11u, (uint8_t)(10u + i), 7u);
    }
    termina_menu_draw_tag(state, score_count);
    termina_menu_save_cache(state, score_count);
}

void termina_menu_scene_ctor(termina_menu_state_t *state)
{
    uint16_t out_size = 0u;

    if (!state)
        return;
    if (memory_load_data(TERMINA_GAME_NAME, &state->data,
        (uint16_t)sizeof(state->data), &out_size) == false ||
        out_size != sizeof(state->data))
        termina_menu_set_default_save(&state->data);
    termina_menu_sanitize_current_tag(&state->data);
    state->initialized = true;
    state->quit_requested = false;
    state->game_requested = false;
    state->editing_tag = false;
    state->selected_option = TERMINA_MENU_NEW_GAME;
    state->selected_tag_char = 0u;
    g_text_cache.ready = false;
    g_video_ready = false;
    termina_menu_scene_render(state);
}

void termina_menu_scene_dtor(termina_menu_state_t *state)
{
    if (!state)
        return;
    HIDE_SPRITES;
    g_text_cache.ready = false;
    g_video_ready = false;
    state->initialized = false;
}

void termina_menu_scene_render(termina_menu_state_t *state)
{
    static uint8_t adjusted_map[TERMINA_MENU_BG_MAP_WIDTH *
        TERMINA_MENU_BG_MAP_HEIGHT];

    if (!state || !state->initialized)
        return;
    if (!g_video_ready) {
        for (uint16_t i = 0u; i < (TERMINA_MENU_BG_MAP_WIDTH *
            TERMINA_MENU_BG_MAP_HEIGHT); i++) {
            adjusted_map[i] = (uint8_t)(g_termina_menu_bg_map[i] -
                TERMINA_MENU_GENERATED_TILE_START + TERMINA_MENU_BG_TILE_START);
        }
        BGP_REG = 0xE4;
        OBP0_REG = 0xE4;
        OBP1_REG = 0xE4;
        vsync();
        DISPLAY_OFF;
        set_bkg_data(0u, 1u, g_blank_bg_tile);
        render_reload_custom_font(NULL);
        set_bkg_data(TERMINA_MENU_BG_TILE_START, TERMINA_MENU_BG_TILE_COUNT,
            g_termina_menu_bg_tiles);
        set_bkg_tiles(0u, 0u, TERMINA_MENU_BG_MAP_WIDTH,
            TERMINA_MENU_BG_MAP_HEIGHT, adjusted_map);
        DISPLAY_ON;
        SHOW_BKG;
        HIDE_SPRITES;
        g_video_ready = true;
        g_text_cache.ready = false;
    }
    termina_menu_draw_cached(state);
}
