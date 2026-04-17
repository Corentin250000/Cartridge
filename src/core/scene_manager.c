/*
** EPITECH PROJECT, 2026
** scene_manager.c
** File description:
** Cartridge_mirror
*/

#include "scene_manager.h"

bool scene_manager_ctor(scene_manager_t *scene_manager)
{
    if (!scene_manager)
        return false;
    scene_manager->current_scene = NULL;
    return true;
}

void scene_manager_dtor(scene_manager_t *scene_manager)
{
    if (!scene_manager)
        return;
    if (scene_manager->current_scene && scene_manager->current_scene->dtor)
        scene_manager->current_scene->dtor(scene_manager->current_scene);
    scene_manager->current_scene = NULL;
    return;
}

bool scene_manager_set(scene_manager_t *scene_manager, scene_t *new_scene)
{
    if (!scene_manager || !new_scene)
        return false;
    if (scene_manager->current_scene && scene_manager->current_scene->dtor)
        scene_manager->current_scene->dtor(scene_manager->current_scene);
    scene_manager->current_scene = new_scene;
    return true;
}

void scene_manager_update(scene_manager_t *scene_manager, app_t *app)
{
    if (!scene_manager || !scene_manager->current_scene)
        return;
    if (scene_manager->current_scene->update)
        scene_manager->current_scene->update(scene_manager->current_scene, app);
    return;
}

void scene_manager_render(scene_manager_t *scene_manager, app_t *app)
{
    if (!scene_manager || !scene_manager->current_scene)
        return;
    if (scene_manager->current_scene->render)
        scene_manager->current_scene->render(scene_manager->current_scene, app);
    return;
}
