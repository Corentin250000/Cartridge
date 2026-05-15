/*
** EPITECH PROJECT, 2026
** persona_combat.c
** File description:
** Combat actions for Persona
*/

/**
 * @file persona_combat.c
 * @brief Persona combat action resolution and enemy AI.
 */

#include "persona_game.h"
#include "gb_random.h"
#include "audio.h"
#include <string.h>

static const uint8_t g_attack_sound[AUDIO_REG_COUNT] = {0x87u, 0x25u, 0x83u, 0x82u, 0x85u};

void persona_set_message(persona_state_t *state, const char *actor, const char *action)
{
    char buffer[19];
    uint8_t pos = 0u;

    if (!state || !actor || !action)
        return;
    memset(buffer, 0, sizeof(buffer));
    for (uint8_t i = 0u; actor[i] != '\0' && pos < PERSONA_MESSAGE_MAX; i++)
        buffer[pos++] = actor[i];
    if (pos < PERSONA_MESSAGE_MAX)
        buffer[pos++] = ' ';
    for (uint8_t i = 0u; action[i] != '\0' && pos < PERSONA_MESSAGE_MAX; i++)
        buffer[pos++] = action[i];
    memcpy(state->message, buffer, sizeof(buffer));
}

static int8_t persona_affinity_for_spell(uint8_t defender_persona_idx, spell_id_t spell_id)
{
    if (spell_id <= SPELL_NONE || spell_id >= SPELL_COUNT)
        return 0;
    return get_affinity(&g_personas[defender_persona_idx], g_spells[spell_id].element);
}

void persona_reset_affinity_feedback(battle_state_t *battle)
{
    if (!battle)
        return;
    battle->last_affinity = 0;
    battle->last_affinity_is_player = false;
}

void persona_queue_enemy_turn(battle_state_t *battle)
{
    if (!battle)
        return;
    battle->enemy_turn_pending = true;
    battle->turn_delay_timer = PERSONA_TURN_DELAY_FRAMES;
}

static void persona_set_action_animation(battle_state_t *battle, bool is_enemy_action)
{
    if (!battle)
        return;
    battle->anim_timer = PERSONA_ATTACK_ANIM_FRAMES;
    battle->action_is_enemy = is_enemy_action;
    if (is_enemy_action) {
        battle->enemy_anim = ATTACK_ANIM_CHARGE;
        battle->player_anim = ATTACK_ANIM_HIT;
    } else {
        battle->player_anim = ATTACK_ANIM_CHARGE;
        battle->enemy_anim = ATTACK_ANIM_HIT;
    }
}

static spell_id_t persona_enemy_choose_spell(const battle_entity_t *enemy)
{
    const persona_def_t *def = NULL;
    spell_id_t candidates[PERSONA_SPELL_SLOT_COUNT];
    uint8_t count = 0u;

    if (!enemy)
        return SPELL_PHYS;
    def = &g_personas[enemy->persona_idx];
    for (uint8_t i = 0u; i < PERSONA_SPELL_SLOT_COUNT; i++) {
        spell_id_t spell = def->spells[i];

        if (spell == SPELL_NONE || spell >= SPELL_COUNT)
            continue;
        if (g_spells[spell].cost > enemy->sp)
            continue;
        candidates[count++] = spell;
    }
    if (count == 0u)
        return SPELL_PHYS;
    return candidates[gb_rand_range(0u, (unsigned int)(count - 1u))];
}

static uint8_t persona_damage_for_spell(uint8_t defender_persona_idx,
    spell_id_t spell_id, bool target_guarding)
{
    int8_t affinity = 0;
    uint16_t damage = 0;

    if (spell_id <= SPELL_NONE || spell_id >= SPELL_COUNT)
        return 0u;
    damage = g_spells[spell_id].power;
    affinity = get_affinity(&g_personas[defender_persona_idx], g_spells[spell_id].element);
    if (affinity == -1)
        damage *= 2u;
    if (affinity == 1)
        damage /= 2u;
    if (target_guarding)
        damage /= 2u;
    if (damage == 0u)
        damage = 1u;
    if (damage > 255u)
        damage = 255u;
    return (uint8_t)damage;
}

void persona_player_attack(battle_state_t *battle, persona_state_t *state)
{
    uint8_t damage = 0;
    int8_t affinity = 0;

    audio_play_sound(g_attack_sound);
    affinity = persona_affinity_for_spell(battle->enemy.persona_idx, SPELL_PHYS);
    damage = persona_damage_for_spell(battle->enemy.persona_idx, SPELL_PHYS, false);
    apply_damage(&battle->enemy, damage);
    persona_set_action_animation(battle, false);
    battle->last_affinity = affinity;
    battle->last_affinity_is_player = false;
    persona_set_message(state, "YOU", "Attack");
    persona_queue_enemy_turn(battle);
}

void persona_player_spell(battle_state_t *battle, persona_state_t *state)
{
    spell_id_t spell = SPELL_NONE;
    uint8_t damage = 0;
    int8_t affinity = 0;

    spell = g_personas[battle->player.persona_idx].spells[battle->spell_idx];
    if (spell == SPELL_NONE || spell >= SPELL_COUNT)
        return;
    if (g_spells[spell].cost > battle->player.sp)
        return;
    battle->player.sp = (uint8_t)(battle->player.sp - g_spells[spell].cost);
    audio_play_sound(g_attack_sound);
    affinity = persona_affinity_for_spell(battle->enemy.persona_idx, spell);
    damage = persona_damage_for_spell(battle->enemy.persona_idx, spell, false);
    apply_damage(&battle->enemy, damage);
    persona_set_action_animation(battle, false);
    battle->last_affinity = affinity;
    battle->last_affinity_is_player = false;
    persona_set_message(state, "YOU", g_spells[spell].name);
    battle->in_spell_menu = false;
    persona_queue_enemy_turn(battle);
}

void persona_player_item(battle_state_t *battle, persona_state_t *state)
{
    uint8_t idx = battle->item_idx;
    uint16_t hp = 0;
    uint16_t sp = 0;

    if (idx >= PERSONA_ITEM_COUNT)
        return;
    if (state->data.items[idx] == 0u)
        return;
    state->data.items[idx]--;
    hp = (uint16_t)battle->player.hp + (uint16_t)g_items[idx].heal_amount;
    sp = (uint16_t)battle->player.sp + (uint16_t)g_items[idx].sp_restore;
    if (hp > battle->player.max_hp)
        hp = battle->player.max_hp;
    if (sp > battle->player.max_sp)
        sp = battle->player.max_sp;
    battle->player.hp = (uint8_t)hp;
    battle->player.sp = (uint8_t)sp;
    battle->in_item_menu = false;
    battle->player_anim = ATTACK_ANIM_NONE;
    battle->enemy_anim = ATTACK_ANIM_NONE;
    persona_reset_affinity_feedback(battle);
    persona_set_message(state, "YOU", "Item");
    persona_queue_enemy_turn(battle);
}

void persona_switch_current(battle_state_t *battle, persona_state_t *state)
{
    uint8_t idx = battle->menu_idx;

    if (idx >= PERSONA_COUNT)
        return;
    if ((state->data.unlocked_personas & (uint16_t)(1u << idx)) == 0u)
        return;
    battle->player.persona_idx = idx;
    battle->player.max_hp = g_personas[idx].max_hp;
    battle->player.max_sp = g_personas[idx].max_sp;
    if (battle->player.hp > battle->player.max_hp)
        battle->player.hp = battle->player.max_hp;
    if (battle->player.sp > battle->player.max_sp)
        battle->player.sp = battle->player.max_sp;
    state->data.equipped_persona_idx = idx;
    battle->in_persona_menu = false;
    battle->menu_idx = 1u;
}

void persona_enemy_turn(persona_state_t *state)
{
    battle_state_t *battle = &state->battle;
    spell_id_t spell = SPELL_NONE;
    uint8_t damage = 0;
    int8_t affinity = 0;

    spell = persona_enemy_choose_spell(&battle->enemy);
    if (g_spells[spell].cost <= battle->enemy.sp)
        battle->enemy.sp = (uint8_t)(battle->enemy.sp - g_spells[spell].cost);
    audio_play_sound(g_attack_sound);
    affinity = persona_affinity_for_spell(battle->player.persona_idx, spell);
    damage = persona_damage_for_spell(battle->player.persona_idx, spell, battle->guarding);
    apply_damage(&battle->player, damage);
    persona_set_action_animation(battle, true);
    battle->last_affinity = affinity;
    battle->last_affinity_is_player = true;
    persona_set_message(state, "FOE", g_spells[spell].name);
    battle->turn_delay_timer = PERSONA_TURN_DELAY_FRAMES;
    battle->enemy_turn_pending = false;
    battle->guarding = false;
    battle->player_turn = true;
}
