/*
** EPITECH PROJECT, 2026
** qix_enemy.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include "qix_enemy.h"

#define QIX_ENEMY_ANIM_FRAME_DELAY ((uint8_t)24u)

static uint16_t qix_rng_next(uint16_t *state)
{
    uint16_t x = *state;
    x ^= (uint16_t)(x << 7);
    x ^= (uint16_t)(x >> 9);
    x ^= (uint16_t)(x << 8);
    if (x == 0) x = 0xACE1u;
    *state = x;
    return x;
}

void qix_enemy_init(qix_enemy_t *e, uint8_t moves_per_frame, uint16_t seed)
{
    uint16_t r = 0;
    uint8_t idx = 0;
    const int8_t dirs[8][2] = {{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}};

    if (!e)
        return;
    e->moves_per_frame = (moves_per_frame == 0) ? 1u : moves_per_frame;
    e->anim_tick = 0u;
    e->anim_frame = 0u;
    e->rng = (seed == 0) ? 0xACE1u : seed;
    e->x = 84u;
    e->y = 80u;
    r = qix_rng_next(&e->rng);
    idx = (uint8_t)(r & 0x07u);
    e->dx = dirs[idx][0];
    e->dy = dirs[idx][1];
    e->active = true;
}

void qix_enemy_update(qix_enemy_t *e, uint8_t min_x, uint8_t max_x, uint8_t min_y, uint8_t max_y)
{
    const int8_t dirs[8][2] = {{1,0},{1,1},{0,1},{-1,1},{-1,0},{-1,-1},{0,-1},{1,-1}};
    uint16_t r = 0;
    uint8_t idx = 0;
    int16_t nx = 0;
    int16_t ny = 0;

    if (!e || !e->active)
        return;
    for (uint8_t step = 0; step < e->moves_per_frame; step++) {
        r = qix_rng_next(&e->rng);
        if ((r & 0x0Fu) == 0u) {
            idx = (uint8_t)((r >> 4) & 0x07u);
            e->dx = dirs[idx][0];
            e->dy = dirs[idx][1];
        }
        if ((r & 0x03u) == 0u)
            e->dx = (int8_t)(-e->dx);
        nx = (int16_t)e->x + (int16_t)e->dx;
        ny = (int16_t)e->y + (int16_t)e->dy;
        if (nx < (int16_t)min_x) {
            e->dx = 1;
            nx = (int16_t)e->x + e->dx;
        } else if (nx > (int16_t)max_x) {
            e->dx = -1;
            nx = (int16_t)e->x + e->dx;
        }
        if (ny < (int16_t)min_y) {
            e->dy = 1;
            ny = (int16_t)e->y + e->dy;
        } else if (ny > (int16_t)max_y) {
            e->dy = -1;
            ny = (int16_t)e->y + e->dy;
        }
        if (e->dx == 0 && e->dy == 0) {
            idx = (uint8_t)(qix_rng_next(&e->rng) & 0x07u);
            e->dx = dirs[idx][0];
            e->dy = dirs[idx][1];
            nx = (int16_t)e->x + e->dx;
            ny = (int16_t)e->y + e->dy;
        }
        e->x = (uint8_t)nx;
        e->y = (uint8_t)ny;
    }
    e->anim_tick++;
    if (e->anim_tick >= QIX_ENEMY_ANIM_FRAME_DELAY) {
        e->anim_tick = 0u;
        e->anim_frame++;
        if (e->anim_frame >= QIX_ENEMY_ANIM_FRAME_COUNT)
            e->anim_frame = 0u;
    }
}

void qix_enemy_render(const qix_enemy_t *e)
{
    uint8_t frame_tile_start = 0u;
    uint8_t x = 0u;
    uint8_t y = 0u;

    if (!e)
        return;
    if (!e->active) {
        for (uint8_t i = 0u; i < QIX_ENEMY_SPRITE_COUNT; i++)
            move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + i), 0u, 0u);
        return;
    }
    frame_tile_start = (uint8_t)(QIX_ENEMY_TILE_START +
        (uint8_t)(e->anim_frame * QIX_ENEMY_TILES_PER_FRAME));
    set_sprite_tile(QIX_ENEMY_SPRITE_ID, frame_tile_start);
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 1u), (uint8_t)(frame_tile_start + 1u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 2u), (uint8_t)(frame_tile_start + 2u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 3u), (uint8_t)(frame_tile_start + 3u));
    x = (uint8_t)(e->x - 4u);
    y = (uint8_t)(e->y - 4u);
    move_sprite(QIX_ENEMY_SPRITE_ID, x, y);
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 1u), (uint8_t)(x + 8u), y);
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 2u), x, (uint8_t)(y + 8u));
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 3u), (uint8_t)(x + 8u), (uint8_t)(y + 8u));
}
