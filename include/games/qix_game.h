/*
** EPITECH PROJECT, 2026
** qix_game.h
** File description:
** Cartridge_mirror
*/

/**
 * @file qix_game.h
 * @brief Qix game state, save format, and scene API.
 */

#ifndef QIX_GAME_H_
#define QIX_GAME_H_

#include <stdbool.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"
#include "qix_enemy.h"

/** @brief Stable registry and save-system name for Qix. */
#define QIX_GAME_NAME "Qix"
/** @brief Serialized Qix save payload size. */
#define QIX_SIZE (18u)

#define QIX_MIN_X ((uint8_t)8u)
#define QIX_MAX_X ((uint8_t)160u)
#define QIX_MIN_Y ((uint8_t)16u)
#define QIX_MAX_Y ((uint8_t)152u)
#define QIX_ARENA_MIN_Y ((uint8_t)35u)
#define QIX_PLAYER_SPRITE_INDEX ((uint8_t)0u)
#define QIX_SPARX_FIRST_INDEX ((uint8_t)1u)
#define QIX_SPARX_COUNT ((uint8_t)3u)
#define QIX_SPARX_SPRITE_INDEX QIX_SPARX_FIRST_INDEX
#define QIX_SPRITE_COUNT ((uint8_t)(1u + QIX_SPARX_COUNT))
#define QIX_LIFE_SPRITE_ID ((uint8_t)20u)
#define QIX_GRID_WIDTH ((uint8_t)20u)
#define QIX_GRID_HEIGHT ((uint8_t)16u)
#define QIX_GRID_SIZE ((uint16_t)(QIX_GRID_WIDTH * QIX_GRID_HEIGHT))
#define QIX_GRID_BG_Y ((uint8_t)2u)
#define QIX_CELL_EMPTY ((uint8_t)0u)
#define QIX_CELL_WALL ((uint8_t)1u)
#define QIX_CELL_TRAIL ((uint8_t)2u)
#define QIX_CELL_FILL ((uint8_t)3u)
#define QIX_CELL_MARK ((uint8_t)0x80u)

#define QIX_MOVE_DELAY ((uint8_t)5u)
#define QIX_CAPTURE_TARGET ((uint8_t)75u)
#define QIX_QUOTA_MAX ((uint8_t)90u)
#define QIX_LEVEL_MAX ((uint8_t)30u)
#define QIX_INNER_WIDTH ((uint8_t)(QIX_GRID_WIDTH - 2u))
#define QIX_INNER_HEIGHT ((uint8_t)(QIX_GRID_HEIGHT - 2u))
#define QIX_INNER_SIZE ((uint8_t)(QIX_INNER_WIDTH * QIX_INNER_HEIGHT))

/** @brief Number of initials stored for a Qix player tag. */
#define QIX_TAG_SIZE 3u
/** @brief Number of leaderboard entries persisted in SRAM. */
#define QIX_LEADERBOARD_ENTRY_COUNT 3u

/** @brief One Qix leaderboard entry. */
typedef struct qix_save_slot_s {
    /** @brief Three-character player initials. */
    char tag[QIX_TAG_SIZE];
    /** @brief Score value stored for the tag. */
    uint16_t score;
} qix_save_slot_t;

/** @brief Complete Qix SRAM payload. */
typedef struct qix_save_s {
    /** @brief Top leaderboard entries. */
    qix_save_slot_t slots[QIX_LEADERBOARD_ENTRY_COUNT];
    /** @brief Tag of the current player prompted in the menu. */
    char current_tag[QIX_TAG_SIZE];
} qix_save_t;

/** @brief Hardware sprite descriptor used by Qix rendering. */
typedef struct qix_sprite_s {
    /** @brief OAM sprite id. */
    uint8_t id;
    /** @brief Tile index displayed by the sprite. */
    uint8_t tile;
    /** @brief Sprite X coordinate in pixels. */
    uint8_t x;
    /** @brief Sprite Y coordinate in pixels. */
    uint8_t y;
    /** @brief Whether the sprite is shown this frame. */
    bool visible;
} qix_sprite_t;

/** @brief Runtime state for the Qix scene. */
typedef struct qix_state_s {
    /** @brief True after Qix video/state initialization has run. */
    bool initialized;
    /** @brief Sprites owned by Qix. */
    qix_sprite_t sprites[QIX_SPRITE_COUNT];
    qix_enemy_t enemy;
    uint8_t nb_lifes;
    uint8_t captured_zone;
    uint16_t score;
    uint8_t quota;
    uint8_t level;
    uint8_t sparx_count;
    uint8_t sparx_direction[QIX_SPARX_COUNT];
    uint8_t sparx_frame;
    uint8_t sparx_move_tick;
    uint8_t player_grid_x;
    uint8_t player_grid_y;
    uint8_t move_tick;
    uint8_t board_dirty;
    bool drawing;
    bool menu_requested;
    bool game_over;
    bool board_full_dirty;
    uint8_t board_dirty_count;
    qix_save_t data;
    uint8_t board[QIX_GRID_SIZE];
    uint8_t board_dirty_cells[QIX_INNER_SIZE];
} qix_state_t;

/** @brief Cached data for the Qix scene. */
typedef struct qix_render_cache_s {
    uint8_t player_x;
    uint8_t player_y;
    bool player_visible;
    uint8_t sparx_x[QIX_SPARX_COUNT];
    uint8_t sparx_y[QIX_SPARX_COUNT];
    uint8_t sparx_tile[QIX_SPARX_COUNT];
    bool sparx_visible[QIX_SPARX_COUNT];
    uint8_t enemy_x;
    uint8_t enemy_y;
    uint8_t enemy_anim_frame;
    bool enemy_active;
    uint8_t nb_lifes;
    uint8_t captured_zone;
    uint8_t quota;
    uint16_t score;
    uint8_t board_dirty_token;
    bool game_over;
    uint8_t board[QIX_GRID_SIZE];
} qix_render_cache_t;

/** @brief Enumeration of possible Qix sparx directions. */
enum qix_sparx_direction_e {
    QIX_SPARX_RIGHT = 0u,
    QIX_SPARX_DOWN = 1u,
    QIX_SPARX_LEFT = 2u,
    QIX_SPARX_UP = 3u
};

/** @brief Allocate and initialize the Qix scene object. */
scene_t *qix_game_create(void);
/** @brief Initialize Qix runtime state and video resources. */
void qix_game_ctor(qix_state_t *state);
/** @brief Tear down Qix runtime state. */
void qix_game_dtor(qix_state_t *state);
/** @brief Update Qix gameplay for one frame. */
void qix_game_update(qix_state_t *state, input_t *input, app_t *app);
/** @brief Render Qix for one frame. */
void qix_game_render(qix_state_t *state);

#endif /* QIX_GAME_H_ */
