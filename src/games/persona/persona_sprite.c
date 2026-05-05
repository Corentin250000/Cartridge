/*
** EPITECH PROJECT, 2026
** persona_sprite.c
** File description:
** Cartridge_mirror
*/

#include <gb/metasprites.h>
#include "persona_game.h"

static const metasprite_t g_tall_idle_metasprite[] = {
    METASPR_ITEM(0, 0, 0, 0), METASPR_ITEM(0, 8, 1, 0),
    METASPR_ITEM(0, 8, 2, 0), METASPR_ITEM(8, -16, 3, 0),
    METASPR_ITEM(0, 8, 4, 0), METASPR_ITEM(0, 8, 5, 0),
    METASPR_ITEM(8, -16, 6, 0), METASPR_ITEM(0, 8, 7, 0),
    METASPR_ITEM(0, 8, 8, 0), METASPR_TERM
};

static const metasprite_t g_tall_charge_metasprite[] = {
    METASPR_ITEM(0, 0, 0, 0), METASPR_ITEM(-1, 8, 1, 0),
    METASPR_ITEM(-1, 8, 2, 0), METASPR_ITEM(7, -16, 3, 0),
    METASPR_ITEM(1, 8, 4, 0), METASPR_ITEM(1, 8, 5, 0),
    METASPR_ITEM(9, -16, 6, 0), METASPR_ITEM(1, 8, 7, 0),
    METASPR_ITEM(1, 8, 8, 0), METASPR_TERM
};

static const metasprite_t g_tall_strike_metasprite[] = {
    METASPR_ITEM(0, 0, 0, 0), METASPR_ITEM(1, 8, 1, 0),
    METASPR_ITEM(1, 8, 2, 0), METASPR_ITEM(9, -16, 3, 0),
    METASPR_ITEM(2, 8, 4, 0), METASPR_ITEM(2, 8, 5, 0),
    METASPR_ITEM(10, -16, 6, 0), METASPR_ITEM(2, 8, 7, 0),
    METASPR_ITEM(2, 8, 8, 0), METASPR_TERM
};

static const metasprite_t g_tall_recover_metasprite[] = {
    METASPR_ITEM(0, 0, 0, 0), METASPR_ITEM(0, 8, 1, 0),
    METASPR_ITEM(1, 8, 2, 0), METASPR_ITEM(8, -16, 3, 0),
    METASPR_ITEM(1, 8, 4, 0), METASPR_ITEM(0, 8, 5, 0),
    METASPR_ITEM(8, -16, 6, 0), METASPR_ITEM(0, 8, 7, 0),
    METASPR_ITEM(0, 8, 8, 0), METASPR_TERM
};

static const metasprite_t g_tall_hit_metasprite[] = {
    METASPR_ITEM(0, 0, 0, 0), METASPR_ITEM(0, 8, 1, 0),
    METASPR_ITEM(2, 8, 2, 0), METASPR_ITEM(9, -16, 3, 0),
    METASPR_ITEM(0, 8, 4, 0), METASPR_ITEM(1, 8, 5, 0),
    METASPR_ITEM(9, -16, 6, 0), METASPR_ITEM(1, 8, 7, 0),
    METASPR_ITEM(0, 8, 8, 0), METASPR_TERM
};

static const metasprite_t g_round_idle_metasprite[] = {
    METASPR_ITEM(0, 0, 9, S_PALETTE), METASPR_ITEM(0, 8, 10, S_PALETTE),
    METASPR_ITEM(0, 8, 11, S_PALETTE), METASPR_ITEM(8, -16, 12, S_PALETTE),
    METASPR_ITEM(0, 8, 13, S_PALETTE), METASPR_ITEM(0, 8, 14, S_PALETTE),
    METASPR_ITEM(8, -16, 15, S_PALETTE), METASPR_ITEM(0, 8, 16, S_PALETTE),
    METASPR_ITEM(0, 8, 17, S_PALETTE), METASPR_TERM
};

static const metasprite_t g_round_charge_metasprite[] = {
    METASPR_ITEM(0, 0, 9, S_PALETTE), METASPR_ITEM(-1, 8, 10, S_PALETTE),
    METASPR_ITEM(-1, 8, 11, S_PALETTE), METASPR_ITEM(7, -16, 12, S_PALETTE),
    METASPR_ITEM(1, 8, 13, S_PALETTE), METASPR_ITEM(1, 8, 14, S_PALETTE),
    METASPR_ITEM(9, -16, 15, S_PALETTE), METASPR_ITEM(1, 8, 16, S_PALETTE),
    METASPR_ITEM(1, 8, 17, S_PALETTE), METASPR_TERM
};

static const metasprite_t g_round_strike_metasprite[] = {
    METASPR_ITEM(0, 0, 9, S_PALETTE), METASPR_ITEM(1, 8, 10, S_PALETTE),
    METASPR_ITEM(1, 8, 11, S_PALETTE), METASPR_ITEM(9, -16, 12, S_PALETTE),
    METASPR_ITEM(2, 8, 13, S_PALETTE), METASPR_ITEM(2, 8, 14, S_PALETTE),
    METASPR_ITEM(10, -16, 15, S_PALETTE), METASPR_ITEM(2, 8, 16, S_PALETTE),
    METASPR_ITEM(2, 8, 17, S_PALETTE), METASPR_TERM
};

static const metasprite_t g_round_recover_metasprite[] = {
    METASPR_ITEM(0, 0, 9, S_PALETTE), METASPR_ITEM(0, 8, 10, S_PALETTE),
    METASPR_ITEM(1, 8, 11, S_PALETTE), METASPR_ITEM(8, -16, 12, S_PALETTE),
    METASPR_ITEM(1, 8, 13, S_PALETTE), METASPR_ITEM(0, 8, 14, S_PALETTE),
    METASPR_ITEM(8, -16, 15, S_PALETTE), METASPR_ITEM(0, 8, 16, S_PALETTE),
    METASPR_ITEM(0, 8, 17, S_PALETTE), METASPR_TERM
};

static const metasprite_t g_round_hit_metasprite[] = {
    METASPR_ITEM(0, 0, 9, S_PALETTE), METASPR_ITEM(0, 8, 10, S_PALETTE),
    METASPR_ITEM(2, 8, 11, S_PALETTE), METASPR_ITEM(9, -16, 12, S_PALETTE),
    METASPR_ITEM(0, 8, 13, S_PALETTE), METASPR_ITEM(1, 8, 14, S_PALETTE),
    METASPR_ITEM(9, -16, 15, S_PALETTE), METASPR_ITEM(1, 8, 16, S_PALETTE),
    METASPR_ITEM(0, 8, 17, S_PALETTE), METASPR_TERM
};

static const metasprite_t *persona_sprite_idle_for(uint8_t persona_idx)
{
    return (persona_idx & 1u) == 0u ? g_tall_idle_metasprite : g_round_idle_metasprite;
}

static const metasprite_t *persona_sprite_attack_for(uint8_t persona_idx,
    attack_animation_t attack_anim)
{
    switch (attack_anim) {
        case ATTACK_ANIM_CHARGE:
            return (persona_idx & 1u) == 0u
                ? g_tall_charge_metasprite : g_round_charge_metasprite;
        case ATTACK_ANIM_STRIKE:
            return (persona_idx & 1u) == 0u
                ? g_tall_strike_metasprite : g_round_strike_metasprite;
        case ATTACK_ANIM_RECOVER:
            return (persona_idx & 1u) == 0u
                ? g_tall_recover_metasprite : g_round_recover_metasprite;
        case ATTACK_ANIM_HIT:
            return (persona_idx & 1u) == 0u
                ? g_tall_hit_metasprite : g_round_hit_metasprite;
        default:
            return persona_sprite_idle_for(persona_idx);
    }
}

void persona_draw_sprites(const persona_state_t *state)
{
    if (!state)
        return;
    const metasprite_t *player = persona_sprite_attack_for(state->battle.player.persona_idx,
        state->battle.player_anim);
    const metasprite_t *enemy = persona_sprite_attack_for(state->battle.enemy.persona_idx,
        state->battle.enemy_anim);
    uint8_t player_x = PERSONA_PLAYER_BASE_X;
    uint8_t enemy_x = PERSONA_ENEMY_BASE_X;

    if (state->battle.player_anim == ATTACK_ANIM_CHARGE)
        player_x += PERSONA_ANIM_CHARGE_OFFSET;
    else if (state->battle.player_anim == ATTACK_ANIM_STRIKE)
        player_x += PERSONA_ANIM_STRIKE_OFFSET;
    else if (state->battle.player_anim == ATTACK_ANIM_RECOVER)
        player_x += PERSONA_ANIM_RECOVER_OFFSET;

    if (state->battle.enemy_anim == ATTACK_ANIM_CHARGE)
        enemy_x -= PERSONA_ANIM_CHARGE_OFFSET;
    else if (state->battle.enemy_anim == ATTACK_ANIM_STRIKE)
        enemy_x -= PERSONA_ANIM_STRIKE_OFFSET;
    else if (state->battle.enemy_anim == ATTACK_ANIM_RECOVER)
        enemy_x -= PERSONA_ANIM_RECOVER_OFFSET;

    if (state->battle.player.hp == 0u)
        hide_metasprite(player, PERSONA_PLAYER_SPRITE_INDEX);
    else
        move_metasprite(player, 0u, PERSONA_PLAYER_SPRITE_INDEX, player_x, PERSONA_PLAYER_BASE_Y);

    if (state->battle.enemy.hp == 0u)
        hide_metasprite(enemy, PERSONA_ENEMY_SPRITE_INDEX);
    else
        move_metasprite(enemy, 0u, PERSONA_ENEMY_SPRITE_INDEX, enemy_x, PERSONA_ENEMY_BASE_Y);
}
