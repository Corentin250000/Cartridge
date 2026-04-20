/*
** EPITECH PROJECT, 2026
** main_menu_logic.c
** File description:
** Cartridge_mirror
*/

#include "main_menu_scene.h"
#include "app.h"
#include "scene_manager.h"
#include "qix_game.h"

void main_menu_scene_update(main_menu_state_t *state, input_t *input, app_t *app)
{
    if (!state || !state->initialized || !input || !app)
        return;
    if (input_pressed(input, J_UP)) {
        if (state->selected_option == 0)
            state->selected_option = (uint8_t)(state->nb_of_options - 1);
        else
            state->selected_option--;
    }
    if (input_pressed(input, J_DOWN))
        state->selected_option =
            (uint8_t)((state->selected_option + 1) % state->nb_of_options);
    state->cursor_y = (uint8_t)(72 + (state->selected_option * 16));
    if (input_pressed(input, J_A)) {
        if (state->selected_option == 0)
            scene_manager_set(&app->scenes, qix_game_create());
        else if (state->selected_option == 1)
            app_quit(app);
    }
}
