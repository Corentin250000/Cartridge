/*
** EPITECH PROJECT, 2026
** scene_manager.h
** File description:
** Cartridge_mirror
*/

#ifndef SCENE_MANAGER_H_
#define SCENE_MANAGER_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "scene.h"
#include "audio.h"

#define SCENE_TRANSITION_STEP_FRAMES ((uint8_t)10u)
#define SCENE_TRANSITION_HOLD_FRAMES ((uint8_t)10u)
#define SCENE_TRANSITION_MAX_STEP ((uint8_t)3u)

typedef enum scene_transition_phase_e {
    SCENE_TRANSITION_FADE_TO_BLACK,
    SCENE_TRANSITION_HOLD_BLACK,
    SCENE_TRANSITION_FADE_FROM_BLACK,
    SCENE_TRANSITION_DONE
} scene_transition_phase_t;

typedef struct scene_manager_s {
    scene_t *current_scene;
    scene_t *pending_scene;
    scene_transition_phase_t transition_phase;
    uint8_t transition_step;
    uint8_t transition_counter;
    uint8_t source_bgp;
    uint8_t source_obp0;
    uint8_t source_obp1;
    uint8_t target_bgp;
    uint8_t target_obp0;
    uint8_t target_obp1;
} scene_manager_t;

bool scene_manager_ctor(scene_manager_t *scene_manager);
void scene_manager_dtor(scene_manager_t *scene_manager);
bool scene_manager_set(scene_manager_t *scene_manager, scene_t *new_scene);
bool scene_manager_transition_to(scene_manager_t *scene_manager, scene_t *new_scene, audio_t *audio);
void scene_manager_update(scene_manager_t *scene_manager, app_t *app);
void scene_manager_render(scene_manager_t *scene_manager, app_t *app);

#endif /* SCENE_MANAGER_H_ */
