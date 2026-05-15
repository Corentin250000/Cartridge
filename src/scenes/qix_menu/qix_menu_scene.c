/*
** EPITECH PROJECT, 2026
** qix_menu_scene.c
** File description:
** Cartridge_mirror
*/

/**
 * @file qix_menu_scene.c
 * @brief Qix menu scene adapter callbacks and allocation.
 */

#include "qix_menu_scene.h"
#include "app.h"

static void qix_menu_scene_update_cb(scene_t *scene, app_t *app)
{
    qix_menu_state_t *state = (qix_menu_state_t *)scene->state;

    if (!app)
        return;
    if (!state->initialized)
        qix_menu_scene_ctor(state);
    qix_menu_scene_update(state, &app->input, app);
}

static void qix_menu_scene_render_cb(scene_t *scene, app_t *app)
{
    qix_menu_state_t *state = (qix_menu_state_t *)scene->state;

    (void)app;
    qix_menu_scene_render(state);
}

static void qix_menu_scene_dtor_cb(scene_t *scene)
{
    qix_menu_state_t *state = (qix_menu_state_t *)scene->state;

    qix_menu_scene_dtor(state);
}

scene_t *qix_menu_scene_create(void)
{
    static qix_menu_state_t qix_menu_state;
    static scene_t qix_menu_scene = {
        QIX_MENU_SCENE_NAME,
        &qix_menu_state,
        qix_menu_scene_update_cb,
        qix_menu_scene_render_cb,
        qix_menu_scene_dtor_cb
    };

    return &qix_menu_scene;
}
