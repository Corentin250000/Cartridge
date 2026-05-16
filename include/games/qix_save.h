/*
** EPITECH PROJECT, 2026
** qix_save.h
** File description:
** Qix save helpers
*/

#ifndef QIX_SAVE_H_
#define QIX_SAVE_H_

#include "qix_game.h"

void qix_set_default_save(qix_save_t *data);
void qix_sanitize_current_tag(qix_save_t *data);
void qix_save_score(qix_state_t *state);

#endif /* QIX_SAVE_H_ */
