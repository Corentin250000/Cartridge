/*
** EPITECH PROJECT, 2026
** scene_manager.h
** File description:
** Cartridge_mirror
*/

/**
 * @file scene_manager.h
 * @brief Scene ownership and fade transition controller.
 */

#ifndef SCENE_MANAGER_H_
#define SCENE_MANAGER_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "scene.h"
#include "audio.h"

/** @brief Frames spent on each palette fade step. */
#define SCENE_TRANSITION_STEP_FRAMES ((uint8_t)10u)
/** @brief Frames spent on the fully black transition hold. */
#define SCENE_TRANSITION_HOLD_FRAMES ((uint8_t)10u)
/** @brief Number of palette fade steps before black. */
#define SCENE_TRANSITION_MAX_STEP ((uint8_t)3u)

/** @brief Current phase of a scene transition. */
typedef enum scene_transition_phase_e {
    /** @brief Fade current palettes toward black. */
    SCENE_TRANSITION_FADE_TO_BLACK,
    /** @brief Keep the screen black while scenes are swapped. */
    SCENE_TRANSITION_HOLD_BLACK,
    /** @brief Fade target palettes back from black. */
    SCENE_TRANSITION_FADE_FROM_BLACK,
    /** @brief No transition is active. */
    SCENE_TRANSITION_DONE
} scene_transition_phase_t;

/** @brief Scene manager state and transition palette cache. */
typedef struct scene_manager_s {
    /** @brief Scene currently receiving update/render callbacks. */
    scene_t *current_scene;
    /** @brief Scene waiting to replace the current scene after fade-out. */
    scene_t *pending_scene;
    /** @brief ROM bank containing the current scene object and callbacks. */
    uint8_t current_scene_bank;
    /** @brief ROM bank containing the pending scene object and callbacks. */
    uint8_t pending_scene_bank;
    /** @brief Current transition phase. */
    scene_transition_phase_t transition_phase;
    /** @brief Current fade step. */
    uint8_t transition_step;
    /** @brief Frame counter inside the current transition phase. */
    uint8_t transition_counter;
    /** @brief Source background palette captured before fade-out. */
    uint8_t source_bgp;
    /** @brief Source object palette 0 captured before fade-out. */
    uint8_t source_obp0;
    /** @brief Source object palette 1 captured before fade-out. */
    uint8_t source_obp1;
    /** @brief Target background palette captured for fade-in. */
    uint8_t target_bgp;
    /** @brief Target object palette 0 captured for fade-in. */
    uint8_t target_obp0;
    /** @brief Target object palette 1 captured for fade-in. */
    uint8_t target_obp1;
} scene_manager_t;

/** @brief Initialize an empty scene manager. */
bool scene_manager_ctor(scene_manager_t *scene_manager);
/** @brief Destroy the active and pending scenes. */
void scene_manager_dtor(scene_manager_t *scene_manager);
/** @brief Replace the active scene immediately. */
bool scene_manager_set(scene_manager_t *scene_manager, scene_t *new_scene);
/** @brief Replace the active scene immediately and record its ROM bank. */
bool scene_manager_set_bank(scene_manager_t *scene_manager, scene_t *new_scene,
    uint8_t scene_bank);
/** @brief Start a fade transition toward a new scene. */
bool scene_manager_transition_to(scene_manager_t *scene_manager, scene_t *new_scene, audio_t *audio);
/** @brief Start a fade transition toward a scene in a specific ROM bank. */
bool scene_manager_transition_to_bank(scene_manager_t *scene_manager,
    scene_t *new_scene, uint8_t scene_bank, audio_t *audio);
/** @brief Create a banked scene through a fixed-bank trampoline and transition to it. */
bool scene_manager_transition_to_factory_bank(scene_manager_t *scene_manager,
    scene_t *(*create_scene)(void), uint8_t scene_bank, audio_t *audio);
/** @brief Update transition state or the current scene. */
void scene_manager_update(scene_manager_t *scene_manager, app_t *app);
/** @brief Render the current scene when it is visible. */
void scene_manager_render(scene_manager_t *scene_manager, app_t *app);

#endif /* SCENE_MANAGER_H_ */
