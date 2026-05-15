/*
** EPITECH PROJECT, 2026
** qix_enemy.h
** File description:
** Cartridge_mirror
*/

#ifndef QIX_ENEMY_H_
#define QIX_ENEMY_H_

#include <stdint.h>
#include <stdbool.h>
Limited cone
#define QIX_ENEMY_SPRITE_ID ((uint8_t)5u)
#define QIX_ENEMY_SPRITE_COUNT ((uint8_t)4u)
#define QIX_ENEMY_TILE_START ((uint8_t)16u)
#define QIX_ENEMY_TILES_PER_FRAME ((uint8_t)4u)
#define QIX_ENEMY_ANIM_FRAME_COUNT ((uint8_t)4u)
#define QIX_ENEMY_TILE_COUNT ((uint8_t)16u)

typedef struct qix_enemy_s {
    uint8_t x;
    uint8_t y;
    int8_t dx;
    int8_t dy;
    uint8_t moves_per_frame;
    uint8_t anim_tick;
    uint8_t anim_frame;
    uint16_t rng;
    bool active;
} qix_enemy_t;

void qix_enemy_init(qix_enemy_t *e, uint8_t moves_per_frame, uint16_t seed);
void qix_enemy_update(qix_enemy_t *e, uint8_t min_x, uint8_t max_x, uint8_t min_y, uint8_t max_y);
void qix_enemy_render(const qix_enemy_t *e);

#endif /* QIX_ENEMY_H_ */
