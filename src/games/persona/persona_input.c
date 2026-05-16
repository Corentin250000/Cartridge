/*
** EPITECH PROJECT, 2026
** persona_input.c
** File description:
** Player input handling for Persona
*/

/**
 * @file persona_input.c
 * @brief Persona battle and intro input handling.
 */

#include "persona_game.h"
static uint8_t persona_wrap_prev(uint8_t value, uint8_t count)
{
    if (count == 0u)
        return 0u;
    return (value == 0u) ? (uint8_t)(count - 1u) : (uint8_t)(value - 1u);
}

static uint8_t persona_wrap_next(uint8_t value, uint8_t count)
{
    if (count == 0u)
        return 0u;
    return (uint8_t)((value + 1u) % count);
}

static void persona_update_selection(uint8_t *value, uint8_t count,
    input_t *input)
{
    if (!value || !input || count == 0u)
        return;
    if (input_pressed(input, J_UP))
        *value = persona_wrap_prev(*value, count);
    if (input_pressed(input, J_DOWN))
        *value = persona_wrap_next(*value, count);
}

static bool persona_spell_slot_available(const battle_state_t *battle,
    uint8_t slot)
{
    spell_id_t spell = SPELL_NONE;

    if (!battle || slot >= PERSONA_SPELL_SLOT_COUNT)
        return false;
    spell = g_personas[battle->player.persona_idx].spells[slot];
    return spell != SPELL_NONE && spell < SPELL_COUNT;
}

static uint8_t persona_first_spell_slot(const battle_state_t *battle)
{
    for (uint8_t i = 0u; i < PERSONA_SPELL_SLOT_COUNT; i++) {
        if (persona_spell_slot_available(battle, i))
            return i;
    }
    return 0u;
}

static void persona_update_spell_selection(battle_state_t *battle,
    input_t *input)
{
    if (!battle || !input)
        return;
    if (!persona_spell_slot_available(battle, battle->spell_idx))
        battle->spell_idx = persona_first_spell_slot(battle);
    if (input_pressed(input, J_UP)) {
        for (uint8_t i = 0u; i < PERSONA_SPELL_SLOT_COUNT; i++) {
            battle->spell_idx = persona_wrap_prev(battle->spell_idx,
                PERSONA_SPELL_SLOT_COUNT);
            if (persona_spell_slot_available(battle, battle->spell_idx))
                return;
        }
    }
    if (input_pressed(input, J_DOWN)) {
        for (uint8_t i = 0u; i < PERSONA_SPELL_SLOT_COUNT; i++) {
            battle->spell_idx = persona_wrap_next(battle->spell_idx,
                PERSONA_SPELL_SLOT_COUNT);
            if (persona_spell_slot_available(battle, battle->spell_idx))
                return;
        }
    }
}

static void persona_handle_root_menu(battle_state_t *battle, input_t *input,
    persona_state_t *state)
{
    persona_update_selection(&battle->menu_idx, PERSONA_ACTION_COUNT, input);

    if (!input_pressed(input, J_A))
        return;

    switch (battle->menu_idx) {
        case 0u:
            persona_player_attack(battle, state);
            break;
        case 1u:
            battle->in_persona_menu = true;
            battle->menu_idx = battle->player.persona_idx;
            break;
        case 2u:
            battle->in_spell_menu = true;
            battle->spell_idx = persona_first_spell_slot(battle);
            break;
        case 3u:
            battle->in_item_menu = true;
            break;
        case 4u:
            battle->guarding = true;
            persona_reset_affinity_feedback(battle);
            persona_set_message(state, "YOU", "Guard");
            persona_queue_enemy_turn(battle);
            break;
        default:
            break;
    }
}

static void persona_handle_persona_menu(battle_state_t *battle, input_t *input,
    persona_state_t *state)
{
    if (input_pressed(input, J_B)) {
        battle->in_persona_menu = false;
        battle->menu_idx = 1u;
        return;
    }
    persona_update_selection(&battle->menu_idx, PERSONA_COUNT, input);
    if (input_pressed(input, J_A))
        persona_switch_current(battle, state);
}

static void persona_handle_spell_menu(battle_state_t *battle, input_t *input,
    persona_state_t *state)
{
    if (input_pressed(input, J_B)) {
        battle->in_spell_menu = false;
        return;
    }
    persona_update_spell_selection(battle, input);
    if (input_pressed(input, J_A))
        persona_player_spell(battle, state);
}

static void persona_handle_item_menu(battle_state_t *battle, input_t *input,
    persona_state_t *state)
{
    if (input_pressed(input, J_B)) {
        battle->in_item_menu = false;
        return;
    }
    persona_update_selection(&battle->item_idx, PERSONA_ITEM_COUNT, input);
    if (input_pressed(input, J_A))
        persona_player_item(battle, state);
}

static void persona_handle_menu_input(battle_state_t *battle, input_t *input,
    persona_state_t *state)
{
    if (battle->in_persona_menu)
        persona_handle_persona_menu(battle, input, state);
    else if (battle->in_spell_menu)
        persona_handle_spell_menu(battle, input, state);
    else if (battle->in_item_menu)
        persona_handle_item_menu(battle, input, state);
    else
        persona_handle_root_menu(battle, input, state);
}

void persona_handle_input(battle_state_t *battle, input_t *input,
    persona_state_t *state)
{
    if (!battle || !input || !state)
        return;
    if (!battle->player_turn || !battle->in_fight || battle->enemy_turn_pending)
        return;
    if (input_pressed(input, J_START)) {
        state->request_menu = true;
        return;
    }

    persona_handle_menu_input(battle, input, state);
}

void persona_handle_intro_input(persona_state_t *state, input_t *input)
{
    uint8_t intro_max = 0u;
    bool advance = false;

    if (!state || !input)
        return;
    if (input_pressed(input, J_START)) {
        state->request_menu = true;
        return;
    }
    if (!input_pressed(input, J_A))
        return;
    intro_max = persona_intro_length(state->intro_step);
    if (!render_typewriter_done(&state->intro_writer, intro_max)) {
        render_typewriter_finish(&state->intro_writer, intro_max);
    } else if ((uint8_t)(state->intro_step + 1u) >= PERSONA_INTRO_STEP_COUNT) {
        state->intro_active = false;
        state->intro_step = 0u;
    } else {
        state->intro_step++;
        advance = true;
    }
    if (state->intro_active && advance) {
        intro_max = persona_intro_length(state->intro_step);
        render_typewriter_reset(&state->intro_writer, PERSONA_INTRO_CHAR_DELAY);
        if (intro_max > 0u)
            state->intro_writer.revealed = 1u;
    }
}
