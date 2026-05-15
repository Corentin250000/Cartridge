/*
** EPITECH PROJECT, 2026
** qix_save.c
** File description:
** Qix save helpers
*/

#include "qix_save.h"
#include "memory.h"

static void qix_copy_tag(char *dest, const char *source)
{
    for (uint8_t i = 0u; i < QIX_TAG_SIZE; i++)
        dest[i] = source[i];
}

static uint8_t qix_find_lowest_score_slot(qix_state_t *state)
{
    uint8_t lowest = 0u;

    for (uint8_t i = 1u; i < QIX_LEADERBOARD_ENTRY_COUNT; i++) {
        if (state->data.slots[i].score < state->data.slots[lowest].score)
            lowest = i;
    }
    return lowest;
}

void qix_set_default_save(qix_save_t *data)
{
    if (!data)
        return;
    for (uint8_t i = 0u; i < QIX_LEADERBOARD_ENTRY_COUNT; i++) {
        data->slots[i].tag[0] = 'A';
        data->slots[i].tag[1] = 'A';
        data->slots[i].tag[2] = 'A';
        data->slots[i].score = 0u;
    }
    data->current_tag[0] = 'A';
    data->current_tag[1] = 'B';
    data->current_tag[2] = 'C';
}

void qix_sanitize_current_tag(qix_save_t *data)
{
    if (!data)
        return;
    for (uint8_t i = 0u; i < QIX_TAG_SIZE; i++) {
        if (data->current_tag[i] < 'A' || data->current_tag[i] > 'Z') {
            data->current_tag[0] = 'A';
            data->current_tag[1] = 'B';
            data->current_tag[2] = 'C';
            return;
        }
    }
}

void qix_save_score(qix_state_t *state)
{
    uint8_t slot = 0u;

    if (!state)
        return;
    slot = qix_find_lowest_score_slot(state);
    if (state->score > state->data.slots[slot].score) {
        qix_copy_tag(state->data.slots[slot].tag, state->data.current_tag);
        state->data.slots[slot].score = state->score;
    }
    memory_save_data(QIX_GAME_NAME, &state->data,
        (uint16_t)sizeof(state->data));
}
