/*
** EPITECH PROJECT, 2026
** main_menu_scene.h
** File description:
** Cartridge_mirror
*/

/**
 * @file main_menu_scene.h
 * @brief Cartridge game-selection scene API.
 */

#ifndef MAIN_MENU_SCENE_H_
#define MAIN_MENU_SCENE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"

/** @brief Scene name used for the cartridge game-selection scene. */
#define MAIN_MENU_SCENE_NAME "Main-Menu"

#define MAIN_MENU_TITLE_X ((uint8_t)6u)
#define MAIN_MENU_TITLE_Y ((uint8_t)4u)
#define MAIN_MENU_OPTION_X ((uint8_t)3u)

#define MAIN_MENU_BG_TILE_START (CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT)
#define MAIN_MENU_BG_TILE_COUNT 6u
#define MAIN_MENU_BG_WIDTH 20u
#define MAIN_MENU_BG_HEIGHT 18u

/** @brief Runtime state for the cartridge main menu. */
typedef struct main_menu_state_s {
    /** @brief True after menu video/resources have been initialized. */
    bool initialized;
    /** @brief Number of games visible in the current cartridge build. */
    uint8_t game_count;
    /** @brief First tile row used by selectable options. */
    uint8_t first_option_row;
    /** @brief Maximum number of games rendered without overflow. */
    uint8_t max_visible_games;
    /** @brief Currently selected game index. */
    uint8_t selected_option;
} main_menu_state_t;

/** @brief Cached main-menu text state used to skip unchanged redraws. */
typedef struct {
    /** @brief True after the cache has been populated. */
    bool ready;
    /** @brief Cached game count. */
    uint8_t game_count;
    /** @brief Cached first option row. */
    uint8_t first_option_row;
    /** @brief Cached maximum visible games. */
    uint8_t max_visible_games;
    /** @brief Cached selected option. */
    uint8_t selected_option;
} main_menu_text_cache_t;

/** @brief Allocate and initialize the cartridge main-menu scene. */
scene_t *main_menu_scene_create(void);
/** @brief Initialize main-menu runtime state and video resources. */
void main_menu_scene_ctor(main_menu_state_t *state);
/** @brief Tear down main-menu runtime state. */
void main_menu_scene_dtor(main_menu_state_t *state);
/** @brief Update main-menu selection and scene transitions. */
void main_menu_scene_update(main_menu_state_t *state, input_t *input, app_t *app);
/** @brief Render the cartridge main menu. */
void main_menu_scene_render(main_menu_state_t *state);

#endif /* MAIN_MENU_SCENE_H_ */
