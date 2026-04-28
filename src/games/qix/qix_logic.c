/*
** EPITECH PROJECT, 2026
** qix_logic.c
** File description:
** Cartridge_mirror
*/

#include "qix_game.h"

void qix_game_update(qix_state_t *state, input_t *input)
{
    qix_sprite_t *player = NULL;

    if (!state || !input)
        return;
    player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    if (input_held(input, J_LEFT) && player->x > QIX_MIN_X - 3u)
        player->x--;
    if (input_held(input, J_RIGHT) && player->x <= QIX_MAX_X + 3u)
        player->x++;
    if (input_held(input, J_UP) && player->y > QIX_ARENA_MIN_Y - 3u)
        player->y--;
    if (input_held(input, J_DOWN) && player->y <= QIX_MAX_Y + 3u)
        player->y++;
    if (input_pressed(input, J_A)) {
        player->x = ((QIX_MAX_X + 4u) >> 1) + 1u; // ((QIX_MAX_X + 4) / 2) + 1
        player->y = QIX_MAX_Y + 4u;
    }
}
