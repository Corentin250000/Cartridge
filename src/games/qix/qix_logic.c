/*
** EPITECH PROJECT, 2026
** qix_logic.c
** File description:
** Cartridge_mirror
*/

/**
 * @file qix_logic.c
 * @brief Qix per-frame gameplay input logic.
 */

#include "qix_game.h"
#include "core/memory.h"

void qix_game_update(qix_state_t *state, input_t *input)
{
    qix_sprite_t *player = NULL;

    if (!state || !input)
        return;
    player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    if (input_held(input, J_LEFT) && player->x > QIX_MIN_X)
        player->x--;
    if (input_held(input, J_RIGHT) && player->x < QIX_MAX_X)
        player->x++;
    if (input_held(input, J_UP) && player->y > QIX_MIN_Y)
        player->y--;
    if (input_held(input, J_DOWN) && player->y < QIX_MAX_Y)
        player->y++;
}
