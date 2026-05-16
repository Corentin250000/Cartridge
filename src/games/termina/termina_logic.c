/*
** EPITECH PROJECT, 2026
** termina_logic.c
** File description:
** Cartridge_mirror
*/

/**
 * @file termina_logic.c
 * @brief Termina combat state machine and action resolution.
 */

#include "termina_game.h"
#include "gb_random.h"
#include "memory.h"
#include "audio.h"

static void termina_copy_tag(char *dest, const char *source)
{
    uint8_t i = 0u;

    for (i = 0u; i < TERMINA_TAG_SIZE; i++)
        dest[i] = source[i];
}

static uint8_t termina_find_lowest_score_slot(termina_state_t *state)
{
    uint8_t lowest = 0u;
    uint8_t i = 0u;

    for (i = 1u; i < TERMINA_LEADERBOARD_ENTRY_COUNT; i++) {
        if (state->data.slots[i].wave < state->data.slots[lowest].wave)
            lowest = i;
    }
    return lowest;
}

static void termina_save_score(termina_state_t *state)
{
    uint8_t slot = 0u;

    if (!state)
        return;
    slot = termina_find_lowest_score_slot(state);
    if (state->score > state->data.slots[slot].wave) {
        termina_copy_tag(state->data.slots[slot].tag, state->data.current_tag);
        state->data.slots[slot].wave = state->score;
    }
    memory_save_data(TERMINA_GAME_NAME, &state->data,
        (uint16_t)sizeof(state->data));
}

static uint8_t termina_enemy_dead(termina_state_t *state)
{
    return state->enemy_hp == 0u;
}

static uint8_t termina_roll(void)
{
    return (uint8_t)gb_rand_range(0u, 255u);
}

static void termina_sub_hp(uint8_t *value, uint8_t damage)
{
    if (*value > damage)
        *value = (uint8_t)(*value - damage);
    else
        *value = 0u;
}

static uint8_t termina_add_capped_damage(uint8_t base, uint8_t bonus)
{
    if ((uint8_t)(255u - base) < bonus)
        return 255u;
    return (uint8_t)(base + bonus);
}

static uint8_t termina_wave_bonus(uint8_t score)
{
    return (uint8_t)((score / TERMINA_WAVE_SCALE_INTERVAL) *
        TERMINA_WAVE_SCALE_AMOUNT);
}

static uint8_t termina_enemy_max_hp(uint8_t score)
{
    return termina_add_capped_damage(TERMINA_ENEMY_MAX_HP,
        termina_wave_bonus(score));
}

static uint8_t termina_enemy_base_damage(uint8_t score)
{
    return termina_add_capped_damage(TERMINA_ENEMY_BASE_DAMAGE,
        termina_wave_bonus(score));
}

static uint8_t termina_enemy_ultimate_damage(uint8_t score)
{
    return termina_add_capped_damage(TERMINA_ULTIMATE_DAMAGE,
        termina_wave_bonus(score));
}

static uint8_t termina_is_scaling_wave(uint8_t score)
{
    return score != 0u && (score % TERMINA_WAVE_SCALE_INTERVAL) == 0u;
}

static void termina_add_capped_u8(uint8_t *value, uint8_t amount,
    uint8_t maximum)
{
    if (*value >= maximum) {
        *value = maximum;
        return;
    }
    if ((uint8_t)(maximum - *value) < amount)
        *value = maximum;
    else
        *value = (uint8_t)(*value + amount);
}

static uint8_t termina_block_damage(uint8_t damage)
{
    return (uint8_t)((damage + 4u) / 5u);
}

static void termina_reset_effects(termina_state_t *state)
{
    state->anim_tick = 0u;
    state->enemy_hit_timer = 0u;
    state->player_hit_timer = 0u;
    state->player_block_timer = 0u;
}

static void termina_reset_items(termina_state_t *state)
{
    uint8_t i = 0u;

    for (i = 0u; i < TERMINA_ITEM_COUNT; i++)
        state->item_counts[i] = 0u;
}

static void termina_gain_random_items(termina_state_t *state)
{
    uint8_t i = 0u;
    uint8_t item = 0u;

    for (i = 0u; i < 3u; i++) {
        item = (uint8_t)gb_rand_range(0u, (uint8_t)(TERMINA_ITEM_COUNT - 1u));
        if (state->item_counts[item] < 99u)
            state->item_counts[item]++;
    }
}

static void termina_mark_player_hit(termina_state_t *state, uint8_t block)
{
    if (block)
        state->player_block_timer = TERMINA_BLOCK_EFFECT_FRAMES;
    else
        state->player_hit_timer = TERMINA_HIT_EFFECT_FRAMES;
}

static void termina_write_u8_text(char *line, uint8_t offset, uint8_t value)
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

static const char *termina_set_numeric_message(termina_state_t *state,
    const char *prefix, uint8_t value)
{
    uint8_t i = 0u;

    while (prefix[i] != '\0' &&
        i < (uint8_t)(TERMINA_DYNAMIC_MESSAGE_SIZE - 4u)) {
        state->dynamic_message[i] = prefix[i];
        i++;
    }
    termina_write_u8_text(state->dynamic_message, i, value);
    state->dynamic_message[(uint8_t)(i + 3u)] = '\0';
    return state->dynamic_message;
}

static void termina_set_wave_scale_message(termina_state_t *state)
{
    state->wave_scale_notice = 1u;
    state->message = "Henryk has now a";
    state->sub_message = termina_set_numeric_message(state,
        "base damage of ", termina_enemy_base_damage(state->score));
}

void termina_game_reset(termina_state_t *state)
{
    state->mode = TERMINA_MODE_ACTION;
    state->cursor = 0;
    state->player_hp = TERMINA_PLAYER_MAX_HP;
    state->player_sp = TERMINA_PLAYER_MAX_SP;
    state->score = 0u;
    state->enemy_hp = termina_enemy_max_hp(state->score);
    state->result_timer = 0;
    state->ultimate_pending = 0u;
    state->wave_scale_notice = 0u;
    termina_reset_items(state);
    termina_reset_effects(state);
    state->message = "";
    state->sub_message = "";
    state->menu_requested = false;
}

void termina_game_start_combat(termina_state_t *state)
{
    state->mode = TERMINA_MODE_ACTION;
    state->cursor = 0;
    state->player_hp = TERMINA_PLAYER_MAX_HP;
    state->player_sp = TERMINA_PLAYER_MAX_SP;
    state->score = 0u;
    state->enemy_hp = termina_enemy_max_hp(state->score);
    state->result_timer = 0;
    state->ultimate_pending = 0u;
    state->wave_scale_notice = 0u;
    termina_reset_items(state);
    termina_reset_effects(state);
    state->message = "";
    state->sub_message = "";
    state->menu_requested = false;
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
    uint8_t damage = termina_enemy_base_damage(state->score);
    uint8_t ultimate_damage = termina_enemy_ultimate_damage(state->score);

    if (dodge && termina_roll() < 154u) {
        audio_play_sfx(AUDIO_SFX_TERMINA_DODGE);
        return "DODGED";
    }
    if (state->ultimate_pending) {
        state->ultimate_pending = 0u;
        if (block)
            termina_sub_hp(&state->player_hp,
                termina_block_damage(ultimate_damage));
        else
            termina_sub_hp(&state->player_hp, ultimate_damage);
        termina_mark_player_hit(state, block);
        audio_play_sfx(block ? AUDIO_SFX_TERMINA_BLOCK :
            AUDIO_SFX_TERMINA_PLAYER_HIT);
        if (state->player_hp == 0u)
            return "ULTIMATE KO";
        if (block)
            return "ULT BLOCK";
        return termina_set_numeric_message(state, "ULTIMATE ",
            ultimate_damage);
    }
    if (termina_roll() < TERMINA_ULTIMATE_CHANCE) {
        state->ultimate_pending = 1u;
        audio_play_sfx(AUDIO_SFX_TERMINA_WARNING);
        return "ULT INCOMING";
    }
    if (block)
        damage = termina_block_damage(damage);
    termina_sub_hp(&state->player_hp, damage);
    termina_mark_player_hit(state, block);
    audio_play_sfx(block ? AUDIO_SFX_TERMINA_BLOCK :
        AUDIO_SFX_TERMINA_PLAYER_HIT);
    if (state->player_hp == 0u)
        return "YOU DIED";
    if (block)
        return "LOW DAMAGE";
    return "ENEMY HIT";
}

static void termina_finish_turn(termina_state_t *state)
{
    if (termina_enemy_dead(state)) {
        if (state->score < 255u)
            state->score++;
        termina_gain_random_items(state);
        state->enemy_hp = termina_enemy_max_hp(state->score);
        state->ultimate_pending = 0u;
        state->mode = TERMINA_MODE_RESULT;
        state->result_timer = TERMINA_RESULT_FRAMES;
        if (termina_is_scaling_wave(state->score)) {
            state->result_timer = TERMINA_WAVE_SCALE_RESULT_FRAMES;
            termina_set_wave_scale_message(state);
            return;
        }
        state->wave_scale_notice = 0u;
        state->message = "WAVE CLEAR";
        state->sub_message = "GAIN 3 ITEMS";
        return;
    }
    if (state->player_hp == 0u) {
        termina_save_score(state);
        state->mode = TERMINA_MODE_END;
        state->message = "YOU DIED";
        state->sub_message = "PRESS START";
        return;
    }
    state->mode = TERMINA_MODE_RESULT;
    state->result_timer = TERMINA_RESULT_FRAMES;
    state->wave_scale_notice = 0u;
}

static void termina_attack_enemy(termina_state_t *state)
{
    audio_play_sfx(AUDIO_SFX_TERMINA_ATTACK);
    if (state->ultimate_pending) {
        state->message = "ATTACK";
        state->sub_message = termina_enemy_attack(state, 0u, 0u);
        termina_finish_turn(state);
        return;
    }
    termina_sub_hp(&state->enemy_hp, 22u);
    state->enemy_hit_timer = TERMINA_HIT_EFFECT_FRAMES;
    audio_play_sfx(AUDIO_SFX_TERMINA_ENEMY_HIT);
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
    if (state->cursor == TERMINA_ACTION_ITEM) {
        state->mode = TERMINA_MODE_ITEM;
        state->cursor = 0u;
        state->message = "ITEM";
        state->sub_message = "PICK ITEM";
        return;
    }
    if (state->cursor == TERMINA_ACTION_DODGE) {
        state->mode = TERMINA_MODE_COINFLIP;
        state->cursor = TERMINA_COIN_HEAD;
        state->message = "COIN FLIP";
        state->sub_message = "PICK SIDE";
        return;
    }
    termina_save_score(state);
    state->menu_requested = true;
}

static void termina_update_action(termina_state_t *state, input_t *input)
{
    termina_move_cursor(state, input, TERMINA_ACTION_COUNT);
    if (input_pressed(input, J_A) || input_pressed(input, J_START))
        termina_choose_action(state);
}

static void termina_use_healing_item(termina_state_t *state, uint8_t item)
{
    audio_play_sfx(AUDIO_SFX_TERMINA_ITEM);
    if (item == TERMINA_ITEM_BLUE_VIAL) {
        termina_add_capped_u8(&state->player_hp, 30u, TERMINA_PLAYER_MAX_HP);
        state->message = "BLUE VIAL";
        state->sub_message = termina_enemy_attack(state, 0u, 0u);
        return;
    }
    if (item == TERMINA_ITEM_LIGHT_BLUE_VIAL) {
        termina_add_capped_u8(&state->player_hp, 70u, TERMINA_PLAYER_MAX_HP);
        state->message = "LIGHT BLUE";
        state->sub_message = termina_enemy_attack(state, 0u, 0u);
        return;
    }
    termina_add_capped_u8(&state->player_sp, 35u, TERMINA_PLAYER_MAX_SP);
    state->message = "PEP PILLS";
    state->sub_message = termina_enemy_attack(state, 0u, 0u);
}

static void termina_use_damage_item(termina_state_t *state, uint8_t item)
{
    audio_play_sfx(AUDIO_SFX_TERMINA_ITEM);
    if (item == TERMINA_ITEM_MURKY_VIAL) {
        termina_sub_hp(&state->enemy_hp, 35u);
        state->message = "MURKY VIAL";
    } else {
        termina_sub_hp(&state->enemy_hp, 55u);
        state->message = "GAS CAN";
    }
    state->enemy_hit_timer = TERMINA_HIT_EFFECT_FRAMES;
    audio_play_sfx(AUDIO_SFX_TERMINA_ENEMY_HIT);
    if (state->enemy_hp == 0u) {
        state->sub_message = "ENEMY BURNS";
        return;
    }
    state->sub_message = termina_enemy_attack(state, 0u, 0u);
}

static void termina_choose_item(termina_state_t *state)
{
    uint8_t item = state->cursor;

    if (state->item_counts[item] == 0u) {
        state->mode = TERMINA_MODE_RESULT;
        state->result_timer = (uint8_t)(TERMINA_RESULT_FRAMES / 2u);
        state->message = "NO ITEM";
        state->sub_message = "";
        return;
    }
    state->item_counts[item]--;
    if (item <= TERMINA_ITEM_PEP_PILLS)
        termina_use_healing_item(state, item);
    else
        termina_use_damage_item(state, item);
    termina_finish_turn(state);
}

static void termina_update_item(termina_state_t *state, input_t *input)
{
    termina_move_cursor(state, input, TERMINA_ITEM_COUNT);
    if (input_pressed(input, J_B)) {
        state->mode = TERMINA_MODE_ACTION;
        state->cursor = TERMINA_ACTION_ITEM;
        state->message = "";
        state->sub_message = "";
        return;
    }
    if (input_pressed(input, J_A) || input_pressed(input, J_START))
        termina_choose_item(state);
}

static void termina_resolve_coinflip(termina_state_t *state)
{
    uint8_t result = (uint8_t)gb_rand_range(0u, 1u);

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
    state->wave_scale_notice = 0u;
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
    if (input_pressed(input, J_A) || input_pressed(input, J_B) ||
        input_pressed(input, J_START))
        state->menu_requested = true;
}

static void termina_update_effects(termina_state_t *state)
{
    state->anim_tick++;
    if (state->enemy_hit_timer > 0u)
        state->enemy_hit_timer--;
    if (state->player_hit_timer > 0u)
        state->player_hit_timer--;
    if (state->player_block_timer > 0u)
        state->player_block_timer--;
}

void termina_game_update(termina_state_t *state, input_t *input)
{
    if (!state || !input)
        return;
    termina_update_effects(state);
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
    if (state->mode == TERMINA_MODE_ITEM) {
        termina_update_item(state, input);
        return;
    }
    if (state->mode == TERMINA_MODE_TARGET) {
        termina_update_target(state, input);
        return;
    }
    termina_update_action(state, input);
}
