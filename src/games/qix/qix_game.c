/*
** EPITECH PROJECT, 2026
** qix_game.c
** File description:
** Cartridge_mirror
*/

/**
 * @file qix_game.c
 * @brief Qix scene adapter callbacks and allocation.
 */

#include "qix_game.h"
#include "app.h"
#include "scene_manager.h"
#include "qix_menu_scene.h"

static void qix_scene_update(scene_t *scene, app_t *app)
{
    qix_state_t *state = (qix_state_t *)scene->state;

    if (!app)
        return;
    if (!state->initialized)
        qix_game_ctor(state);
    qix_game_update(state, &app->input, app);
    if (state->menu_requested) {
        state->menu_requested = false;
        scene_manager_transition_to(&app->scenes, qix_menu_scene_create(),
            &app->audio);
    }
}

static void qix_scene_render(scene_t *scene, app_t *app)
{
    qix_state_t *state = (qix_state_t *)scene->state;

    (void)app;
    qix_game_render(state);
}

static void qix_scene_dtor(scene_t *scene)
{
    qix_state_t *state = (qix_state_t *)scene->state;

    qix_game_dtor(state);
}

scene_t *qix_game_create(void)
{
    static qix_state_t qix_state;
    static scene_t qix_scene = {
        QIX_GAME_NAME,
        &qix_state,
        qix_scene_update,
        qix_scene_render,
        qix_scene_dtor
    };

    return &qix_scene;
}
