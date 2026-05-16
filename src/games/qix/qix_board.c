/*
** EPITECH PROJECT, 2026
** qix_board.c
** File description:
** Qix board helpers
*/

#include "qix_board.h"

uint16_t qix_board_index(uint8_t x, uint8_t y)
{
    return (uint16_t)((uint16_t)y * QIX_GRID_WIDTH + x);
}

uint8_t qix_inner_index(uint8_t x, uint8_t y)
{
    return (uint8_t)((uint8_t)(y - 1u) * QIX_INNER_WIDTH +
        (uint8_t)(x - 1u));
}

void qix_mark_board_full_dirty(qix_state_t *state)
{
    state->board_dirty_count = 0u;
    state->board_full_dirty = true;
    state->board_dirty++;
}

void qix_mark_board_dirty_cell(qix_state_t *state, uint8_t x, uint8_t y)
{
    if (x == 0u || x == QIX_GRID_WIDTH - 1u ||
        y == 0u || y == QIX_GRID_HEIGHT - 1u || state->board_full_dirty)
        return;
    if (state->board_dirty_count >= QIX_INNER_SIZE) {
        qix_mark_board_full_dirty(state);
        return;
    }
    state->board_dirty_cells[state->board_dirty_count] =
        qix_inner_index(x, y);
    state->board_dirty_count++;
}

void qix_set_board_cell(qix_state_t *state, uint8_t x, uint8_t y,
    uint8_t cell)
{
    uint16_t index = qix_board_index(x, y);

    if (state->board[index] == cell)
        return;
    state->board[index] = cell;
    qix_mark_board_dirty_cell(state, x, y);
}

uint8_t qix_is_blocker(uint8_t cell)
{
    return cell == QIX_CELL_WALL || cell == QIX_CELL_TRAIL ||
        cell == QIX_CELL_FILL;
}

uint8_t qix_enemy_grid_x(qix_state_t *state)
{
    if (state->enemy.x <= 4u)
        return 0u;
    return (uint8_t)((state->enemy.x - 4u) >> 3);
}

uint8_t qix_enemy_grid_y(qix_state_t *state)
{
    uint16_t center_y = (uint16_t)state->enemy.y + 4u;

    if (center_y <= QIX_ARENA_MIN_Y)
        return 0u;
    return (uint8_t)((center_y - QIX_ARENA_MIN_Y) >> 3);
}

void qix_reset_board(qix_state_t *state)
{
    uint16_t index = 0u;

    for (uint8_t y = 0u; y < QIX_GRID_HEIGHT; y++) {
        for (uint8_t x = 0u; x < QIX_GRID_WIDTH; x++) {
            index = qix_board_index(x, y);
            if (x == 0u || x == QIX_GRID_WIDTH - 1u ||
                y == 0u || y == QIX_GRID_HEIGHT - 1u)
                state->board[index] = QIX_CELL_WALL;
            else
                state->board[index] = QIX_CELL_EMPTY;
        }
    }
    qix_mark_board_full_dirty(state);
}
