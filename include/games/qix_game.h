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

#define QIX_MIN_X ((uint8_t)8u)
#define QIX_MAX_X ((uint8_t)160u)
#define QIX_MIN_Y ((uint8_t)16u)
#define QIX_MAX_Y ((uint8_t)152u)

typedef struct qix_state_s {
    bool initialized;
    uint8_t player_x;
    uint8_t player_y;
} qix_state_t;

scene_t *qix_game_create(void);
void qix_game_ctor(qix_state_t *state);
void qix_game_dtor(qix_state_t *state);
void qix_game_update(qix_state_t *state, input_t *input);
void qix_game_render(qix_state_t *state);

#endif /* QIX_GAME_H_ */
