/*
** EPITECH PROJECT, 2026
** qix_menu_logic.c
** File description:
** Cartridge_mirror
*/

#include "qix_menu_scene.h"
#include "qix_game.h"
#include "main_menu_scene.h"
#include "app.h"

static void qix_menu_tag_input(qix_menu_state_t *state, input_t *input)
{
    if (input_pressed(input, J_LEFT)) {
        if (state->selected_tag_char > 0u)
            state->selected_tag_char--;
    }
    if (input_pressed(input, J_RIGHT)) {
        if (state->selected_tag_char < 2u)
            state->selected_tag_char++;
    }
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
    if (input_pressed(input, J_B)) {
        state->editing_tag = false;
    }
}

static void qix_menu_options_input(qix_menu_state_t *state, input_t *input, app_t *app)
{
    if (input_pressed(input, J_LEFT)) {
        if (state->selected_option > 0u)
            state->selected_option--;
    }
    if (input_pressed(input, J_RIGHT)) {
        if (state->selected_option < (uint8_t)(QIX_MENU_OPTION_COUNT - 1u))
            state->selected_option++;
    }
    if (input_pressed(input, J_A)) {
        if (state->selected_option == 0u) {

            // test ---
            strcpy(state->data.slots[0].tag, "MAX");
            state->data.slots[0].score = 2234;
            strcpy(state->data.slots[1].tag, "GIB");
            state->data.slots[1].score = 7067;
            strcpy(state->data.slots[2].tag, "FAB");
            state->data.slots[2].score = 5000;
            // test ---

            memory_save_data(QIX_GAME_NAME, &state->data, (uint16_t)sizeof(state->data));
            scene_manager_transition_to(&app->scenes, qix_game_create(), &app->audio);
        }
        if (state->selected_option == 1u) {
            scene_manager_transition_to(&app->scenes, main_menu_scene_create(), &app->audio);
        }
    }
    if (input_pressed(input, J_B)) {
        state->editing_tag = true;
        state->selected_tag_char = 0u;
    }
}

void qix_menu_scene_update(qix_menu_state_t *state, input_t *input, app_t *app)
{
    if (!state || !state->initialized || !input || !app)
        return;
    if (state->editing_tag)
        qix_menu_tag_input(state, input);
    else
        qix_menu_options_input(state, input, app);
}
