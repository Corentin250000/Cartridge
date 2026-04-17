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
#include "scene.h"

typedef struct scene_manager_s {
    scene_t *current_scene;
} scene_manager_t;

bool scene_manager_ctor(scene_manager_t *scene_manager);
void scene_manager_dtor(scene_manager_t *scene_manager);
bool scene_manager_set(scene_manager_t *scene_manager, scene_t *new_scene);
void scene_manager_update(scene_manager_t *scene_manager, app_t *app);
void scene_manager_render(scene_manager_t *scene_manager, app_t *app);

#endif /* SCENE_MANAGER_H_ */
