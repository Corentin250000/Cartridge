/*
** EPITECH PROJECT, 2026
** termina_game.c
** File description:
** Cartridge_mirror
*/

/**
 * @file termina_game.c
 * @brief Termina scene adapter callbacks and allocation.
 */

#include "termina_game.h"
#include "app.h"
#include "scene_manager.h"
#include "termina_menu_scene.h"

static void termina_scene_update(scene_t *scene, app_t *app)
{
    termina_state_t *state = (termina_state_t *)scene->state;

    if (!app)
        return;
    if (!state->initialized)
        termina_game_ctor(state);
    termina_game_update(state, &app->input);
    if (state->menu_requested)
        scene_manager_transition_to(&app->scenes, termina_menu_scene_create(),
            &app->audio);
}

static void termina_scene_render(scene_t *scene, app_t *app)
{
    termina_state_t *state = (termina_state_t *)scene->state;

    (void)app;
    termina_game_render(state);
}

static void termina_scene_dtor(scene_t *scene)
{
    termina_state_t *state = (termina_state_t *)scene->state;

    termina_game_dtor(state);
}

scene_t *termina_game_create(void)
{
    static termina_state_t termina_state;
    static scene_t termina_scene = {
        "termina",
        &termina_state,
        termina_scene_update,
        termina_scene_render,
        termina_scene_dtor
    };

    return &termina_scene;
}

scene_t *termina_game_create_combat(void)
{
    return termina_game_create();
}
