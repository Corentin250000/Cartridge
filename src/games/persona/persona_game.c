/*
** EPITECH PROJECT, 2026
** persona_game.c
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_game.c
 * @brief Persona scene adapter callbacks and allocation.
 */

#include "persona_game.h"
#include "app.h"
#include "persona_menu_scene.h"
#include "scene_manager.h"

static void persona_scene_update(scene_t *scene, app_t *app)
{
    persona_state_t *state = (persona_state_t *)scene->state;
    input_t dummy_input;

    if (!app)
        return;
    if (!state->initialized)
        persona_game_ctor(state);

    dummy_input = app->input;

    persona_game_update(state, &dummy_input);

    if (state->request_menu) {
        state->request_menu = false;
        scene_manager_transition_to(&app->scenes, persona_menu_scene_create(), &app->audio);
        return;
    }

    if (!state->battle.in_fight && state->data.current_fight_idx >= PERSONA_FIGHT_COUNT) {
        if (state->win_ack_ready && input_pressed(&app->input, J_A)) {
            memory_clear_data(PERSONA_GAME_NAME);
            scene_manager_transition_to(&app->scenes, persona_menu_scene_create(), &app->audio);
        }
    }
}

static void persona_scene_render(scene_t *scene, app_t *app)
{
    persona_state_t *state = (persona_state_t *)scene->state;

    (void)app;
    persona_game_render(state);
}

static void persona_scene_dtor(scene_t *scene)
{
    persona_state_t *state = (persona_state_t *)scene->state;

    persona_game_dtor(state);
}

scene_t *persona_game_create(void)
{
    static persona_state_t persona_state;
    static scene_t persona_scene = {
        PERSONA_GAME_NAME,
        &persona_state,
        persona_scene_update,
        persona_scene_render,
        persona_scene_dtor
    };

    return &persona_scene;
}
