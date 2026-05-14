/*
** EPITECH PROJECT, 2026
** qix_menu_scene.h
** File description:
** Cartridge_mirror
*/

/**
 * @file qix_menu_scene.h
 * @brief Qix pre-game menu and leaderboard scene API.
 */

#ifndef QIX_MENU_SCENE_H_
#define QIX_MENU_SCENE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "scene.h"
#include "input.h"
#include "qix_game.h"

/** @brief Scene name used for the Qix menu scene. */
#define QIX_MENU_SCENE_NAME "Qix-Menu"

#define QIX_MENU_OPTION_COUNT 2u
#define QIX_MENU_OPTION_Y ((uint8_t)15u)
#define QIX_MENU_FIRST_OPTION_X ((uint8_t)2u)
#define QIX_MENU_X_OFFSET ((uint8_t)9u)

#define QIX_MENU_BG_TILE_START (CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT)
#define QIX_MENU_BG_TILE_COUNT 53U
#define QIX_MENU_BG_WIDTH 20u
#define QIX_MENU_BG_HEIGHT 18u

/** @brief Runtime state for the Qix menu scene. */
typedef struct qix_menu_state_s {
    /** @brief True after menu video/resources have been initialized. */
    bool initialized;
    /** @brief Currently selected menu option. */
    uint8_t selected_option;
    /** @brief True while initials are being edited. */
    bool editing_tag;
    /** @brief Index of the currently edited initials character. */
    uint8_t selected_tag_char;
    /** @brief Loaded Qix save/leaderboard payload. */
    qix_save_t data;
} qix_menu_state_t;

/** @brief Cached Qix menu text state used to skip unchanged redraws. */
typedef struct {
    /** @brief True after the cache has been populated. */
    bool ready;
    /** @brief Cached selected option. */
    uint8_t selected_option;
    /** @brief Cached tag-editing mode. */
    bool editing_tag;
    /** @brief Cached selected initials character. */
    uint8_t selected_tag_char;
    /** @brief Cached null-terminated current tag. */
    char current_tag[QIX_TAG_SIZE + 1];
} qix_menu_text_cache_t;

/** @brief Allocate and initialize the Qix menu scene. */
scene_t *qix_menu_scene_create(void);
/** @brief Initialize Qix menu runtime state and video resources. */
void qix_menu_scene_ctor(qix_menu_state_t *state);
/** @brief Tear down Qix menu runtime state. */
void qix_menu_scene_dtor(qix_menu_state_t *state);
/** @brief Update Qix menu input and transitions. */
void qix_menu_scene_update(qix_menu_state_t *state, input_t *input, app_t *app);
/** @brief Render the Qix menu and leaderboard. */
void qix_menu_scene_render(qix_menu_state_t *state);

#endif /* QIX_MENU_SCENE_H_ */
