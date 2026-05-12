/*
** EPITECH PROJECT, 2026
** termina_game.h
** File description:
** Cartridge_mirror
*/

#ifndef TERMINA_GAME_H_
#define TERMINA_GAME_H_

#include <stdbool.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"

#define TERMINA_ACTION_COUNT ((uint8_t)4u)
#define TERMINA_RESULT_FRAMES ((uint8_t)55u)
#define TERMINA_PLAYER_MAX_HP ((uint8_t)100u)
#define TERMINA_ENEMY_MAX_HP ((uint8_t)80u)
#define TERMINA_ENEMY_SPRITE_COUNT ((uint8_t)32u)
#define TERMINA_ENEMY_TILE_COUNT ((uint8_t)32u)
#define TERMINA_MENU_OPTION_COUNT ((uint8_t)3u)
#define TERMINA_COIN_OPTION_COUNT ((uint8_t)2u)
#define TERMINA_ULTIMATE_DAMAGE ((uint8_t)50u)
#define TERMINA_ULTIMATE_CHANCE ((uint8_t)5u)

typedef enum termina_mode_e {
    TERMINA_MODE_MENU,
    TERMINA_MODE_ACTION,
    TERMINA_MODE_COINFLIP,
    TERMINA_MODE_TARGET,
    TERMINA_MODE_RESULT,
    TERMINA_MODE_END
} termina_mode_t;

typedef enum termina_action_e {
    TERMINA_ACTION_ATTACK,
    TERMINA_ACTION_BLOCK,
    TERMINA_ACTION_DODGE,
    TERMINA_ACTION_LEAVE
} termina_action_t;

typedef enum termina_menu_option_e {
    TERMINA_MENU_NEW_GAME,
    TERMINA_MENU_OPTIONS,
    TERMINA_MENU_LEAVE
} termina_menu_option_t;

typedef enum termina_coin_option_e {
    TERMINA_COIN_HEAD,
    TERMINA_COIN_TAIL
} termina_coin_option_t;

typedef struct termina_state_s {
    bool initialized;
    bool quit_requested;
    bool menu_requested;
    bool game_requested;
    bool start_in_combat;
    uint8_t mode;
    uint8_t cursor;
    uint8_t player_hp;
    uint8_t enemy_hp;
    uint8_t result_timer;
    uint8_t rng;
    uint8_t ultimate_pending;
    const char *message;
    const char *sub_message;
} termina_state_t;

scene_t *termina_game_create(void);
scene_t *termina_game_create_combat(void);
void termina_game_ctor(termina_state_t *state);
void termina_game_dtor(termina_state_t *state);
void termina_game_reset(termina_state_t *state);
void termina_game_update(termina_state_t *state, input_t *input);
void termina_game_render(termina_state_t *state);

#endif /* TERMINA_GAME_H_ */
