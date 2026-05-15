/*
** EPITECH PROJECT, 2026
** qix_render_board.h
** File description:
** Qix board rendering
*/

#ifndef QIX_RENDER_BOARD_H_
#define QIX_RENDER_BOARD_H_

#include "qix_game.h"

void qix_render_board_full(qix_state_t *state, qix_render_cache_t *cache);
void qix_render_board_dirty(qix_state_t *state, qix_render_cache_t *cache);

#endif /* QIX_RENDER_BOARD_H_ */
