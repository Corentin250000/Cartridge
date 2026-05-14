/*
** EPITECH PROJECT, 2026
** persona_menu_scene.h
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_menu_scene.h
 * @brief Persona save/new-game menu scene API.
 */

#ifndef PERSONA_MENU_SCENE_H_
#define PERSONA_MENU_SCENE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"

/** @brief Scene name used for the Persona menu scene. */
#define PERSONA_MENU_SCENE_NAME "Persona-Menu"

#define PERSONA_MENU_OPTION_X ((uint8_t)3u)
#define PERSONA_MENU_OPTION_COUNT ((uint8_t)3u)
#define PERSONA_MENU_FIRST_OPTION_ROW ((uint8_t)8u)

/** @brief Runtime state for the Persona menu scene. */
typedef struct persona_menu_state_s {
    /** @brief True after menu video/resources have been initialized. */
    bool initialized;
    /** @brief True when a valid Persona save exists. */
    bool save_data_exists;
    /** @brief Currently selected menu option. */
    uint8_t selected_option;
} persona_menu_state_t;

/** @brief Cached Persona menu text state used to skip unchanged redraws. */
typedef struct {
    /** @brief True after the cache has been populated. */
    bool ready;
    /** @brief Cached save-exists state. */
    bool save_data_exists;
    /** @brief Cached selected option. */
    uint8_t selected_option;
} persona_menu_text_cache_t;

/** @brief Allocate and initialize the Persona menu scene. */
scene_t *persona_menu_scene_create(void);
/** @brief Initialize Persona menu runtime state and video resources. */
void persona_menu_scene_ctor(persona_menu_state_t *state);
/** @brief Tear down Persona menu runtime state. */
void persona_menu_scene_dtor(persona_menu_state_t *state);
/** @brief Update Persona menu input and transitions. */
void persona_menu_scene_update(persona_menu_state_t *state, input_t *input, app_t *app);
/** @brief Render the Persona menu. */
void persona_menu_scene_render(persona_menu_state_t *state);

#endif /* PERSONA_MENU_SCENE_H_ */
