/*
** EPITECH PROJECT, 2026
** qix_enemy.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include "qix_enemy.h"
#include "gb_random.h"

#define QIX_ENEMY_ANIM_FRAME_DELAY ((uint8_t)24u)

static const int8_t g_qix_enemy_dirs[8][2] = {
    {1, 0},
    {1, 1},
    {0, 1},
    {-1, 1},
    {-1, 0},
    {-1, -1},
    {0, -1},
    {1, -1}
};

static void qix_enemy_set_direction(qix_enemy_t *e, uint8_t index)
{
    e->dx = g_qix_enemy_dirs[index][0];
    e->dy = g_qix_enemy_dirs[index][1];
}

void qix_enemy_init(qix_enemy_t *e, uint8_t moves_per_frame, uint16_t seed)
{
    uint16_t r = 0;
    uint8_t idx = 0;

    if (!e)
        return;
    e->moves_per_frame = (moves_per_frame == 0) ? 1u : moves_per_frame;
    e->anim_tick = 0u;
    e->anim_frame = 0u;
    if (seed != 0u)
        gb_srand(seed);
    e->x = 84u;
    e->y = 80u;
    r = gb_rand();
    idx = (uint8_t)(r & 0x07u);
    qix_enemy_set_direction(e, idx);
    e->active = true;
}

void qix_enemy_update(qix_enemy_t *e, uint8_t min_x, uint8_t max_x,
    uint8_t min_y, uint8_t max_y)
{
    uint16_t r = 0;
    uint8_t idx = 0;
    int16_t nx = 0;
    int16_t ny = 0;

    if (!e || !e->active)
        return;
    for (uint8_t step = 0; step < e->moves_per_frame; step++) {
        r = gb_rand();
        if ((r & 0x0Fu) == 0u) {
            idx = (uint8_t)((r >> 4) & 0x07u);
            qix_enemy_set_direction(e, idx);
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
            idx = (uint8_t)(gb_rand() & 0x07u);
            qix_enemy_set_direction(e, idx);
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
