/*
** EPITECH PROJECT, 2026
** qix_logic.c
** File description:
** Cartridge_mirror
*/

#include "qix_game.h"

void qix_game_update(qix_state_t *state, input_t *input)
{
    if (!state || !input)
        return;
    if (input_held(input, J_LEFT) && state->player_x > QIX_MIN_X)
        state->player_x--;
    if (input_held(input, J_RIGHT) && state->player_x < QIX_MAX_X)
        state->player_x++;
    if (input_held(input, J_UP) && state->player_y > QIX_MIN_Y)
        state->player_y--;
    if (input_held(input, J_DOWN) && state->player_y < QIX_MAX_Y)
        state->player_y++;
    if (input_pressed(input, J_A)) {
        state->player_x = 84;
        state->player_y = 88;
    }
}
