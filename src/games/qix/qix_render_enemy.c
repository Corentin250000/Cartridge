/*
** EPITECH PROJECT, 2026
** qix_render_enemy.c
** File description:
** Qix enemy rendering
*/

#include <gb/gb.h>
#include "qix_render_enemy.h"

static void qix_render_enemy_hide(qix_render_cache_t *cache)
{
    for (uint8_t i = 0u; i < QIX_ENEMY_SPRITE_COUNT; i++)
        move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + i), 0u, 0u);
    cache->enemy_active = false;
}

static void qix_render_enemy_update_tiles(uint8_t anim_frame,
    qix_render_cache_t *cache)
{
    uint8_t tile = (uint8_t)(QIX_ENEMY_TILE_START +
        (uint8_t)(anim_frame * QIX_ENEMY_TILES_PER_FRAME));

    set_sprite_tile(QIX_ENEMY_SPRITE_ID, tile);
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 1u), (uint8_t)(tile + 1u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 2u), (uint8_t)(tile + 2u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 3u), (uint8_t)(tile + 3u));
    cache->enemy_anim_frame = anim_frame;
}

static void qix_render_enemy_update_position(uint8_t x, uint8_t y,
    qix_render_cache_t *cache)
{
    uint8_t left = (uint8_t)(x - 4u);
    uint8_t top = (uint8_t)(y - 4u);

    move_sprite(QIX_ENEMY_SPRITE_ID, left, top);
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 1u), (uint8_t)(left + 8u), top);
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 2u), left,
        (uint8_t)(top + 8u));
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 3u), (uint8_t)(left + 8u),
        (uint8_t)(top + 8u));
    cache->enemy_x = x;
    cache->enemy_y = y;
    cache->enemy_active = true;
}

void qix_render_enemy_cached(const qix_enemy_t *enemy,
    qix_render_cache_t *cache)
{
    if (!enemy || !cache)
        return;
    if (!enemy->active) {
        if (cache->enemy_active)
            qix_render_enemy_hide(cache);
        return;
    }
    if (enemy->anim_frame != cache->enemy_anim_frame)
        qix_render_enemy_update_tiles(enemy->anim_frame, cache);
    if (enemy->x != cache->enemy_x ||
        enemy->y != cache->enemy_y ||
        !cache->enemy_active)
        qix_render_enemy_update_position(enemy->x, enemy->y, cache);
}
