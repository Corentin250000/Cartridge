/*
** EPITECH PROJECT, 2026
** termina_logic.c
** File description:
** Cartridge_mirror
*/

#include "termina_game.h"

static uint8_t termina_enemy_dead(termina_state_t *state)
{
    return state->enemy_hp == 0u;
}

static uint8_t termina_roll(termina_state_t *state)
{
    state->rng = (uint8_t)((state->rng << 4u) + state->rng + 43u);
    return state->rng;
}

static void termina_sub_hp(uint8_t *value, uint8_t damage)
{
    if (*value > damage)
        *value = (uint8_t)(*value - damage);
    else
        *value = 0u;
}

static uint8_t termina_block_damage(uint8_t damage)
{
    return (uint8_t)((damage + 4u) / 5u);
}

void termina_game_reset(termina_state_t *state)
{
    state->mode = TERMINA_MODE_MENU;
    state->cursor = 0;
    state->player_hp = TERMINA_PLAYER_MAX_HP;
    state->enemy_hp = TERMINA_ENEMY_MAX_HP;
    state->result_timer = 0;
    state->rng = 91u;
    state->ultimate_pending = 0u;
    state->message = "";
    state->sub_message = "";
    state->quit_requested = false;
    state->menu_requested = false;
    state->game_requested = false;
}

static void termina_start_combat(termina_state_t *state)
{
    state->mode = TERMINA_MODE_ACTION;
    state->cursor = 0;
    state->player_hp = TERMINA_PLAYER_MAX_HP;
    state->enemy_hp = TERMINA_ENEMY_MAX_HP;
    state->result_timer = 0;
    state->rng = 91u;
    state->ultimate_pending = 0u;
    state->message = "";
    state->sub_message = "";
    state->quit_requested = false;
    state->menu_requested = false;
    state->game_requested = false;
}

static void termina_move_cursor(termina_state_t *state, input_t *input,
    uint8_t count)
{
    if (input_pressed(input, J_UP)) {
        if (state->cursor == 0u)
            state->cursor = (uint8_t)(count - 1u);
        else
            state->cursor--;
    }
    if (input_pressed(input, J_DOWN)) {
        if (state->cursor >= (uint8_t)(count - 1u))
            state->cursor = 0;
        else
            state->cursor++;
    }
}

static const char *termina_enemy_attack(termina_state_t *state, uint8_t block,
    uint8_t dodge)
{
    uint8_t damage = 14u;

    if (dodge && termina_roll(state) < 154u)
        return "DODGED";
    if (state->ultimate_pending) {
        state->ultimate_pending = 0u;
        if (block)
            termina_sub_hp(&state->player_hp,
                termina_block_damage(TERMINA_ULTIMATE_DAMAGE));
        else
            termina_sub_hp(&state->player_hp, TERMINA_ULTIMATE_DAMAGE);
        if (state->player_hp == 0u)
            return "ULTIMATE KO";
        if (block)
            return "ULT BLOCK";
        return "ULTIMATE 50";
    }
    if (termina_roll(state) < TERMINA_ULTIMATE_CHANCE) {
        state->ultimate_pending = 1u;
        return "ULT INCOMING";
    }
    if (block)
        damage = termina_block_damage(damage);
    termina_sub_hp(&state->player_hp, damage);
    if (state->player_hp == 0u)
        return "YOU DIED";
    if (block)
        return "LOW DAMAGE";
    return "ENEMY HIT";
}

static void termina_finish_turn(termina_state_t *state)
{
    if (termina_enemy_dead(state)) {
        state->mode = TERMINA_MODE_END;
        state->sub_message = "START RETRY";
        return;
    }
    if (state->player_hp == 0u) {
        state->mode = TERMINA_MODE_END;
        state->message = "YOU DIED";
        state->sub_message = "START RETRY";
        return;
    }
    state->mode = TERMINA_MODE_RESULT;
    state->result_timer = TERMINA_RESULT_FRAMES;
}

static void termina_attack_enemy(termina_state_t *state)
{
    if (state->ultimate_pending) {
        state->message = "ATTACK";
        state->sub_message = termina_enemy_attack(state, 0u, 0u);
        termina_finish_turn(state);
        return;
    }
    termina_sub_hp(&state->enemy_hp, 22u);
    if (state->enemy_hp == 0u) {
        state->message = "ENEMY DOWN";
        termina_finish_turn(state);
        return;
    }
    state->message = "ATTACK HIT";
    state->sub_message = termina_enemy_attack(state, 0u, 0u);
    termina_finish_turn(state);
}

static void termina_choose_action(termina_state_t *state)
{
    if (state->cursor == TERMINA_ACTION_ATTACK) {
        state->mode = TERMINA_MODE_TARGET;
        state->cursor = 0;
        return;
    }
    if (state->cursor == TERMINA_ACTION_BLOCK) {
        state->message = "BLOCK";
        state->sub_message = termina_enemy_attack(state, 1u, 0u);
        termina_finish_turn(state);
        return;
    }
    if (state->cursor == TERMINA_ACTION_DODGE) {
        state->mode = TERMINA_MODE_COINFLIP;
        state->cursor = TERMINA_COIN_HEAD;
        state->message = "COIN FLIP";
        state->sub_message = "PICK SIDE";
        return;
    }
    state->menu_requested = true;
}

static void termina_update_action(termina_state_t *state, input_t *input)
{
    termina_move_cursor(state, input, TERMINA_ACTION_COUNT);
    if (input_pressed(input, J_A) || input_pressed(input, J_START))
        termina_choose_action(state);
}

static void termina_choose_menu(termina_state_t *state)
{
    if (state->cursor == TERMINA_MENU_NEW_GAME) {
        state->game_requested = true;
        return;
    }
    if (state->cursor == TERMINA_MENU_LEAVE)
        state->quit_requested = true;
}

static void termina_update_menu(termina_state_t *state, input_t *input)
{
    termina_move_cursor(state, input, TERMINA_MENU_OPTION_COUNT);
    if (input_pressed(input, J_A) || input_pressed(input, J_START))
        termina_choose_menu(state);
}

static void termina_resolve_coinflip(termina_state_t *state)
{
    uint8_t result = (uint8_t)(termina_roll(state) & 1u);

    if (result == state->cursor) {
        state->ultimate_pending = 0u;
        state->message = "COIN WON";
        state->sub_message = "DODGED";
        termina_finish_turn(state);
        return;
    }
    state->message = "COIN LOST";
    state->sub_message = termina_enemy_attack(state, 0u, 0u);
    termina_finish_turn(state);
}

static void termina_update_coinflip(termina_state_t *state, input_t *input)
{
    termina_move_cursor(state, input, TERMINA_COIN_OPTION_COUNT);
    if (input_pressed(input, J_A) || input_pressed(input, J_START))
        termina_resolve_coinflip(state);
}

static void termina_update_result(termina_state_t *state)
{
    if (state->result_timer > 0u)
        state->result_timer--;
    if (state->result_timer != 0u)
        return;
    state->mode = TERMINA_MODE_ACTION;
    state->cursor = 0;
    state->message = "";
    state->sub_message = "";
}

static void termina_update_target(termina_state_t *state, input_t *input)
{
    if (input_pressed(input, J_B)) {
        state->mode = TERMINA_MODE_ACTION;
        state->cursor = TERMINA_ACTION_ATTACK;
        return;
    }
    if (input_pressed(input, J_A) || input_pressed(input, J_START))
        termina_attack_enemy(state);
}

static void termina_update_end(termina_state_t *state, input_t *input)
{
    if (input_pressed(input, J_START))
        termina_start_combat(state);
}

void termina_game_update(termina_state_t *state, input_t *input)
{
    if (!state || !input)
        return;
    if (state->mode == TERMINA_MODE_MENU) {
        termina_update_menu(state, input);
        return;
    }
    if (state->mode == TERMINA_MODE_END) {
        termina_update_end(state, input);
        return;
    }
    if (state->mode == TERMINA_MODE_RESULT) {
        if (input_pressed(input, J_A) || input_pressed(input, J_START))
            state->result_timer = 1u;
        termina_update_result(state);
        return;
    }
    if (state->mode == TERMINA_MODE_COINFLIP) {
        termina_update_coinflip(state, input);
        return;
    }
    if (state->mode == TERMINA_MODE_TARGET) {
        termina_update_target(state, input);
        return;
    }
    termina_update_action(state, input);
}
