/*
** EPITECH PROJECT, 2026
** main_menu_logic.c
** File description:
** Cartridge_mirror
*/

/**
 * @file main_menu_logic.c
 * @brief Cartridge main-menu selection and transition logic.
 */

#include "main_menu_scene.h"
#include "app.h"
#include "scene_manager.h"
#include "game.h"

void main_menu_scene_update(main_menu_state_t *state, input_t *input,
    app_t *app)
{
    const game_descriptor_t *selected_game = NULL;
    uint8_t option_count = 0;

    if (!state || !state->initialized || !input || !app)
        return;
    audio_set_music_track(&app->audio, AUDIO_TRACK_MAIN_MENU);
    option_count = state->game_count;
    if (option_count == 0)
        return;
    if (input_pressed(input, J_UP)) {
        if (state->selected_option == 0)
            state->selected_option = (uint8_t)(option_count - 1u);
        else
            state->selected_option--;
    }
    if (input_pressed(input, J_DOWN))
        state->selected_option =
            (uint8_t)((state->selected_option + 1u) % option_count);
    if (input_pressed(input, J_A) || input_pressed(input, J_START)) {
        selected_game = game_registry_get((size_t)state->selected_option);
        if (selected_game && selected_game->create_scene)
            scene_manager_transition_to_factory_bank(&app->scenes,
                selected_game->create_scene, selected_game->scene_bank,
                &app->audio);
    }
}
