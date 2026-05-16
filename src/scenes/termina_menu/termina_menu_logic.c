/*
** EPITECH PROJECT, 2026
** termina_menu_logic.c
** File description:
** Cartridge_mirror
*/

/**
 * @file termina_menu_logic.c
 * @brief Termina menu tag editing, save persistence, and launch logic.
 */

#include "termina_menu_scene.h"
#include "main_menu_scene.h"
#include "memory.h"
#include "scene_manager.h"
#include "banks.h"

static void termina_menu_move_cursor(termina_menu_state_t *state,
    input_t *input)
{
    if (input_pressed(input, J_UP)) {
        if (state->selected_option == 0u)
            state->selected_option = (uint8_t)(TERMINA_MENU_OPTION_COUNT - 1u);
        else
            state->selected_option--;
    }
    if (input_pressed(input, J_DOWN)) {
        if (state->selected_option >=
            (uint8_t)(TERMINA_MENU_OPTION_COUNT - 1u))
            state->selected_option = 0u;
        else
            state->selected_option++;
    }
}

static void termina_menu_choose_option(termina_menu_state_t *state,
    app_t *app)
{
    if (state->selected_option == TERMINA_MENU_NEW_GAME) {
        memory_save_data(TERMINA_GAME_NAME, &state->data,
            (uint16_t)sizeof(state->data));
        state->game_requested = true;
        scene_manager_transition_to(&app->scenes, termina_game_create(),
            &app->audio);
        return;
    }
    if (state->selected_option == TERMINA_MENU_LEAVE) {
        state->quit_requested = true;
        scene_manager_transition_to_bank(&app->scenes,
            main_menu_scene_create(), MAIN_ROM_BANK, &app->audio);
    }
}

static void termina_menu_update_options(termina_menu_state_t *state,
    input_t *input, app_t *app)
{
    termina_menu_move_cursor(state, input);
    if (input_pressed(input, J_B)) {
        state->editing_tag = true;
        state->selected_tag_char = 0u;
        return;
    }
    if (input_pressed(input, J_A) || input_pressed(input, J_START))
        termina_menu_choose_option(state, app);
}

static void termina_menu_update_tag(termina_menu_state_t *state,
    input_t *input)
{
    if (input_pressed(input, J_LEFT) && state->selected_tag_char > 0u)
        state->selected_tag_char--;
    if (input_pressed(input, J_RIGHT) &&
        state->selected_tag_char < (uint8_t)(TERMINA_TAG_SIZE - 1u))
        state->selected_tag_char++;
    if (input_pressed(input, J_UP)) {
        state->data.current_tag[state->selected_tag_char]--;
        if (state->data.current_tag[state->selected_tag_char] < 'A')
            state->data.current_tag[state->selected_tag_char] = 'Z';
    }
    if (input_pressed(input, J_DOWN)) {
        state->data.current_tag[state->selected_tag_char]++;
        if (state->data.current_tag[state->selected_tag_char] > 'Z')
            state->data.current_tag[state->selected_tag_char] = 'A';
    }
    if (input_pressed(input, J_A) || input_pressed(input, J_B) ||
        input_pressed(input, J_START)) {
        state->editing_tag = false;
        memory_save_data(TERMINA_GAME_NAME, &state->data,
            (uint16_t)sizeof(state->data));
    }
}

void termina_menu_scene_update(termina_menu_state_t *state, input_t *input,
    app_t *app)
{
    if (!state || !state->initialized || !input || !app)
        return;
    audio_set_music_track(&app->audio, AUDIO_TRACK_TERMINA_MENU);
    if (state->editing_tag) {
        termina_menu_update_tag(state, input);
        return;
    }
    termina_menu_update_options(state, input, app);
}
