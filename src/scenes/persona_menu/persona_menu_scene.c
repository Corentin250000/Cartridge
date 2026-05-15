/*
** EPITECH PROJECT, 2026
** persona_menu_scene.c
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_menu_scene.c
 * @brief Persona menu scene adapter callbacks and allocation.
 */

#include "persona_menu_scene.h"
#include "app.h"

static void persona_menu_scene_update_cb(scene_t *scene, app_t *app)
{
    persona_menu_state_t *state = (persona_menu_state_t *)scene->state;

    if (!app)
        return;
    if (!state->initialized)
        persona_menu_scene_ctor(state);
    persona_menu_scene_update(state, &app->input, app);
}

static void persona_menu_scene_render_cb(scene_t *scene, app_t *app)
{
    persona_menu_state_t *state = (persona_menu_state_t *)scene->state;

    (void)app;
    persona_menu_scene_render(state);
}

static void persona_menu_scene_dtor_cb(scene_t *scene)
{
    persona_menu_state_t *state = (persona_menu_state_t *)scene->state;

    persona_menu_scene_dtor(state);
}

scene_t *persona_menu_scene_create(void)
{
    static persona_menu_state_t persona_menu_state;
    static scene_t persona_menu_scene = {
        PERSONA_MENU_SCENE_NAME,
        &persona_menu_state,
        persona_menu_scene_update_cb,
        persona_menu_scene_render_cb,
        persona_menu_scene_dtor_cb
    };

    return &persona_menu_scene;
}
