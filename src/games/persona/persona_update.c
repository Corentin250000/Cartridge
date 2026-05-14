/*
** EPITECH PROJECT, 2026
** persona_update.c
** File description:
** Turn resolution and update loop for Persona
*/

/**
 * @file persona_update.c
 * @brief Persona frame update, animation timers, and turn resolution.
 */

#include "persona_game.h"
#include "memory.h"

static attack_animation_t persona_anim_from_timer(uint8_t timer)
{
    if (timer > PERSONA_ATTACK_ANIM_CHARGE_END)
        return ATTACK_ANIM_CHARGE;
    if (timer > PERSONA_ATTACK_ANIM_STRIKE_END)
        return ATTACK_ANIM_STRIKE;
    return ATTACK_ANIM_RECOVER;
}

static void persona_update_animations(battle_state_t *battle)
{
    if (!battle)
        return;
    if (battle->anim_timer == 0u) {
        battle->player_anim = ATTACK_ANIM_NONE;
        battle->enemy_anim = ATTACK_ANIM_NONE;
        battle->action_is_enemy = false;
        return;
    }
    battle->anim_timer--;
    if (battle->action_is_enemy) {
        battle->enemy_anim = persona_anim_from_timer(battle->anim_timer);
        battle->player_anim = ATTACK_ANIM_HIT;
    } else {
        battle->player_anim = persona_anim_from_timer(battle->anim_timer);
        battle->enemy_anim = ATTACK_ANIM_HIT;
    }
}

static bool persona_try_start_next_fight(persona_state_t *state, battle_state_t *battle,
    input_t *input)
{
    if (state->data.current_fight_idx >= PERSONA_FIGHT_COUNT) {
        if (!state->win_ack_ready && input_released(input, J_A))
            state->win_ack_ready = true;
    }
    if (!input_pressed(input, J_A))
        return false;
    if (state->data.current_fight_idx >= PERSONA_FIGHT_COUNT)
        return false;
    persona_start_fight(state, battle);
    return true;
}

static void persona_resolve_turn(persona_state_t *state, battle_state_t *battle, input_t *input)
{
    if (battle->enemy_turn_pending && battle->anim_timer == 0u && battle->turn_delay_timer == 0u) {
        persona_enemy_turn(state);
        return;
    }
    if (battle->player_turn && !battle->enemy_turn_pending &&
        battle->turn_delay_timer == 0u && battle->anim_timer == 0u &&
        battle->last_affinity_is_player && battle->last_affinity != 0) {
        persona_reset_affinity_feedback(battle);
    }
    if (battle->player_turn && battle->turn_delay_timer == 0u && !battle->enemy_turn_pending)
        persona_handle_input(battle, input, state);
}

static void persona_finalize_battle_state(persona_state_t *state, battle_state_t *battle)
{
    if (battle->enemy.hp == 0u && battle->in_fight) {
        state->data.hp = battle->player.hp;
        state->data.sp = battle->player.sp;
        gain_victory_rewards(state);
        memory_save_data(PERSONA_GAME_NAME, &state->data, (uint16_t)sizeof(state->data));
        battle->in_fight = false;
        if (state->data.current_fight_idx >= PERSONA_FIGHT_COUNT)
            state->win_ack_ready = false;
    }
    if (battle->player.hp == 0u && battle->in_fight)
        battle->in_fight = false;
}

void persona_game_update(persona_state_t *state, input_t *input)
{
    battle_state_t *battle = NULL;
    uint8_t intro_max = 0u;

    if (!state || !state->initialized || !input)
        return;
    if (state->intro_active) {
        intro_max = persona_intro_length(state->intro_step);
        render_typewriter_update(&state->intro_writer, intro_max);
        persona_handle_intro_input(state, input);
        return;
    }
    battle = &state->battle;
    if (!state->intro_active)
        battle->idle_anim_tick++;
    persona_update_animations(battle);
    if (battle->turn_delay_timer > 0u)
        battle->turn_delay_timer--;

    if (!battle->in_fight) {
        persona_try_start_next_fight(state, battle, input);
        return;
    }

    persona_resolve_turn(state, battle, input);
    persona_finalize_battle_state(state, battle);
}
