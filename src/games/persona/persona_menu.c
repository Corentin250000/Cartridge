/*
** EPITECH PROJECT, 2026
** persona_menu.c
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_menu.c
 * @brief Persona combat menu and intro panel row composition.
 */

#include "persona_game.h"

static const char *const g_action_names[PERSONA_ACTION_COUNT] = {
    "ATK",
    "PERS",
    "SKILL",
    "ITEM",
    "GUARD"
};

static const char *const g_item_names[PERSONA_ITEM_COUNT] = {
    "POT",
    "SOUL",
    "BPOT",
    "BSP"
};

static const char *const g_intro_text[PERSONA_INTRO_STEP_COUNT][PERSONA_INTRO_LINE_COUNT] = {
    {"WELCOME TO THE    ", "VELVET ROOM.      ", "A PLACE BETWEEN   ", "DREAM & REALITY  ."},
    {"YOU ARE HERE TO   ", "FACE YOUR OWN     ", "REHABILITATION    ", "AND FREEDOM      ."},
    {"YOUR SOUL IS      ", "BOUND IN CHAINS   ", "PROVE YOUR WORTH  ", "TO BREAK THEM    ."},
    {"I AM IGOR...      ", "YOUR HOST HERE.   ", "WELCOME, MY       ", "DEAR INMATE...   ."},
    {"YOU ACCEPTED      ", "THE CONTRACT      ", "NOW FULFILL YOUR  ", "SENTENCE HERE    ."},
    {"AWAKEN YOUR       ", "PERSONA NOW.      ", "THE TRIAL OF      ", "HEART BEGINS     ."},
};


uint8_t persona_intro_length(uint8_t step)
{
    size_t len = 0u;

    if (step >= PERSONA_INTRO_STEP_COUNT)
        return 0u;
    for (uint8_t i = 0u; i < PERSONA_INTRO_LINE_COUNT; i++)
        len += strlen(g_intro_text[step][i]);
    if (len > 255u)
        return 255u;
    return (uint8_t)len;
}

static bool persona_show_menu_cursor(const persona_state_t *state)
{
    if (!state)
        return false;
    if (state->battle.anim_timer > 0u)
        return false;
    if (state->battle.turn_delay_timer > 0u)
        return false;
    if (state->battle.enemy_turn_pending)
        return false;
    return true;
}

static void persona_draw_menu_item(uint8_t row, bool selected,
    const char *label, uint8_t label_len)
{
    g_rows[row][PERSONA_MENU_SEL_COL] = selected ? '>' : ' ';
    persona_copy(g_rows[row], PERSONA_MENU_TEXT_COL, label, label_len);
}

static void persona_clear_menu_rows(void)
{
    for (uint8_t row = PERSONA_MENU_SEPARATOR_ROW; row < PERSONA_ROW_COUNT; row++) {
        for (uint8_t col = PERSONA_MENU_SEL_COL; col < PERSONA_ROW_WIDTH; col++)
            g_rows[row][col] = ' ';
    }
}

static void persona_draw_intro_panel(const persona_state_t *state)
{
    uint8_t step = 0u;
    char *rows[PERSONA_INTRO_LINE_COUNT] = {NULL};

    if (!state)
        return;
    persona_clear_menu_rows();
    step = state->intro_step;
    if (step >= PERSONA_INTRO_STEP_COUNT)
        step = (uint8_t)(PERSONA_INTRO_STEP_COUNT - 1u);
    for (uint8_t i = 0u; i < PERSONA_INTRO_LINE_COUNT; i++) {
        rows[i] = g_rows[(uint8_t)(PERSONA_MENU_START_ROW + i)];
    }
    render_typewriter_draw_centered_lines(rows, PERSONA_ROW_WIDTH,
        g_intro_text[step], PERSONA_INTRO_LINE_COUNT, &state->intro_writer);
}

static void persona_draw_root_menu_panel(const persona_state_t *state)
{
    persona_clear_menu_rows();
    for (uint8_t i = 0u; i < PERSONA_ACTION_COUNT; i++) {
        uint8_t row = (uint8_t)(PERSONA_MENU_START_ROW + i);
        bool selected = (state->battle.menu_idx == i) && persona_show_menu_cursor(state);
        persona_draw_menu_item(row, selected, g_action_names[i], 5u);
    }
}

static void persona_draw_persona_menu(const persona_state_t *state)
{
    uint8_t visible = (uint8_t)(PERSONA_MENU_BACK_ROW - PERSONA_MENU_START_ROW);
    uint8_t first = (uint8_t)((state->battle.menu_idx / visible) * visible);

    persona_clear_menu_rows();
    for (uint8_t i = 0u; i < visible; i++) {
        uint8_t idx = (uint8_t)(first + i);
        uint8_t row = (uint8_t)(PERSONA_MENU_START_ROW + i);
        bool selected = (state->battle.menu_idx == idx) && persona_show_menu_cursor(state);
        bool unlocked = false;
        const char *label = "LOCKED";
        uint8_t label_len = 6u;

        if (idx >= PERSONA_COUNT)
            continue;
        unlocked = (state->data.unlocked_personas & (uint16_t)(1u << idx)) != 0u;
        if (unlocked) {
            label = g_personas[idx].name;
            label_len = 8u;
        }
        persona_draw_menu_item(row, selected, label, label_len);
    }
    persona_copy(g_rows[PERSONA_MENU_BACK_ROW], PERSONA_MENU_BACK_COL, "B:BACK", 6u);
}

static void persona_draw_spell_menu(const persona_state_t *state)
{
    persona_clear_menu_rows();
    for (uint8_t i = 0u; i < PERSONA_SPELL_SLOT_COUNT; i++) {
        uint8_t row = (uint8_t)(PERSONA_MENU_START_ROW + i);
        spell_id_t spell = g_personas[state->battle.player.persona_idx].spells[i];
        bool selected = (state->battle.spell_idx == i) && persona_show_menu_cursor(state);

        persona_draw_menu_item(row, selected,
            spell == SPELL_NONE || spell >= SPELL_COUNT ? "NONE" : g_spells[spell].name, 5u);
        if (spell < SPELL_COUNT) {
            persona_copy(g_rows[row], (uint8_t)(PERSONA_MENU_TEXT_COL + 5u), "C", 1u);
            persona_write_u2(g_rows[row], (uint8_t)(PERSONA_MENU_TEXT_COL + 6u), g_spells[spell].cost);
        }
    }
    persona_copy(g_rows[(uint8_t)(PERSONA_MENU_START_ROW + PERSONA_SPELL_SLOT_COUNT - 1u)], 
        PERSONA_MENU_BACK_COL, "B:BACK", 6u);
}

static void persona_draw_item_menu(const persona_state_t *state)
{
    persona_clear_menu_rows();
    for (uint8_t i = 0u; i < PERSONA_ITEM_COUNT; i++) {
        uint8_t row = (uint8_t)(PERSONA_MENU_START_ROW + i);
        bool selected = (state->battle.item_idx == i) && persona_show_menu_cursor(state);

        persona_draw_menu_item(row, selected, g_item_names[i], 4u);
        g_rows[row][(uint8_t)(PERSONA_MENU_TEXT_COL + 5u)] = 'x';
        persona_write_u2(g_rows[row], (uint8_t)(PERSONA_MENU_TEXT_COL + 6u), state->data.items[i]);
    }
    persona_copy(g_rows[PERSONA_MENU_BACK_ROW], PERSONA_MENU_BACK_COL, "B:BACK", 6u);
}

void persona_draw_menu(const persona_state_t *state)
{
    if (!state)
        return;
    if (state->intro_active) {
        persona_draw_intro_panel(state);
        return;
    }
    if (!state->battle.in_fight) {
        persona_clear_menu_rows();
        if (state->data.current_fight_idx >= PERSONA_FIGHT_COUNT) {
            persona_copy(g_rows[12], PERSONA_MENU_X, "A:MENU", 6u);
            persona_copy(g_rows[13], PERSONA_MENU_X, "You Win", 7u);
        } else {
            persona_copy(g_rows[12], PERSONA_MENU_X, "A:START", 7u);
        }
        return;
    }
    if (state->battle.in_persona_menu)
        return persona_draw_persona_menu(state);
    if (state->battle.in_spell_menu)
        return persona_draw_spell_menu(state);
    if (state->battle.in_item_menu)
        return persona_draw_item_menu(state);
    persona_draw_root_menu_panel(state);
}
