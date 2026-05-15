/*
** EPITECH PROJECT, 2026
** persona_sprite.c
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_sprite.c
 * @brief Persona metasprite construction and sprite placement.
 */

#include <gb/gb.h>
#include <gb/metasprites.h>
#include "persona_game.h"

typedef enum {
    PERSONA_ACTION_IDLE = 0,
    PERSONA_ACTION_ATTACK = 1,
    PERSONA_ACTION_HIT = 2
} persona_action_frame_t;

static void persona_build_metasprite(metasprite_t *out, uint8_t base_tile, uint8_t attrs)
{
    out[0].dy = 0;
    out[0].dx = 0;
    out[0].dtile = base_tile;
    out[0].props = attrs;

    out[1].dy = 0;
    out[1].dx = 8;
    out[1].dtile = base_tile + 1u;
    out[1].props = attrs;

    out[2].dy = 8;
    out[2].dx = -8;
    out[2].dtile = base_tile + 2u;
    out[2].props = attrs;

    out[3].dy = 0;
    out[3].dx = 8;
    out[3].dtile = base_tile + 3u;
    out[3].props = attrs;

    out[4].dy = metasprite_end;
}

static const metasprite_t *persona_sprite_for(metasprite_t *out,
    uint8_t persona_idx, attack_animation_t anim, uint8_t idle_tick, uint8_t anim_tick)
{
    uint8_t frame = 0u;
    persona_action_frame_t action = PERSONA_ACTION_IDLE;
    uint16_t base = 0u;

    if (anim == ATTACK_ANIM_HIT)
        action = PERSONA_ACTION_HIT;
    else if (anim != ATTACK_ANIM_NONE)
        action = PERSONA_ACTION_ATTACK;

    if (action == PERSONA_ACTION_IDLE)
        frame = (uint8_t)((idle_tick >> 4u) & 0x01u);
    else
        frame = (uint8_t)((anim_tick >> 1u) & 0x01u);

    base = (uint16_t)(persona_idx * PERSONA_TILES_PER_PERSONA);
    base += (uint16_t)(action * PERSONA_FRAMES_PER_ACTION * PERSONA_TILES_PER_FRAME);
    base += (uint16_t)(frame * PERSONA_TILES_PER_FRAME);
    persona_build_metasprite(out, (uint8_t)base, 0u);
    return out;
}

void persona_draw_sprites(const persona_state_t *state)
{
    if (!state)
        return;
    if (state->intro_active) {
        hide_sprites_range(PERSONA_PLAYER_SPRITE_INDEX,
            (uint8_t)(PERSONA_PLAYER_SPRITE_INDEX + PERSONA_SPRITE_COUNT - 1u));
        return;
    }
    static metasprite_t g_player_metasprite[5];
    static metasprite_t g_enemy_metasprite[5];
    const metasprite_t *player = persona_sprite_for(g_player_metasprite,
        state->battle.player.persona_idx,
        state->battle.player_anim,
        state->battle.idle_anim_tick,
        state->battle.anim_timer);
    const metasprite_t *enemy = persona_sprite_for(g_enemy_metasprite,
        state->battle.enemy.persona_idx,
        state->battle.enemy_anim,
        state->battle.idle_anim_tick,
        state->battle.anim_timer);
    uint8_t player_x = PERSONA_PLAYER_BASE_X;
    uint8_t enemy_x = PERSONA_ENEMY_BASE_X;
    uint8_t player_y = PERSONA_PLAYER_BASE_Y;
    uint8_t enemy_y = PERSONA_ENEMY_BASE_Y;

    if (state->battle.player.hp == 0u)
        hide_metasprite(player, PERSONA_PLAYER_SPRITE_INDEX);
    else
        move_metasprite(player, 0u, PERSONA_PLAYER_SPRITE_INDEX, player_x, player_y);

    if (state->battle.enemy.hp == 0u)
        hide_metasprite(enemy, PERSONA_ENEMY_SPRITE_INDEX);
    else
        move_metasprite(enemy, 0u, PERSONA_ENEMY_SPRITE_INDEX, enemy_x, enemy_y);

}
