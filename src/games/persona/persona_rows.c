/*
** EPITECH PROJECT, 2026
** persona_rows.c
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_rows.c
 * @brief Persona text row staging and flushing helpers.
 */

#include <gb/gb.h>
#include <string.h>
#include "persona_game.h"
#include "render.h"

char g_rows[PERSONA_ROW_COUNT][PERSONA_ROW_WIDTH + 1u];
static char g_last_rows[PERSONA_ROW_COUNT][PERSONA_ROW_WIDTH + 1u];
static bool g_row_cache_ready = false;
static uint8_t g_row_tiles[PERSONA_ROW_WIDTH];

void persona_reset_rows(void)
{
    for (uint8_t row = 0u; row < PERSONA_ROW_COUNT; row++) {
        memset(g_rows[row], ' ', PERSONA_ROW_WIDTH);
        g_rows[row][PERSONA_ROW_WIDTH] = '\0';
    }
}

void persona_reset_row_cache(void)
{
    for (uint8_t row = 0u; row < PERSONA_ROW_COUNT; row++)
        memset(g_last_rows[row], 0, sizeof(g_last_rows[row]));
    g_row_cache_ready = true;
}

bool persona_is_row_cache_ready(void)
{
    return g_row_cache_ready;
}

void persona_copy(char *line, uint8_t pos, const char *text, uint8_t max)
{
    for (uint8_t i = 0u; text[i] != '\0' && i < max && pos + i < PERSONA_ROW_WIDTH; i++)
        line[pos + i] = text[i];
}

static void persona_write_u8(char *line, uint8_t pos, uint8_t value)
{
    line[pos] = (char)('0' + (value / 100u));
    line[pos + 1u] = (char)('0' + ((value / 10u) % 10u));
    line[pos + 2u] = (char)('0' + (value % 10u));
}

void persona_write_u2(char *line, uint8_t pos, uint8_t value)
{
    line[pos] = (char)('0' + ((value / 10u) % 10u));
    line[pos + 1u] = (char)('0' + (value % 10u));
}

void persona_flush_rows(void)
{
    for (uint8_t row = 0u; row < PERSONA_ROW_COUNT; row++) {
        if (!g_row_cache_ready ||
            memcmp(g_rows[row], g_last_rows[row], PERSONA_ROW_WIDTH + 1u) != 0) {
            memcpy(g_last_rows[row], g_rows[row], PERSONA_ROW_WIDTH + 1u);
            if (row < PERSONA_MENU_SEPARATOR_ROW) {
                for (uint8_t col = 0u; col < PERSONA_ROW_WIDTH; col++) {
                    if (g_rows[row][col] == ' ')
                        g_row_tiles[col] = persona_bg_tile_at(col, row);
                    else
                        g_row_tiles[col] = render_custom_font_tile_for_char(g_rows[row][col]);
                }
                set_bkg_tiles(0u, row, PERSONA_ROW_WIDTH, 1u, g_row_tiles);
            } else {
                render_draw_text(0u, row, g_rows[row]);
            }
        }
    }
}

void persona_draw_enemy_block(const persona_state_t *state)
{
    if (!state)
        return;
    const battle_entity_t *enemy = &state->battle.enemy;

    persona_copy(g_rows[PERSONA_ENEMY_NAME_ROW], 1u, g_personas[enemy->persona_idx].name, 10u);
    persona_copy(g_rows[PERSONA_ENEMY_HP_ROW], 1u, "HP", 2u);
    persona_write_u8(g_rows[PERSONA_ENEMY_HP_ROW], 4u, enemy->hp);
    persona_copy(g_rows[PERSONA_ENEMY_SP_ROW], 1u, "SP", 2u);
    persona_write_u8(g_rows[PERSONA_ENEMY_SP_ROW], 4u, enemy->sp);
}

void persona_draw_player_stats(const persona_state_t *state)
{
    if (!state)
        return;
    persona_copy(g_rows[PERSONA_PLAYER_HP_ROW], 1u, "HP", 2u);
    persona_write_u8(g_rows[PERSONA_PLAYER_HP_ROW], 4u, state->battle.player.hp);
    persona_copy(g_rows[PERSONA_PLAYER_SP_ROW], 1u, "SP", 2u);
    persona_write_u8(g_rows[PERSONA_PLAYER_SP_ROW], 4u, state->battle.player.sp);
    persona_copy(g_rows[PERSONA_PLAYER_LEVEL_ROW], 1u, "LV", 2u);
    persona_write_u2(g_rows[PERSONA_PLAYER_LEVEL_ROW], 4u, state->data.current_fight_idx + 1u);
    persona_copy(g_rows[PERSONA_PLAYER_PERSONA_ROW], 1u, g_personas[state->battle.player.persona_idx].name, 9u);
}

void persona_draw_message(const persona_state_t *state)
{
    if (!state)
        return;
    if (state->message[0] == '\0')
        return;
    persona_copy(g_rows[PERSONA_MESSAGE_ROW], 1u, state->message, PERSONA_MESSAGE_MAX);
}

void persona_draw_affinity(const persona_state_t *state)
{
    const char *label = NULL;
    uint8_t row = 0u;
    uint8_t col = 0u;

    if (!state)
        return;
    if (state->battle.last_affinity == 0)
        return;
    label = state->battle.last_affinity < 0 ? "WEAK" : "RESIST";
    if (state->battle.last_affinity_is_player) {
        row = PERSONA_PLAYER_AFFINITY_ROW;
        col = PERSONA_PLAYER_AFFINITY_COL;
    } else {
        row = PERSONA_ENEMY_AFFINITY_ROW;
        col = PERSONA_ENEMY_AFFINITY_COL;
    }
    persona_copy(g_rows[row], col, label, 6u);
}
