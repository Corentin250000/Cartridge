/*
** EPITECH PROJECT, 2026
** persona_logic.c
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_logic.c
 * @brief Persona save initialization, fight setup, rewards, and stat helpers.
 */

#include "persona_game.h"
#include "memory.h"
#include "gb_random.h"

const spell_t g_spells[SPELL_COUNT] = {
    {SPELL_NONE, "None", ELEM_PHYS, 0u, 0u, false},
    {SPELL_PHYS, "Attack", ELEM_PHYS, 0u, 18u, false},
    {SPELL_AGI, "Agi", ELEM_FIRE, 4u, 24u, false},
    {SPELL_BUFU, "Bufu", ELEM_ICE, 4u, 24u, false},
    {SPELL_ZIO, "Zio", ELEM_ELEC, 5u, 26u, false},
    {SPELL_GARU, "Garu", ELEM_WIND, 5u, 26u, false},
    {SPELL_HAMA, "Hama", ELEM_LIGHT, 6u, 30u, false},
    {SPELL_MUDO, "Mudo", ELEM_DARK, 6u, 30u, false},
    {SPELL_DIA, "Dia", ELEM_LIGHT, 5u, 30u, true},
    {SPELL_MEDIA, "Media", ELEM_LIGHT, 8u, 50u, true},
};

const persona_def_t g_personas[PERSONA_COUNT] = {
    {"Orpheus", 105u, 42u, {0, 0, 1, -1, 0, 0, -1},
        {SPELL_AGI, SPELL_NONE, SPELL_NONE}},
    {"JackFrost", 85u, 58u, {0, -1, 1, 0, 0, 0, 0},
        {SPELL_BUFU, SPELL_DIA, SPELL_NONE}},
    {"PyroJack", 95u, 52u, {0, 1, -1, 0, -1, 0, 0},
        {SPELL_AGI, SPELL_HAMA, SPELL_NONE}},
    {"Pixie", 75u, 78u, {-1, 0, 0, 1, -1, 0, 0},
        {SPELL_ZIO, SPELL_DIA, SPELL_MEDIA}},
    {"Succubus", 90u, 64u, {0, -1, 0, 0, 1, -1, 1},
        {SPELL_GARU, SPELL_MUDO, SPELL_DIA}},
    {"Seraph", 120u, 70u, {1, 0, -1, 0, 0, 1, -1},
        {SPELL_HAMA, SPELL_AGI, SPELL_MEDIA}},
};

const item_def_t g_items[PERSONA_ITEM_COUNT] = {
    {"Potion", 70u, 0u},
    {"SoulDrop", 0u, 20u},
    {"BigPotion", 140u, 0u},
    {"BigSoul", 0u, 40u},
};

static uint8_t persona_saturating_add_u8(uint8_t value, uint8_t amount)
{
    if (value > (uint8_t)(255u - amount))
        return 255u;
    return (uint8_t)(value + amount);
}

void persona_init_data(persona_state_t *state)
{
    uint8_t i = 0;

    if (!state)
        return;
    state->data.current_fight_idx = 0u;
    state->data.hp = g_personas[0].max_hp;
    state->data.max_hp = g_personas[0].max_hp;
    state->data.sp = g_personas[0].max_sp;
    state->data.max_sp = g_personas[0].max_sp;
    state->data.unlocked_personas = 0x0001u;
    state->data.equipped_persona_idx = 0u;
    for (i = 0u; i < PERSONA_ITEM_COUNT; i++)
        state->data.items[i] = 1u;
}

void persona_sanitize_data(persona_state_t *state)
{
    uint16_t valid_personas = (uint16_t)((1u << PERSONA_COUNT) - 1u);

    if (!state)
        return;
    if (state->data.current_fight_idx > PERSONA_FIGHT_COUNT)
        state->data.current_fight_idx = PERSONA_FIGHT_COUNT;
    if (state->data.max_hp == 0u)
        state->data.max_hp = g_personas[0].max_hp;
    if (state->data.max_sp == 0u)
        state->data.max_sp = g_personas[0].max_sp;
    if (state->data.hp > state->data.max_hp)
        state->data.hp = state->data.max_hp;
    if (state->data.sp > state->data.max_sp)
        state->data.sp = state->data.max_sp;
    state->data.unlocked_personas &= valid_personas;
    state->data.unlocked_personas |= 0x0001u;
    if (state->data.equipped_persona_idx >= PERSONA_COUNT ||
        (state->data.unlocked_personas &
            (uint16_t)(1u << state->data.equipped_persona_idx)) == 0u)
        state->data.equipped_persona_idx = 0u;
    for (uint8_t i = 0u; i < PERSONA_ITEM_COUNT; i++) {
        if (state->data.items[i] > 10u)
            state->data.items[i] = 10u;
    }
}

static void persona_setup_player(battle_entity_t *player, persona_state_t *state, uint8_t persona_idx)
{
    if (!player || !state)
        return;
    
    player->persona_idx = persona_idx;
    player->max_hp = state->data.max_hp;
    player->max_sp = state->data.max_sp;
    player->hp = state->data.hp;
    player->sp = state->data.sp;
    
    if (player->hp == 0u)
        player->hp = player->max_hp;
    if (player->hp > player->max_hp)
        player->hp = player->max_hp;
    if (player->sp > player->max_sp)
        player->sp = player->max_sp;
}

static void persona_setup_enemy(battle_entity_t *enemy, uint8_t enemy_idx, bool active)
{
    if (!enemy)
        return;
    
    enemy->persona_idx = enemy_idx;
    enemy->max_hp = g_personas[enemy_idx].max_hp;
    enemy->max_sp = g_personas[enemy_idx].max_sp;
    enemy->hp = active ? enemy->max_hp : 0u;
    enemy->sp = active ? enemy->max_sp : 0u;
}

static void persona_init_battle_state(battle_state_t *battle, bool in_fight)
{
    if (!battle)
        return;
    
    battle->player_turn = in_fight;
    battle->in_fight = in_fight;
    battle->in_persona_menu = false;
    battle->in_spell_menu = false;
    battle->in_item_menu = false;
    battle->menu_idx = 0u;
    battle->spell_idx = 0u;
    battle->item_idx = 0u;
    battle->guarding = false;
    battle->anim_timer = 0u;
    battle->turn_delay_timer = 0u;
    battle->enemy_turn_pending = false;
    battle->player_anim = ATTACK_ANIM_NONE;
    battle->enemy_anim = ATTACK_ANIM_NONE;
    battle->action_is_enemy = false;
    battle->last_affinity = 0;
    battle->last_affinity_is_player = false;
    battle->idle_anim_tick = 0u;
}

void persona_start_fight(persona_state_t *state, battle_state_t *battle)
{
    uint8_t player_idx = 0u;
    uint8_t enemy_idx = 0u;
    bool fights_ongoing = false;

    if (!state || !battle)
        return;
    
    memory_save_data(PERSONA_GAME_NAME, &state->data, (uint16_t)sizeof(state->data));
    
    player_idx = state->data.equipped_persona_idx;
    if (player_idx >= PERSONA_COUNT)
        player_idx = 0u;
    
    fights_ongoing = state->data.current_fight_idx < PERSONA_FIGHT_COUNT;
    
    persona_setup_player(&battle->player, state, player_idx);
    
    if (fights_ongoing)
        enemy_idx = (uint8_t)(state->data.current_fight_idx + 1u);
    else
        enemy_idx = (uint8_t)(PERSONA_COUNT - 1u);
    
    persona_setup_enemy(&battle->enemy, enemy_idx, fights_ongoing);
    persona_init_battle_state(battle, fights_ongoing);
    if (state)
        state->message[0] = '\0';
}

void gain_victory_rewards(persona_state_t *state)
{
    uint8_t i = 0;
    uint8_t item_idx = 0;
    uint16_t hp_restore = 0;
    uint16_t sp_restore = 0;
    uint8_t new_idx = 0u;

    if (!state)
        return;
    new_idx = (uint8_t)(state->data.current_fight_idx + 1u);
    if (new_idx >= PERSONA_COUNT)
        new_idx = (uint8_t)(PERSONA_COUNT - 1u);
    if ((state->data.unlocked_personas & (uint16_t)(1u << new_idx)) == 0u)
        state->data.unlocked_personas |= (uint16_t)(1u << new_idx);
    state->data.max_hp = persona_saturating_add_u8(state->data.max_hp, 5u);
    state->data.max_sp = persona_saturating_add_u8(state->data.max_sp, 3u);
    hp_restore = (uint16_t)state->data.max_hp + (uint16_t)state->data.hp;
    sp_restore = (uint16_t)state->data.max_sp + (uint16_t)state->data.sp;
    state->data.hp = (uint8_t)(hp_restore / 2u);
    state->data.sp = (uint8_t)(sp_restore / 2u);
    for (i = 0u; i < 2u; i++) {
        item_idx = (uint8_t)gb_rand_range(0u, (unsigned int)(PERSONA_ITEM_COUNT - 1u));
        if (state->data.items[item_idx] < 10u)
            state->data.items[item_idx]++;
    }
    state->data.current_fight_idx = persona_saturating_add_u8(
        state->data.current_fight_idx, 1u);
}

int8_t get_affinity(const persona_def_t *persona, element_t elem)
{
    if (!persona || elem >= ELEM_COUNT)
        return 0;
    return persona->elem_affinity[elem];
}

void apply_damage(battle_entity_t *target, uint8_t dmg)
{
    if (!target)
        return;
    if (dmg >= target->hp)
        target->hp = 0u;
    else
        target->hp = (uint8_t)(target->hp - dmg);
}
