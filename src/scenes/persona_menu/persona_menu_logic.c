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


#define PERSONA_MENU_MUSIC_LENGTH ((uint8_t)4u)

static const uint8_t g_persona_menu_music[PERSONA_MENU_MUSIC_LENGTH][AUDIO_REG_COUNT] = {
    {0x00, 0x80, 0xF2, 0x05, 0x87},
    {0x00, 0x80, 0xF2, 0x11, 0x87},
    {0x00, 0x80, 0xF2, 0x21, 0x87},
    {0x00, 0x80, 0xF2, 0x39, 0x87},
};

void persona_menu_scene_update(persona_menu_state_t *state, input_t *input, app_t *app)
{
    if (!state || !state->initialized || !input || !app)
        return;
    audio_set_music(&app->audio, g_persona_menu_music, PERSONA_MENU_MUSIC_LENGTH);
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
            scene_manager_transition_to(&app->scenes, persona_game_create(), &app->audio);
        }
        if (state->selected_option == 1) {
            memory_clear_data(PERSONA_GAME_NAME);
            scene_manager_transition_to(&app->scenes, persona_game_create(), &app->audio);
        }
        if (state->selected_option == 2) {
            scene_manager_transition_to(&app->scenes, main_menu_scene_create(), &app->audio);
        }
    }
}
