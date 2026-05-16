/*
** EPITECH PROJECT, 2026
** qix_board.h
** File description:
** Qix board helpers
*/

#ifndef QIX_BOARD_H_
#define QIX_BOARD_H_

#include <stdint.h>
#include "qix_game.h"

uint16_t qix_board_index(uint8_t x, uint8_t y);
uint8_t qix_inner_index(uint8_t x, uint8_t y);
void qix_mark_board_full_dirty(qix_state_t *state);
void qix_mark_board_dirty_cell(qix_state_t *state, uint8_t x, uint8_t y);
void qix_set_board_cell(qix_state_t *state, uint8_t x, uint8_t y,
    uint8_t cell);
uint8_t qix_is_blocker(uint8_t cell);
uint8_t qix_enemy_grid_x(qix_state_t *state);
uint8_t qix_enemy_grid_y(qix_state_t *state);
void qix_reset_board(qix_state_t *state);

#endif /* QIX_BOARD_H_ */
