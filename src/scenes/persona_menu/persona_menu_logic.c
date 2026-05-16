/*
** EPITECH PROJECT, 2026
** persona_menu_logic.c
** File description:
** Cartridge_mirror
*/

/**
 * @file persona_menu_logic.c
 * @brief Persona menu save detection, clear-save, and launch logic.
 */

#include "persona_menu_scene.h"
#include "main_menu_scene.h"
#include "app.h"
#include "persona_game.h"
#include "banks.h"

void persona_menu_scene_update(persona_menu_state_t *state, input_t *input,
    app_t *app)
{
    if (!state || !state->initialized || !input || !app)
        return;
    audio_set_music_track(&app->audio, AUDIO_TRACK_PERSONA_MENU);
    if (input_pressed(input, J_UP)) {
        if (state->selected_option > (state->save_data_exists ? 0 : 1))
            state->selected_option--;
    }
    if (input_pressed(input, J_DOWN)) {
        if (state->selected_option < (uint8_t)(PERSONA_MENU_OPTION_COUNT - 1u))
            state->selected_option++;
    }
    if (input_pressed(input, J_A)) {
        if (state->selected_option == 0) {
            scene_manager_transition_to(&app->scenes, persona_game_create(),
                &app->audio);
        }
        if (state->selected_option == 1) {
            memory_clear_data(PERSONA_GAME_NAME);
            scene_manager_transition_to(&app->scenes, persona_game_create(),
                &app->audio);
        }
        if (state->selected_option == 2) {
            scene_manager_transition_to_bank(&app->scenes,
                main_menu_scene_create(), MAIN_ROM_BANK, &app->audio);
        }
    }
}
