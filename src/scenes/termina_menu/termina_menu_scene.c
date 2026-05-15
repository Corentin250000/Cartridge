/*
** EPITECH PROJECT, 2026
** termina_menu_scene.c
** File description:
** Cartridge_mirror
*/

/**
 * @file termina_menu_scene.c
 * @brief Termina menu scene adapter callbacks and allocation.
 */

#include "termina_menu_scene.h"
#include "app.h"
#include "main_menu_scene.h"
#include "scene_manager.h"

static void termina_menu_scene_update_cb(scene_t *scene, app_t *app)
{
    termina_menu_state_t *state = (termina_menu_state_t *)scene->state;

    if (!app)
        return;
    if (!state->initialized)
        termina_menu_scene_ctor(state);
    termina_menu_scene_update(state, &app->input, app);
}

static void termina_menu_scene_render_cb(scene_t *scene, app_t *app)
{
    termina_menu_state_t *state = (termina_menu_state_t *)scene->state;

    (void)app;
    termina_menu_scene_render(state);
}

static void termina_menu_scene_dtor_cb(scene_t *scene)
{
    termina_menu_state_t *state = (termina_menu_state_t *)scene->state;

    termina_menu_scene_dtor(state);
}

scene_t *termina_menu_scene_create(void)
{
    static termina_menu_state_t termina_menu_state;
    static scene_t termina_menu_scene = {
        TERMINA_MENU_SCENE_NAME,
        &termina_menu_state,
        termina_menu_scene_update_cb,
        termina_menu_scene_render_cb,
        termina_menu_scene_dtor_cb
    };

    return &termina_menu_scene;
}
