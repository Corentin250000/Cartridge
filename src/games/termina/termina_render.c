/*
** EPITECH PROJECT, 2026
** termina_render.c
** File description:
** Cartridge_mirror
*/

/**
 * @file termina_render.c
 * @brief Termina menu/combat video setup and frame rendering.
 */

#include <gb/gb.h>
#include <string.h>
#include "termina_game.h"
#include "termina_menu_data.h"
#include "render.h"
#include "memory.h"

#define TERMINA_ENEMY_START_X ((uint8_t)112u)
#define TERMINA_ENEMY_START_Y ((uint8_t)24u)
#define TERMINA_PLAYER_START_X ((uint8_t)16u)
#define TERMINA_PLAYER_START_Y ((uint8_t)48u)
#define TERMINA_PLAYER_TILE_START \
    ((uint8_t)(CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT))
#define TERMINA_ENEMY_TILE_START \
    ((uint8_t)(TERMINA_PLAYER_TILE_START + TERMINA_ENEMY_TILE_COUNT))
#define TERMINA_TEXT_WIDTH ((uint8_t)20u)
#define TERMINA_VIDEO_NONE ((uint8_t)0u)
#define TERMINA_VIDEO_MENU ((uint8_t)1u)
#define TERMINA_VIDEO_COMBAT ((uint8_t)2u)
#define TERMINA_MENU_COLON_TILE ((uint8_t)247u)
#define TERMINA_HARDWARE_SPRITE_COUNT ((uint8_t)40u)
#define TERMINA_PLAYER_SPRITE_START ((uint8_t)0u)
#define TERMINA_ENEMY_SPRITE_START \
    ((uint8_t)(TERMINA_PLAYER_SPRITE_START + TERMINA_PLAYER_SPRITE_COUNT))
#define TERMINA_USED_SPRITE_COUNT \
    ((uint8_t)(TERMINA_ENEMY_SPRITE_START + TERMINA_ENEMY_SPRITE_COUNT))
#define TERMINA_ACTOR_TILE_COLS ((uint8_t)4u)
#define TERMINA_ACTOR_TILE_PAIR_ROWS ((uint8_t)4u)

static const unsigned char g_blank_bg_tile[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static const unsigned char g_colon_tile[] = {
    0x00, 0x00, 0x18, 0x18,
    0x18, 0x18, 0x00, 0x00,
    0x18, 0x18, 0x18, 0x18,
    0x00, 0x00, 0x00, 0x00
};

static const uint8_t g_henry_tiles[TERMINA_ENEMY_TILE_COUNT * 16u] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x01, 0x06, 0x07, 0x04, 0x07, 0x00, 0x07,
    0x00, 0x07, 0x02, 0x07, 0x02, 0x07, 0x04, 0x07,
    0x20, 0x20, 0xD0, 0xF0, 0xB8, 0x78, 0xF8, 0x70,
    0x68, 0x98, 0xF0, 0x18, 0x78, 0xD8, 0xE0, 0x10,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x06, 0x07, 0x00, 0x07, 0x3D, 0x3E, 0x0F, 0x7A,
    0xCF, 0x38, 0xC6, 0x3F, 0xC3, 0x3F, 0x87, 0x7F,
    0xF0, 0x10, 0x60, 0x90, 0xEC, 0xFC, 0x3A, 0xEF,
    0xE1, 0x1E, 0xA3, 0x5C, 0xE1, 0xFE, 0x09, 0xFE,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0xC0, 0x40, 0x80, 0x40, 0x40, 0x80, 0x40, 0x80,
    0x00, 0x00, 0x01, 0x01, 0x01, 0x01, 0x01, 0x01,
    0x00, 0x01, 0x01, 0x00, 0x02, 0x03, 0x03, 0x02,
    0xC5, 0x3F, 0xC0, 0x3F, 0xE0, 0x3F, 0xF0, 0x3F,
    0xBA, 0x7F, 0xBF, 0xFF, 0x7F, 0xBF, 0x39, 0xFF,
    0x95, 0xFE, 0x97, 0xFE, 0x0F, 0xFF, 0x9F, 0xFF,
    0xDF, 0xFF, 0xFD, 0xFD, 0xFC, 0xFC, 0xBC, 0xFC,
    0xE0, 0x20, 0xE0, 0x20, 0xE0, 0x20, 0xC0, 0x20,
    0xD0, 0x30, 0x50, 0xB0, 0x30, 0xD0, 0x70, 0x90,
    0x01, 0x02, 0x02, 0x01, 0x03, 0x00, 0x03, 0x02,
    0x07, 0x04, 0x07, 0x04, 0x01, 0x07, 0x07, 0x07,
    0x21, 0xFF, 0x11, 0xDF, 0x5F, 0xDF, 0x3F, 0xBF,
    0xFE, 0xFF, 0xFE, 0x7F, 0xBF, 0xBF, 0xB8, 0xBF,
    0x9C, 0xFC, 0x9C, 0xFC, 0xFC, 0xFC, 0xFC, 0xFC,
    0xFC, 0xFC, 0xFC, 0xFC, 0xFC, 0xFC, 0xBC, 0xFC,
    0xF0, 0x90, 0xF0, 0x90, 0xF0, 0x90, 0xE0, 0x90,
    0xE0, 0x90, 0x90, 0xF0, 0x60, 0x10, 0xB0, 0xF0,
    0x0C, 0x0F, 0x00, 0x03, 0x0A, 0x0E, 0x28, 0x24,
    0x34, 0x2C, 0x3C, 0x0C, 0x68, 0x08, 0xC0, 0x40,
    0xBB, 0xBF, 0x37, 0x3F, 0x27, 0x3F, 0x27, 0x3F,
    0x27, 0x3F, 0x27, 0x3F, 0x26, 0x3E, 0x26, 0x3E,
    0xFC, 0xFC, 0xFC, 0xFC, 0xED, 0xFD, 0xCC, 0xFC,
    0x66, 0x7E, 0x64, 0x7C, 0x66, 0x7E, 0x76, 0x7E,
    0x70, 0x10, 0xB8, 0xD8, 0x80, 0xA0, 0x90, 0x90,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x6E, 0x7E, 0x66, 0x7E, 0x6E, 0x7E, 0x7E, 0x7E,
    0x3E, 0x3E, 0x3E, 0x3E, 0x3E, 0x3E, 0x3E, 0x3E,
    0x36, 0x3E, 0x3E, 0x3E, 0x1E, 0x1E, 0x1E, 0x1E,
    0x1E, 0x1E, 0x1E, 0x1E, 0x1F, 0x1F, 0x1F, 0x1F,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x3C, 0x3C, 0x3E, 0x3E, 0x3E, 0x3E, 0x3F, 0x3F,
    0x3F, 0x3F, 0x3E, 0x3E, 0x1E, 0x1E, 0x1E, 0x1E,
    0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F, 0x1F,
    0x0F, 0x0F, 0x1F, 0x1F, 0x0F, 0x0F, 0x0F, 0x0F,
    0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x80, 0x80, 0x80, 0x80,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x1B, 0x1B, 0x1F, 0x1F, 0x3F, 0x3F, 0x7F, 0x7F,
    0xFF, 0xFF, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00,
    0x0F, 0x0F, 0x07, 0x07, 0x07, 0x07, 0x03, 0x03,
    0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x80, 0x80, 0x80, 0x80, 0xE0, 0xE0, 0xE0, 0xE0,
    0x40, 0x40, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00
};

static const uint8_t g_player_tiles[TERMINA_ENEMY_TILE_COUNT * 16u] = {
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x01, 0x01, 0x05, 0x05, 0x03, 0x03,
    0x07, 0x07, 0x03, 0x03, 0x07, 0x07, 0x07, 0x07,
    0x00, 0x00, 0x50, 0x50, 0xF8, 0xF8, 0x7C, 0xFC,
    0xFC, 0xFC, 0xFC, 0xFC, 0x7E, 0xFE, 0xBC, 0xBC,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x01,
    0x07, 0x0F, 0x1A, 0x1E, 0x22, 0x3F, 0x43, 0x7F,
    0x02, 0x7F, 0x80, 0xFF, 0x80, 0xFF, 0x00, 0xFF,
    0xDC, 0xDC, 0x10, 0x18, 0x18, 0xF8, 0x44, 0xFC,
    0x6F, 0xFF, 0x03, 0xFF, 0x00, 0xFF, 0x00, 0xFF,
    0x00, 0x00, 0x00, 0x00, 0x80, 0x00, 0x20, 0xE0,
    0xE0, 0xA0, 0x20, 0xE0, 0x00, 0x60, 0xA0, 0xE0,
    0x01, 0x01, 0x02, 0x03, 0x03, 0x03, 0x01, 0x01,
    0x01, 0x01, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x40, 0xFF, 0x42, 0xFF, 0xC6, 0xFF, 0xE2, 0xFF,
    0xF0, 0xFF, 0x6C, 0x7F, 0x7B, 0x7F, 0x37, 0x3F,
    0x00, 0xFF, 0x08, 0xFF, 0x08, 0xFF, 0x0C, 0xFF,
    0x1C, 0xFF, 0x0C, 0xFF, 0x5F, 0xFF, 0xDB, 0xFB,
    0xC0, 0xE0, 0xD0, 0xF0, 0xD0, 0xF0, 0x50, 0xF0,
    0x50, 0xF0, 0x10, 0xF0, 0x00, 0xE0, 0x20, 0xE0,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x36, 0x3F, 0x75, 0x7F, 0x7F, 0x7F, 0x41, 0x7F,
    0x84, 0xFF, 0x80, 0xFF, 0x80, 0xFF, 0x80, 0xFF,
    0xB9, 0xF9, 0x78, 0xF8, 0xF0, 0xF0, 0xB0, 0xF0,
    0x30, 0xF0, 0x18, 0xF8, 0x18, 0xF8, 0x18, 0xF8,
    0xE0, 0xE0, 0xC0, 0xC0, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x01, 0x01, 0x01, 0x01, 0x01, 0x01, 0x00, 0x01,
    0x03, 0x03, 0x01, 0x01, 0x02, 0x03, 0x03, 0x03,
    0x80, 0xFF, 0x80, 0xFF, 0x00, 0xFF, 0x18, 0xFF,
    0x03, 0xFF, 0xC1, 0xFF, 0x7F, 0xFF, 0x7A, 0xFA,
    0x18, 0xF8, 0x58, 0xF8, 0x08, 0xF8, 0x0C, 0xFC,
    0x0C, 0xFC, 0x0C, 0xFC, 0xBC, 0xFC, 0xFC, 0xFC,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x03, 0x03, 0x06, 0x07, 0x02, 0x03, 0x04, 0x07,
    0x07, 0x07, 0x05, 0x07, 0x04, 0x07, 0x04, 0x07,
    0x79, 0xF9, 0x78, 0xF8, 0x70, 0xF0, 0x70, 0xF0,
    0xD0, 0xF0, 0xE0, 0xE0, 0x70, 0xF0, 0x60, 0xE0,
    0xEC, 0xFC, 0x6E, 0x7E, 0xFC, 0xFE, 0x3E, 0x3E,
    0x37, 0x3F, 0x3F, 0x3F, 0x3F, 0x3F, 0x03, 0x1F,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0C, 0x0F, 0x08, 0x0F, 0x08, 0x0F, 0x19, 0x1F,
    0x39, 0x3F, 0x19, 0x1F, 0x19, 0x1F, 0x3B, 0x3F,
    0x60, 0xE0, 0xC0, 0xC0, 0xC0, 0xC0, 0x80, 0x80,
    0x80, 0x80, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x23, 0x3F, 0x11, 0x1F, 0x11, 0x1F, 0x11, 0x1F,
    0x11, 0x1F, 0x19, 0x1F, 0x09, 0x0F, 0x09, 0x0F,
    0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80, 0x80,
    0x17, 0x1F, 0x5C, 0x7E, 0x6E, 0x7E, 0x67, 0x7F,
    0x23, 0x3B, 0x3E, 0x3E, 0x10, 0x10, 0x20, 0x20,
    0x00, 0x00, 0x0F, 0x0F, 0xFF, 0xFF, 0xFF, 0xFF,
    0xFF, 0xFF, 0x00, 0x00, 0x00, 0x00, 0x00, 0x00,
    0x0D, 0x0F, 0xFF, 0xFF, 0xFD, 0xFF, 0xF9, 0xFF,
    0xF8, 0xFF, 0x1D, 0x1F, 0x01, 0x01, 0x01, 0x01,
    0x80, 0x80, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0, 0xC0,
    0xC0, 0xC0, 0xC0, 0xC0, 0x80, 0x80, 0x00, 0x00
};

static const char *g_action_labels[TERMINA_ACTION_COUNT] = {
    "ATTACK",
    "BLOCK",
    "DODGE",
    "LEAVE"
};

static const char *g_menu_labels[TERMINA_MENU_OPTION_COUNT] = {
    "NEW GAME",
    "LEAVE"
};

static const char *g_coin_labels[TERMINA_COIN_OPTION_COUNT] = {
    "HEAD",
    "TAIL"
};

static unsigned char g_blank_bg_map[20 * 18] = {0};
static uint8_t g_current_video = TERMINA_VIDEO_NONE;
static uint8_t g_last_text_mode = 0xFFu;
static uint8_t g_last_cursor = 0xFFu;
static uint8_t g_last_enemy_hp = 0xFFu;
static uint8_t g_last_player_hp = 0xFFu;
static uint8_t g_last_score = 0xFFu;
static const char *g_last_message = 0;
static const char *g_last_sub_message = 0;
static uint8_t g_menu_cache_ready = 0u;
static uint8_t g_last_menu_cursor = 0xFFu;
static uint8_t g_last_menu_editing_tag = 0xFFu;
static uint8_t g_last_menu_tag_char = 0xFFu;
static uint8_t g_last_menu_score_count = 0xFFu;
static char g_last_menu_tag[TERMINA_TAG_SIZE] = {0};
static termina_save_slot_t g_last_menu_slots[TERMINA_LEADERBOARD_ENTRY_COUNT];

static void termina_init_menu_video(void);
static void termina_init_combat_video(termina_state_t *state);

static void termina_invalidate_text(void)
{
    g_last_text_mode = 0xFFu;
    g_last_cursor = 0xFFu;
    g_last_enemy_hp = 0xFFu;
    g_last_player_hp = 0xFFu;
    g_last_score = 0xFFu;
    g_last_message = 0;
    g_last_sub_message = 0;
    g_menu_cache_ready = 0u;
}

static uint8_t termina_enemy_dead(termina_state_t *state)
{
    return state->enemy_hp == 0u;
}

static void termina_fill_line(char *line)
{
    uint8_t i = 0;

    for (i = 0; i < TERMINA_TEXT_WIDTH; i++)
        line[i] = ' ';
    line[TERMINA_TEXT_WIDTH] = '\0';
}

static void termina_copy_text(char *line, uint8_t offset, const char *text)
{
    uint8_t i = 0;

    if (!text)
        return;
    while (text[i] != '\0' && offset < TERMINA_TEXT_WIDTH) {
        line[offset] = text[i];
        offset++;
        i++;
    }
}

static void termina_write_u8(char *line, uint8_t offset, uint8_t value)
{
    uint8_t hundreds = 0;
    uint8_t tens = 0;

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

static void termina_set_default_save(termina_save_t *data)
{
    if (!data)
        return;
    memset(data, 0, sizeof(*data));
    data->current_tag[0] = 'A';
    data->current_tag[1] = 'B';
    data->current_tag[2] = 'C';
}

static void termina_sanitize_current_tag(termina_save_t *data)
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

static void termina_draw_score(termina_state_t *state)
{
    char line[TERMINA_TEXT_WIDTH + 1u];

    termina_fill_line(line);
    termina_copy_text(line, 0u, "WAVE ");
    termina_write_u8(line, 5u, state->score);
    render_draw_text(0u, 0u, line);
}

static void termina_draw_enemy_hp(termina_state_t *state)
{
    char line[4u];

    line[3] = '\0';
    termina_write_u8(line, 0u, state->enemy_hp);
    render_draw_text(14u, 10u, line);
}

static void termina_draw_result(termina_state_t *state)
{
    char line[TERMINA_TEXT_WIDTH + 1u];

    termina_fill_line(line);
    termina_copy_text(line, 0u, state->message);
    render_draw_text(0u, 13u, line);
    termina_fill_line(line);
    termina_copy_text(line, 0u, state->sub_message);
    render_draw_text(0u, 14u, line);
}

static void termina_draw_action_line(uint8_t row, uint8_t index, uint8_t cursor)
{
    char cursor_line[3u];

    cursor_line[0] = (index == cursor) ? '>' : ' ';
    cursor_line[1] = ' ';
    cursor_line[2] = '\0';
    render_draw_text(0u, row, cursor_line);
    render_draw_text(2u, row, g_action_labels[index]);
}

static void termina_draw_actions(termina_state_t *state)
{
    uint8_t i = 0;

    for (i = 0; i < TERMINA_ACTION_COUNT; i++)
        termina_draw_action_line((uint8_t)(14u + i), i, state->cursor);
}

static void termina_draw_menu_line(uint8_t row, uint8_t index, uint8_t cursor)
{
    char line[9u];

    line[0] = (index == cursor) ? '>' : ' ';
    line[1] = '\0';
    render_draw_text(10u, row, line);
    render_draw_text(11u, row, g_menu_labels[index]);
}

static void termina_draw_menu(termina_state_t *state)
{
    uint8_t i = 0;

    render_draw_text(12u, 1u, "TERMINA");
    for (i = 0; i < TERMINA_MENU_OPTION_COUNT; i++)
        termina_draw_menu_line((uint8_t)(4u + (i << 1u)), i,
            state->editing_tag ? 0xFFu : state->cursor);
}

static uint8_t termina_menu_save_dirty(termina_state_t *state)
{
    uint8_t i = 0;
    uint8_t j = 0;

    if (!g_menu_cache_ready)
        return 1u;
    for (i = 0; i < TERMINA_TAG_SIZE; i++) {
        if (g_last_menu_tag[i] != state->data.current_tag[i])
            return 1u;
    }
    for (i = 0; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++) {
        if (g_last_menu_slots[i].wave != state->data.slots[i].wave)
            return 1u;
        for (j = 0; j < TERMINA_TAG_SIZE; j++) {
            if (g_last_menu_slots[i].tag[j] != state->data.slots[i].tag[j])
                return 1u;
        }
    }
    return 0u;
}

static uint8_t termina_menu_dirty(termina_state_t *state)
{
    if (!state)
        return 0u;
    if (state->cursor != g_last_menu_cursor)
        return 1u;
    if ((uint8_t)state->editing_tag != g_last_menu_editing_tag)
        return 1u;
    if (state->selected_tag_char != g_last_menu_tag_char)
        return 1u;
    return termina_menu_save_dirty(state);
}

static void termina_save_menu_cache(termina_state_t *state, uint8_t score_count)
{
    uint8_t i = 0;
    uint8_t j = 0;

    if (!state)
        return;
    g_menu_cache_ready = 1u;
    g_last_menu_cursor = state->cursor;
    g_last_menu_editing_tag = (uint8_t)state->editing_tag;
    g_last_menu_tag_char = state->selected_tag_char;
    g_last_menu_score_count = score_count;
    for (i = 0; i < TERMINA_TAG_SIZE; i++)
        g_last_menu_tag[i] = state->data.current_tag[i];
    for (i = 0; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++) {
        g_last_menu_slots[i].wave = state->data.slots[i].wave;
        for (j = 0; j < TERMINA_TAG_SIZE; j++)
            g_last_menu_slots[i].tag[j] = state->data.slots[i].tag[j];
    }
}

static void termina_draw_edit_prompt(uint8_t row)
{
    uint8_t tile = TERMINA_MENU_COLON_TILE;

    render_draw_text(11u, row, "B");
    set_bkg_tiles(12u, row, 1u, 1u, &tile);
    render_draw_text(13u, row, " EDIT");
}

static void termina_draw_menu_tag(termina_state_t *state, uint8_t score_count)
{
    char letter[2u] = {0};
    uint8_t i = 0;
    uint8_t prompt_row = (uint8_t)(11u + score_count);
    uint8_t tag_row = (uint8_t)(prompt_row + 1u);

    termina_draw_edit_prompt(prompt_row);
    for (i = 0; i < TERMINA_TAG_SIZE; i++) {
        render_draw_text((uint8_t)(11u + (i << 1u)), tag_row,
            state->editing_tag && i == state->selected_tag_char ? ">" : " ");
        letter[0] = state->data.current_tag[i];
        render_draw_text((uint8_t)(12u + (i << 1u)), tag_row, letter);
    }
}

static uint8_t termina_draw_leaderboard(termina_state_t *state)
{
    termina_save_slot_t sorted[TERMINA_LEADERBOARD_ENTRY_COUNT];
    termina_save_slot_t temp;
    char line[8u];
    uint8_t i = 0;
    uint8_t j = 0;
    uint8_t displayed = 0u;

    if (!state)
        return 0u;
    for (i = 0; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++)
        sorted[i] = state->data.slots[i];
    for (i = 0; i < (uint8_t)(TERMINA_LEADERBOARD_ENTRY_COUNT - 1u); i++) {
        for (j = 0; j < (uint8_t)(TERMINA_LEADERBOARD_ENTRY_COUNT - i - 1u); j++) {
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
    for (i = 0; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++) {
        if (sorted[i].wave == 0u)
            continue;
        termina_write_u8(line, 0u, sorted[i].wave);
        line[4] = sorted[i].tag[0];
        line[5] = sorted[i].tag[1];
        line[6] = sorted[i].tag[2];
        render_clear_text(11u, (uint8_t)(10u + displayed), 7u);
        render_draw_text(11u, (uint8_t)(10u + displayed), line);
        displayed++;
    }
    return displayed;
}

static void termina_draw_menu_cached(termina_state_t *state)
{
    uint8_t score_count = 0;

    if (!termina_menu_dirty(state))
        return;
    termina_draw_menu(state);
    score_count = termina_draw_leaderboard(state);
    if (g_menu_cache_ready && score_count < g_last_menu_score_count) {
        for (uint8_t i = score_count; i < g_last_menu_score_count; i++)
            render_clear_text(11u, (uint8_t)(10u + i), 7u);
    }
    termina_draw_menu_tag(state, score_count);
    termina_save_menu_cache(state, score_count);
}

static void termina_draw_coinflip(termina_state_t *state)
{
    char line[TERMINA_TEXT_WIDTH + 1u];
    char cursor_line[3u];
    uint8_t i = 0;

    termina_fill_line(line);
    termina_copy_text(line, 0u, state->message);
    render_draw_text(0u, 13u, line);
    termina_fill_line(line);
    termina_copy_text(line, 0u, state->sub_message);
    render_draw_text(0u, 14u, line);
    for (i = 0; i < TERMINA_COIN_OPTION_COUNT; i++) {
        cursor_line[0] = (i == state->cursor) ? '>' : ' ';
        cursor_line[1] = ' ';
        cursor_line[2] = '\0';
        render_draw_text(0u, (uint8_t)(16u + i), cursor_line);
        render_draw_text(2u, (uint8_t)(16u + i), g_coin_labels[i]);
    }
}

static void termina_clear_bottom_rows(void)
{
    char line[TERMINA_TEXT_WIDTH + 1u];
    uint8_t row = 0;

    termina_fill_line(line);
    for (row = 12u; row < 18u; row++)
        render_draw_text(0u, row, line);
}

static void termina_draw_target(termina_state_t *state)
{
    char line[TERMINA_TEXT_WIDTH + 1u];

    termina_fill_line(line);
    termina_copy_text(line, 0u, "> HENRY");
    render_draw_text(0u, 13u, line);
    termina_fill_line(line);
    termina_copy_text(line, 0u, "MARCO HP ");
    termina_write_u8(line, 9u, state->player_hp);
    termina_copy_text(line, 12u, "/100");
    render_draw_text(0u, 15u, line);
}

static void termina_draw_end(termina_state_t *state)
{
    char line[TERMINA_TEXT_WIDTH + 1u];

    termina_fill_line(line);
    if (termina_enemy_dead(state))
        termina_copy_text(line, 5u, "YOU WIN");
    else
        termina_copy_text(line, 5u, "YOU DIED");
    render_draw_text(0u, 15u, line);
    termina_fill_line(line);
    termina_copy_text(line, 3u, state->sub_message);
    render_draw_text(0u, 16u, line);
}

typedef struct termina_actor_motion_s {
    int8_t shake_x;
    uint8_t idle_y;
} termina_actor_motion_t;

static int8_t termina_motion_shake(uint8_t timer, int8_t amount)
{
    if (timer == 0u)
        return 0;
    return (timer & 2u) ? amount : (int8_t)(-amount);
}

static void termina_get_actor_motion(termina_state_t *state, uint8_t hit_timer,
    uint8_t block_timer, termina_actor_motion_t *motion)
{
    motion->shake_x = 0;
    motion->idle_y = 0u;
    if (!state)
        return;
    if (hit_timer > 0u)
        motion->shake_x = termina_motion_shake(hit_timer, 2);
    else if (block_timer > 0u)
        motion->shake_x = termina_motion_shake(block_timer, 1);
    motion->idle_y = (state->anim_tick & 32u) ? 1u : 0u;
}

static uint8_t termina_actor_tile_id(uint8_t pair_row, uint8_t col,
    uint8_t bottom)
{
    return (uint8_t)((((uint8_t)(pair_row << 1u) + bottom) << 2u) + col);
}

static void termina_upload_actor_sprite_tiles(const uint8_t *source_tiles,
    uint8_t tile_start)
{
    uint8_t pair_row = 0u;
    uint8_t col = 0u;
    uint8_t pair_id = 0u;
    uint8_t top_tile = 0u;
    uint8_t bottom_tile = 0u;

    if (!source_tiles)
        return;
    for (pair_row = 0u; pair_row < TERMINA_ACTOR_TILE_PAIR_ROWS; pair_row++) {
        for (col = 0u; col < TERMINA_ACTOR_TILE_COLS; col++) {
            pair_id = (uint8_t)((pair_row << 2u) + col);
            top_tile = termina_actor_tile_id(pair_row, col, 0u);
            bottom_tile = termina_actor_tile_id(pair_row, col, 1u);
            set_sprite_data((uint8_t)(tile_start + (pair_id << 1u)), 1u,
                &source_tiles[(uint16_t)top_tile << 4u]);
            set_sprite_data((uint8_t)(tile_start + (pair_id << 1u) + 1u), 1u,
                &source_tiles[(uint16_t)bottom_tile << 4u]);
        }
    }
}

static void termina_hide_unused_sprites(void)
{
    uint8_t id = TERMINA_USED_SPRITE_COUNT;

    while (id < TERMINA_HARDWARE_SPRITE_COUNT) {
        move_sprite(id, 0u, 0u);
        id++;
    }
}

static void termina_move_actor_sprites(uint8_t sprite_start,
    uint8_t tile_start, uint8_t base_x, uint8_t base_y,
    termina_actor_motion_t *motion, uint8_t visible)
{
    uint8_t id = 0;
    uint8_t row = 0;
    uint8_t col = 0;
    uint8_t pair_id = 0u;

    for (row = 0u; row < TERMINA_ACTOR_TILE_PAIR_ROWS; row++) {
        for (col = 0; col < 4u; col++) {
            pair_id = (uint8_t)((row << 2u) + col);
            id = (uint8_t)(sprite_start + pair_id);
            set_sprite_tile(id, (uint8_t)(tile_start + (pair_id << 1u)));
            if (visible && motion) {
                move_sprite(id,
                    (uint8_t)(base_x + (col << 3u) + motion->shake_x),
                    (uint8_t)(base_y + (row << 4u) + motion->idle_y));
            } else {
                move_sprite(id, 0u, 0u);
            }
        }
    }
}

static void termina_update_combat_actors(termina_state_t *state)
{
    uint8_t enemy_visible = 0u;
    termina_actor_motion_t player_motion;
    termina_actor_motion_t enemy_motion;

    if (!state) {
        termina_move_actor_sprites(TERMINA_PLAYER_SPRITE_START,
            TERMINA_PLAYER_TILE_START, TERMINA_PLAYER_START_X,
            TERMINA_PLAYER_START_Y, NULL, 0u);
        termina_move_actor_sprites(TERMINA_ENEMY_SPRITE_START,
            TERMINA_ENEMY_TILE_START, TERMINA_ENEMY_START_X,
            TERMINA_ENEMY_START_Y, NULL, 0u);
        termina_hide_unused_sprites();
        return;
    }
    enemy_visible = !termina_enemy_dead(state);
    termina_get_actor_motion(state, state->player_hit_timer,
        state->player_block_timer, &player_motion);
    termina_get_actor_motion(state, state->enemy_hit_timer, 0u, &enemy_motion);
    termina_move_actor_sprites(TERMINA_PLAYER_SPRITE_START,
        TERMINA_PLAYER_TILE_START, TERMINA_PLAYER_START_X,
        TERMINA_PLAYER_START_Y, &player_motion, 1u);
    termina_move_actor_sprites(TERMINA_ENEMY_SPRITE_START,
        TERMINA_ENEMY_TILE_START, TERMINA_ENEMY_START_X,
        TERMINA_ENEMY_START_Y, &enemy_motion, enemy_visible);
    termina_hide_unused_sprites();
}

void termina_game_dtor(termina_state_t *state)
{
    if (!state)
        return;
    termina_update_combat_actors(NULL);
    termina_hide_unused_sprites();
    HIDE_SPRITES;
    g_current_video = TERMINA_VIDEO_NONE;
    state->initialized = false;
}

void termina_game_render(termina_state_t *state)
{
    uint8_t redraw_text = 0;
    uint8_t redraw_hp = 0;

    if (!state || !state->initialized)
        return;
    if (state->mode == TERMINA_MODE_MENU) {
        termina_init_menu_video();
        termina_draw_menu_cached(state);
        return;
    }
    termina_init_combat_video(state);
    redraw_hp = (state->enemy_hp != g_last_enemy_hp);
    redraw_text = (state->mode != g_last_text_mode ||
        state->cursor != g_last_cursor ||
        state->player_hp != g_last_player_hp ||
        state->score != g_last_score ||
        state->message != g_last_message ||
        state->sub_message != g_last_sub_message);
    if (state->score != g_last_score) {
        termina_draw_score(state);
        g_last_score = state->score;
    }
    if (redraw_hp) {
        termina_draw_enemy_hp(state);
        g_last_enemy_hp = state->enemy_hp;
    }
    if (!redraw_text) {
        termina_update_combat_actors(state);
        return;
    }
    if (state->mode != g_last_text_mode)
        termina_clear_bottom_rows();
    if (state->mode == TERMINA_MODE_TARGET)
        termina_draw_target(state);
    else if (state->mode == TERMINA_MODE_COINFLIP)
        termina_draw_coinflip(state);
    else if (state->mode == TERMINA_MODE_RESULT)
        termina_draw_result(state);
    else if (state->mode == TERMINA_MODE_END)
        termina_draw_end(state);
    else
        termina_draw_actions(state);
    g_last_text_mode = state->mode;
    g_last_cursor = state->cursor;
    g_last_enemy_hp = state->enemy_hp;
    g_last_player_hp = state->player_hp;
    g_last_score = state->score;
    g_last_message = state->message;
    g_last_sub_message = state->sub_message;
    termina_update_combat_actors(state);
}

static void termina_init_menu_video(void)
{
    if (g_current_video == TERMINA_VIDEO_MENU)
        return;
    BGP_REG = 0xE4;
    OBP0_REG = 0xE4;
    OBP1_REG = 0xE4;
    wait_vbl_done();
    DISPLAY_OFF;
    set_bkg_data(0, 1, g_blank_bg_tile);
    render_reload_custom_font(NULL);
    set_bkg_data(TERMINA_MENU_BG_TILE_START, TERMINA_MENU_BG_TILE_COUNT,
        g_termina_menu_bg_tiles);
    set_bkg_data(TERMINA_MENU_COLON_TILE, 1u, g_colon_tile);
    set_bkg_tiles(0, 0, TERMINA_MENU_BG_MAP_WIDTH, TERMINA_MENU_BG_MAP_HEIGHT,
        g_termina_menu_bg_map);
    termina_update_combat_actors(NULL);
    DISPLAY_ON;
    SHOW_BKG;
    HIDE_SPRITES;
    termina_invalidate_text();
    g_current_video = TERMINA_VIDEO_MENU;
}

static void termina_init_combat_video(termina_state_t *state)
{
    if (g_current_video == TERMINA_VIDEO_COMBAT)
        return;
    BGP_REG = 0xE4;
    OBP0_REG = 0xE4;
    OBP1_REG = 0xE4;
    SPRITES_8x16;
    wait_vbl_done();
    DISPLAY_OFF;
    set_bkg_data(0, 1, g_blank_bg_tile);
    render_reload_custom_font(NULL);
    set_bkg_tiles(0, 0, 20, 18, g_blank_bg_map);
    termina_upload_actor_sprite_tiles(g_player_tiles, TERMINA_PLAYER_TILE_START);
    termina_upload_actor_sprite_tiles(g_henry_tiles, TERMINA_ENEMY_TILE_START);
    termina_update_combat_actors(state);
    DISPLAY_ON;
    SHOW_BKG;
    SHOW_SPRITES;
    termina_invalidate_text();
    g_current_video = TERMINA_VIDEO_COMBAT;
}

void termina_game_ctor(termina_state_t *state)
{
    uint16_t out_size = 0u;

    if (!state)
        return;
    if (memory_load_data(TERMINA_GAME_NAME, &state->data,
        (uint16_t)sizeof(state->data), &out_size) == false ||
        out_size != sizeof(state->data))
        termina_set_default_save(&state->data);
    termina_sanitize_current_tag(&state->data);
    state->initialized = true;
    if (state->start_in_combat) {
        termina_game_start_combat(state);
    } else {
        termina_game_reset(state);
    }
    g_current_video = TERMINA_VIDEO_NONE;
    if (state->mode == TERMINA_MODE_MENU)
        termina_init_menu_video();
    else
        termina_init_combat_video(state);
}
