/*
** EPITECH PROJECT, 2026
** qix_render_board.c
** File description:
** Qix board rendering
*/

#include <gb/gb.h>
#include "qix_render_board.h"
#include "render.h"

static uint8_t qix_board_tile(uint8_t cell)
{
    uint8_t claim_tile_start = (uint8_t)(CUSTOM_FONT_TILE_START +
        CUSTOM_FONT_TILE_COUNT + 20u);

    if (cell == QIX_CELL_FILL)
        return claim_tile_start;
    if (cell == QIX_CELL_TRAIL || cell == QIX_CELL_WALL)
        return (uint8_t)(claim_tile_start + 1u);
    return 0u;
}

void qix_render_board_full(qix_state_t *state, qix_render_cache_t *cache)
{
    uint8_t tile = 0u;
    uint16_t index = 0u;
    uint8_t bg_y = 0u;

    if (!state || !cache)
        return;
    for (uint8_t y = 1u; y < QIX_GRID_HEIGHT - 1u; y++) {
        bg_y = (uint8_t)(QIX_GRID_BG_Y + y);
        for (uint8_t x = 1u; x < QIX_GRID_WIDTH - 1u; x++) {
            index = (uint16_t)y * QIX_GRID_WIDTH + x;
            if (state->board[index] == cache->board[index])
                continue;
            tile = qix_board_tile(state->board[index]);
            set_bkg_tiles(x, bg_y, 1, 1, &tile);
            cache->board[index] = state->board[index];
        }
    }
    cache->board_dirty_token = state->board_dirty;
    state->board_full_dirty = false;
    state->board_dirty_count = 0u;
}

void qix_render_board_dirty(qix_state_t *state, qix_render_cache_t *cache)
{
    uint8_t tile = 0u;
    uint8_t packed = 0u;
    uint8_t x = 0u;
    uint8_t y = 0u;
    uint16_t index = 0u;

    if (!state || !cache)
        return;
    for (uint8_t i = 0u; i < state->board_dirty_count; i++) {
        packed = state->board_dirty_cells[i];
        x = (uint8_t)((packed % QIX_INNER_WIDTH) + 1u);
        y = (uint8_t)((packed / QIX_INNER_WIDTH) + 1u);
        index = (uint16_t)y * QIX_GRID_WIDTH + x;
        if (state->board[index] == cache->board[index])
            continue;
        tile = qix_board_tile(state->board[index]);
        set_bkg_tiles(x, (uint8_t)(QIX_GRID_BG_Y + y), 1u, 1u, &tile);
        cache->board[index] = state->board[index];
    }
    state->board_dirty_count = 0u;
}
