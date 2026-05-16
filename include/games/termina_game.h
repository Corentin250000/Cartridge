/*
** EPITECH PROJECT, 2026
** termina_game.h
** File description:
** Cartridge_mirror
*/

/**
 * @file termina_game.h
 * @brief Termina combat game state, save format, and scene API.
 */

#ifndef TERMINA_GAME_H_
#define TERMINA_GAME_H_

#include <stdbool.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"

/** @brief Stable registry and save-system name for Termina. */
#define TERMINA_GAME_NAME "Termina"
/** @brief Serialized Termina save payload size. */
#define TERMINA_SIZE (15u)

#define TERMINA_ACTION_COUNT ((uint8_t)5u)
#define TERMINA_ITEM_COUNT ((uint8_t)5u)
#define TERMINA_RESULT_FRAMES ((uint8_t)55u)
#define TERMINA_WAVE_SCALE_RESULT_FRAMES ((uint8_t)120u)
#define TERMINA_PLAYER_MAX_HP ((uint8_t)100u)
#define TERMINA_PLAYER_MAX_SP ((uint8_t)100u)
#define TERMINA_ENEMY_MAX_HP ((uint8_t)80u)
#define TERMINA_ENEMY_BASE_DAMAGE ((uint8_t)14u)
#define TERMINA_ACTOR_SPRITE_COUNT ((uint8_t)16u)
#define TERMINA_PLAYER_SPRITE_COUNT TERMINA_ACTOR_SPRITE_COUNT
#define TERMINA_ENEMY_SPRITE_COUNT TERMINA_ACTOR_SPRITE_COUNT
#define TERMINA_ENEMY_TILE_COUNT ((uint8_t)32u)
#define TERMINA_MENU_OPTION_COUNT ((uint8_t)2u)
#define TERMINA_COIN_OPTION_COUNT ((uint8_t)2u)
#define TERMINA_ULTIMATE_DAMAGE ((uint8_t)50u)
#define TERMINA_ULTIMATE_CHANCE ((uint8_t)5u)
#define TERMINA_WAVE_SCALE_INTERVAL ((uint8_t)5u)
#define TERMINA_WAVE_SCALE_AMOUNT ((uint8_t)5u)
#define TERMINA_DYNAMIC_MESSAGE_SIZE ((uint8_t)21u)
#define TERMINA_HIT_EFFECT_FRAMES ((uint8_t)12u)
#define TERMINA_BLOCK_EFFECT_FRAMES ((uint8_t)8u)

/** @brief Number of initials stored for a Termina player tag. */
#define TERMINA_TAG_SIZE 3u
/** @brief Number of leaderboard entries persisted in SRAM. */
#define TERMINA_LEADERBOARD_ENTRY_COUNT 3u

/** @brief One Termina leaderboard entry. */
typedef struct termina_save_slot_s {
    /** @brief Three-character player initials. */
    char tag[TERMINA_TAG_SIZE];
    /** @brief Highest defeated wave for this tag. */
    uint8_t wave;
} termina_save_slot_t;

/** @brief Complete Termina SRAM payload. */
typedef struct termina_save_s {
    /** @brief Top leaderboard entries. */
    termina_save_slot_t slots[TERMINA_LEADERBOARD_ENTRY_COUNT];
    /** @brief Tag of the current player prompted in the menu. */
    char current_tag[TERMINA_TAG_SIZE];
} termina_save_t;

/** @brief Current Termina gameplay screen/state. */
typedef enum termina_mode_e {
    /** @brief Main combat action menu. */
    TERMINA_MODE_ACTION,
    /** @brief Coin flip prediction prompt. */
    TERMINA_MODE_COINFLIP,
    /** @brief Combat item selection prompt. */
    TERMINA_MODE_ITEM,
    /** @brief Target selection phase for pending attacks. */
    TERMINA_MODE_TARGET,
    /** @brief Result message display phase. */
    TERMINA_MODE_RESULT,
    /** @brief End-of-run screen. */
    TERMINA_MODE_END
} termina_mode_t;

/** @brief Actions selectable during combat. */
typedef enum termina_action_e {
    /** @brief Standard attack action. */
    TERMINA_ACTION_ATTACK,
    /** @brief Defensive block action. */
    TERMINA_ACTION_BLOCK,
    /** @brief Use a consumable combat item. */
    TERMINA_ACTION_ITEM,
    /** @brief Dodge action resolved by chance. */
    TERMINA_ACTION_DODGE,
    /** @brief Leave combat and return to menu. */
    TERMINA_ACTION_LEAVE
} termina_action_t;

/** @brief Consumable Termina combat items. */
typedef enum termina_item_e {
    /** @brief Blue vial restores a small amount of HP. */
    TERMINA_ITEM_BLUE_VIAL,
    /** @brief Light blue vial restores a large amount of HP. */
    TERMINA_ITEM_LIGHT_BLUE_VIAL,
    /** @brief Pep pills restore SP. */
    TERMINA_ITEM_PEP_PILLS,
    /** @brief Murky vial damages the enemy. */
    TERMINA_ITEM_MURKY_VIAL,
    /** @brief Gasoline canister deals heavy fire damage. */
    TERMINA_ITEM_GASOLINE_CANISTER
} termina_item_t;

/** @brief Options on the Termina title/menu screen. */
typedef enum termina_menu_option_e {
    /** @brief Start a new combat run. */
    TERMINA_MENU_NEW_GAME,
    /** @brief Leave Termina and return to cartridge navigation. */
    TERMINA_MENU_LEAVE
} termina_menu_option_t;

/** @brief Coin flip prediction choices. */
typedef enum termina_coin_option_e {
    /** @brief Predict heads. */
    TERMINA_COIN_HEAD,
    /** @brief Predict tails. */
    TERMINA_COIN_TAIL
} termina_coin_option_t;

/** @brief Runtime state for Termina. */
typedef struct termina_state_s {
    /** @brief True once video/resources have been initialized. */
    bool initialized;
    /** @brief Set when combat should return to the Termina menu. */
    bool menu_requested;
    /** @brief Current `termina_mode_t` value. */
    uint8_t mode;
    /** @brief Current combat menu cursor. */
    uint8_t cursor;
    /** @brief Consumable combat item counts. */
    uint8_t item_counts[TERMINA_ITEM_COUNT];
    /** @brief Player hit points. */
    uint8_t player_hp;
    /** @brief Player skill points. */
    uint8_t player_sp;
    /** @brief Enemy hit points. */
    uint8_t enemy_hp;
    /** @brief Current run score, incremented once per defeated enemy. */
    uint8_t score;
    /** @brief Frames remaining for result message display. */
    uint8_t result_timer;
    /** @brief Non-zero when an ultimate attack is awaiting target resolution. */
    uint8_t ultimate_pending;
    /** @brief Non-zero while drawing the wave scaling notice. */
    uint8_t wave_scale_notice;
    /** @brief Frame counter used by low-cost idle animation. */
    uint8_t anim_tick;
    /** @brief Remaining frames for the enemy hit feedback effect. */
    uint8_t enemy_hit_timer;
    /** @brief Remaining frames for the player hit feedback effect. */
    uint8_t player_hit_timer;
    /** @brief Remaining frames for the player block feedback effect. */
    uint8_t player_block_timer;
    /** @brief Primary status message. */
    const char *message;
    /** @brief Secondary status message. */
    const char *sub_message;
    /** @brief Small reusable buffer for numeric combat messages. */
    char dynamic_message[TERMINA_DYNAMIC_MESSAGE_SIZE];
    /** @brief Loaded Termina save/leaderboard payload. */
    termina_save_t data;
} termina_state_t;

/** @brief Allocate and initialize the Termina combat scene. */
scene_t *termina_game_create(void);
/** @brief Allocate and initialize the Termina combat scene. */
scene_t *termina_game_create_combat(void);
/** @brief Initialize Termina runtime state and video resources. */
void termina_game_ctor(termina_state_t *state);
/** @brief Tear down Termina runtime state. */
void termina_game_dtor(termina_state_t *state);
/** @brief Reset Termina gameplay variables to combat defaults. */
void termina_game_reset(termina_state_t *state);
/** @brief Start or restart a combat run. */
void termina_game_start_combat(termina_state_t *state);
/** @brief Update Termina for one frame. */
void termina_game_update(termina_state_t *state, input_t *input);
/** @brief Render Termina for one frame. */
void termina_game_render(termina_state_t *state);

#endif /* TERMINA_GAME_H_ */
