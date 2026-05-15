/*
** EPITECH PROJECT, 2026
** main_menu_scene.c
** File description:
** Cartridge_mirror
*/

/**
 * @file main_menu_scene.c
 * @brief Main-menu scene adapter callbacks and allocation.
 */

#include "main_menu_scene.h"
#include "app.h"

static void main_menu_scene_update_cb(scene_t *scene, app_t *app)
{
    main_menu_state_t *state = (main_menu_state_t *)scene->state;

    if (!app)
        return;
    if (!state->initialized)
        main_menu_scene_ctor(state);
    main_menu_scene_update(state, &app->input, app);
}

static void main_menu_scene_render_cb(scene_t *scene, app_t *app)
{
    main_menu_state_t *state = (main_menu_state_t *)scene->state;

    (void)app;
    main_menu_scene_render(state);
}

static void main_menu_scene_dtor_cb(scene_t *scene)
{
    main_menu_state_t *state = (main_menu_state_t *)scene->state;

    main_menu_scene_dtor(state);
}

scene_t *main_menu_scene_create(void)
{
    static main_menu_state_t main_menu_state;
    static scene_t main_menu_scene = {
        MAIN_MENU_SCENE_NAME,
        &main_menu_state,
        main_menu_scene_update_cb,
        main_menu_scene_render_cb,
        main_menu_scene_dtor_cb
    };

    return &main_menu_scene;
}
