/*
** EPITECH PROJECT, 2026
** qix_game.h
** File description:
** Cartridge_mirror
*/

#ifndef QIX_GAME_H_
#define QIX_GAME_H_

#include <stdbool.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"
#include "qix_enemy.h"

#define QIX_MIN_X ((uint8_t)8u)
#define QIX_MAX_X ((uint8_t)160u)
#define QIX_MIN_Y ((uint8_t)16u)
#define QIX_MAX_Y ((uint8_t)152u)
#define QIX_ARENA_MIN_Y ((uint8_t)35u)
#define QIX_PLAYER_SPRITE_INDEX ((uint8_t)0u)
#define QIX_SPARX_SPRITE_INDEX ((uint8_t)1u)
#define QIX_SPRITE_COUNT ((uint8_t)2u)

typedef struct qix_sprite_s {
    uint8_t id;
    uint8_t tile;
    uint8_t x;
    uint8_t y;
    bool visible;
} qix_sprite_t;

typedef struct qix_state_s {
    bool initialized;
    qix_sprite_t sprites[QIX_SPRITE_COUNT];
    qix_enemy_t enemy;
    uint8_t nb_lifes;
    uint8_t captured_zone;
    uint16_t score;
    uint8_t sparx_direction;
    uint8_t sparx_frame;
    uint8_t sparx_move_tick;
} qix_state_t;

scene_t *qix_game_create(void);
void qix_game_ctor(qix_state_t *state);
void qix_game_dtor(qix_state_t *state);
void qix_game_update(qix_state_t *state, input_t *input, app_t *app);
void qix_game_render(qix_state_t *state);

#endif /* QIX_GAME_H_ */
