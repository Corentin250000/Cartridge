/*
** EPITECH PROJECT, 2026
** qix_logic.c
** File description:
** Cartridge_mirror
*/

#include "qix_game.h"
#include "core/memory.h"

void qix_game_update(qix_state_t *state, input_t *input)
{
    qix_sprite_t *player = NULL;
    qix_save_t save = {0};
    uint16_t out_size = 0;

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
    if (input_pressed(input, J_A)) {
        save.x = player->x;
        save.y = player->y;
        memory_save_data(QIX_GAME_NAME, &save, (uint16_t)sizeof(save));
    }
    if (input_pressed(input, J_B)) {
        if (memory_load_data(QIX_GAME_NAME, &save, (uint16_t)sizeof(save), &out_size) &&
            out_size == sizeof(save)) {
            player->x = save.x;
            player->y = save.y;
        }
    }
}
