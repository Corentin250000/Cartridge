/*
** EPITECH PROJECT, 2026
** termina_menu_scene.h
** File description:
** Cartridge_mirror
*/

/**
 * @file termina_menu_scene.h
 * @brief Termina pre-game menu and leaderboard scene API.
 */

#ifndef TERMINA_MENU_SCENE_H_
#define TERMINA_MENU_SCENE_H_

#include <stdbool.h>
#include <stdint.h>
#include "app.h"
#include "input.h"
#include "scene.h"
#include "termina_game.h"

/** @brief Scene name used for the Termina menu scene. */
#define TERMINA_MENU_SCENE_NAME "Termina-Menu"

/** @brief Runtime state for the Termina menu scene. */
typedef struct termina_menu_state_s {
    /** @brief True after menu video/resources have been initialized. */
    bool initialized;
    /** @brief Set when the menu should return to cartridge navigation. */
    bool quit_requested;
    /** @brief Set when the menu should start combat. */
    bool game_requested;
    /** @brief True while initials are being edited. */
    bool editing_tag;
    /** @brief Currently selected menu option. */
    uint8_t selected_option;
    /** @brief Index of the currently edited initials character. */
    uint8_t selected_tag_char;
    /** @brief Loaded Termina save/leaderboard payload. */
    termina_save_t data;
} termina_menu_state_t;

/** @brief Cached Termina menu text state used to skip unchanged redraws. */
typedef struct termina_menu_text_cache_s {
    /** @brief True after the cache has been populated. */
    bool ready;
    /** @brief Cached selected menu option. */
    uint8_t selected_option;
    /** @brief Cached tag-editing mode. */
    bool editing_tag;
    /** @brief Cached selected initials character. */
    uint8_t selected_tag_char;
    /** @brief Cached leaderboard row count. */
    uint8_t score_count;
    /** @brief Cached current tag. */
    char current_tag[TERMINA_TAG_SIZE];
    /** @brief Cached leaderboard entries. */
    termina_save_slot_t slots[TERMINA_LEADERBOARD_ENTRY_COUNT];
} termina_menu_text_cache_t;

/** @brief Allocate and initialize the Termina menu scene. */
scene_t *termina_menu_scene_create(void);
/** @brief Initialize Termina menu runtime state and video resources. */
void termina_menu_scene_ctor(termina_menu_state_t *state);
/** @brief Tear down Termina menu runtime state. */
void termina_menu_scene_dtor(termina_menu_state_t *state);
/** @brief Update Termina menu input and transitions. */
void termina_menu_scene_update(termina_menu_state_t *state, input_t *input,
    app_t *app);
/** @brief Render the Termina menu and leaderboard. */
void termina_menu_scene_render(termina_menu_state_t *state);

#endif /* TERMINA_MENU_SCENE_H_ */
