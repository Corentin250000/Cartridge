/*
** EPITECH PROJECT, 2026
** qix_render.c
** File description:
** Cartridge_mirror
*/

/**
 * @file qix_render.c
 * @brief Qix video setup and sprite rendering.
 */

#include <gb/gb.h>
#include "qix_game.h"
#include "qix_enemy.h"
#include "render.h"
#include "config.h"
#include "memory.h"
#include "assets.h"
#include "qix_save.h"
#include "qix_render_assets.h"
#include "qix_render_board.h"
#include "qix_render_enemy.h"
#include "qix_render_hud.h"

static unsigned char g_dark_bg_map[20 * 18] = {0};

static qix_render_cache_t g_render_cache;

static void qix_render_reset_cache(void)
{
    uint16_t i = 0u;

    g_render_cache.player_x = 0xFFu;
    g_render_cache.player_y = 0xFFu;
    g_render_cache.player_visible = false;
    for (uint8_t i = 0u; i < QIX_SPARX_COUNT; i++) {
        g_render_cache.sparx_x[i] = 0xFFu;
        g_render_cache.sparx_y[i] = 0xFFu;
        g_render_cache.sparx_tile[i] = 0xFFu;
        g_render_cache.sparx_visible[i] = false;
    }
    g_render_cache.enemy_x = 0xFFu;
    g_render_cache.enemy_y = 0xFFu;
    g_render_cache.enemy_anim_frame = 0xFFu;
    g_render_cache.enemy_active = false;
    g_render_cache.nb_lifes = 0xFFu;
    g_render_cache.captured_zone = 0xFFu;
    g_render_cache.quota = 0xFFu;
    g_render_cache.score = 0xFFFFu;
    g_render_cache.board_dirty_token = 0xFFu;
    g_render_cache.game_over = false;
    for (i = 0u; i < QIX_GRID_SIZE; i++)
        g_render_cache.board[i] = 0xFFu;
}

static void qix_game_arena_render(void);

void qix_game_ctor(qix_state_t *state)
{
    qix_sprite_t *player = NULL;
    uint8_t line_tile_start = (uint8_t)(CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT);
    uint16_t out_size = 0u;

    if (!state)
        return;
    if (memory_load_data(QIX_GAME_NAME, &state->data,
        (uint16_t)sizeof(state->data), &out_size) == false ||
        out_size != sizeof(state->data))
        qix_set_default_save(&state->data);
    qix_sanitize_current_tag(&state->data);
    state->initialized = true;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].id = 0x00u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].tile = 0x00u;
    state->player_grid_x = (uint8_t)(QIX_GRID_WIDTH >> 1);
    state->player_grid_y = (uint8_t)(QIX_GRID_HEIGHT - 1u);
    state->sprites[QIX_PLAYER_SPRITE_INDEX].x =
        (uint8_t)(QIX_MIN_X + (uint8_t)(state->player_grid_x << 3));
    state->sprites[QIX_PLAYER_SPRITE_INDEX].y =
        (uint8_t)(QIX_ARENA_MIN_Y + (uint8_t)(state->player_grid_y << 3));
    state->sprites[QIX_PLAYER_SPRITE_INDEX].visible = true;
    for (uint8_t i = 0u; i < QIX_SPARX_COUNT; i++) {
        state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].id =
            (uint8_t)(QIX_SPARX_FIRST_INDEX + i);
        state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].tile = 0x01u;
        state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].x =
            (i == 1u) ? (uint8_t)(QIX_MAX_X + 3u) : (uint8_t)(QIX_MIN_X - 3u);
        state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].y =
            (i == 2u) ? (uint8_t)(QIX_MAX_Y + 3u) :
            (uint8_t)(QIX_ARENA_MIN_Y - 3u);
        state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].visible =
            i == 0u;
    }
    state->nb_lifes = 0x03u;
    state->captured_zone = 0x00u;
    state->score = 0x0000u;
    state->quota = 75u;
    state->level = 0u;
    state->sparx_count = 1u;
    state->sparx_direction[0] = 0x00u;
    state->sparx_direction[1] = 0x02u;
    state->sparx_direction[2] = 0x03u;
    state->sparx_frame = 0x00u;
    state->sparx_move_tick = 0x00u;
    state->move_tick = 0x00u;
    state->drawing = false;
    state->menu_requested = false;
    state->game_over = false;
    state->board_dirty = 0x01u;
    state->board_full_dirty = true;
    state->board_dirty_count = 0x00u;
    for (uint8_t y = 0u; y < QIX_GRID_HEIGHT; y++) {
        for (uint8_t x = 0u; x < QIX_GRID_WIDTH; x++) {
            if (x == 0u || x == QIX_GRID_WIDTH - 1u ||
                y == 0u || y == QIX_GRID_HEIGHT - 1u)
                state->board[(uint16_t)y * QIX_GRID_WIDTH + x] =
                    QIX_CELL_WALL;
            else
                state->board[(uint16_t)y * QIX_GRID_WIDTH + x] =
                    QIX_CELL_EMPTY;
        }
    }
    qix_enemy_init(&state->enemy, 1u, (uint16_t)sys_time);
    qix_render_reset_cache();
    BGP_REG = 0xE4;
    OBP0_REG = 0xE4;
    SPRITES_8x8;
    vsync();
    DISPLAY_OFF;
    set_bkg_data(0, 1, ASSET_TILE_BLANK_BG);
    set_bkg_data(line_tile_start, 8, g_qix_line_tiles);
    set_bkg_data((uint8_t)(line_tile_start + 8u), 8, g_qix_vline_tiles);
    set_bkg_data((uint8_t)(line_tile_start + 16u), 4, g_qix_corner_tiles);
    set_bkg_data((uint8_t)(line_tile_start + 20u), 2, g_qix_claim_tiles);
    set_bkg_tiles(0, 0, 20, 18, g_dark_bg_map);
    set_sprite_data(0, 1, g_qix_player_sprite_tile);
    set_sprite_data(1, 6, g_qix_sparx_sprite_tiles);
    set_sprite_data(QIX_ENEMY_TILE_START, QIX_ENEMY_TILE_COUNT,
        g_qix_enemy_sprite_tiles);
    set_sprite_tile(QIX_ENEMY_SPRITE_ID, QIX_ENEMY_TILE_START);
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 1u), (uint8_t)(QIX_ENEMY_TILE_START + 1u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 2u), (uint8_t)(QIX_ENEMY_TILE_START + 2u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 3u), (uint8_t)(QIX_ENEMY_TILE_START + 3u));
    qix_render_enemy_cached(&state->enemy, &g_render_cache);
    player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    set_sprite_tile(player->id, player->tile);
    if (player->visible)
        move_sprite(player->id, player->x, player->y);
    else
        move_sprite(player->id, 0, 0);
    for (uint8_t i = 0u; i < QIX_SPARX_COUNT; i++) {
        set_sprite_tile(state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].id,
            state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].tile);
        if (state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].visible)
            move_sprite(state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].id,
                state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].x,
                state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].y);
        else
            move_sprite(state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)].id,
                0, 0);
    }
    qix_render_topbar(state, &g_render_cache);
    qix_render_board_full(state, &g_render_cache);
    qix_game_arena_render();
    DISPLAY_ON;
    SHOW_BKG;
    SHOW_SPRITES;
}

void qix_game_dtor(qix_state_t *state)
{
    if (!state)
        return;
    HIDE_SPRITES;
    state->initialized = false;
}

static void qix_game_arena_render(void)
{
    uint8_t top_y = (uint8_t)(QIX_ARENA_MIN_Y - 16u);
    uint8_t bottom_y = 143u;
    uint8_t top_tile_y = (uint8_t)(top_y >> 3);
    uint8_t bottom_tile_y = (uint8_t)(bottom_y >> 3);
    uint8_t vertical_height = (uint8_t)(bottom_tile_y - top_tile_y + 1u);
    uint8_t vertical_start_y = (uint8_t)(top_tile_y + 1u);
    uint8_t vertical_draw_height = (uint8_t)(vertical_height - 2u);
    uint8_t top_offset = (uint8_t)(top_y & 0x07u);
    uint8_t bottom_offset = (uint8_t)(bottom_y & 0x07u);
    uint8_t line_tile_start = (uint8_t)(CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT);
    uint8_t vline_tile_start = (uint8_t)(line_tile_start + 8u);
    uint8_t corner_tile_start = (uint8_t)(line_tile_start + 16u);
    uint8_t top_tile = (uint8_t)(line_tile_start + top_offset);
    uint8_t bottom_tile = (uint8_t)(line_tile_start + bottom_offset);
    uint8_t left_tile = vline_tile_start;
    uint8_t right_tile = (uint8_t)(vline_tile_start + 7u);
    uint8_t top_left_corner = corner_tile_start;
    uint8_t top_right_corner = (uint8_t)(corner_tile_start + 1u);
    uint8_t bottom_left_corner = (uint8_t)(corner_tile_start + 2u);
    uint8_t bottom_right_corner = (uint8_t)(corner_tile_start + 3u);
    uint8_t horizontal_tiles[20];
    uint8_t vertical_left_tiles[18];
    uint8_t vertical_right_tiles[18];

    for (uint8_t i = 0; i < vertical_draw_height; i++) {
        vertical_left_tiles[i] = left_tile;
        vertical_right_tiles[i] = right_tile;
    }
    set_bkg_tiles(0, vertical_start_y, 1, vertical_draw_height, vertical_left_tiles);
    set_bkg_tiles(19, vertical_start_y, 1, vertical_draw_height, vertical_right_tiles);

    for (uint8_t i = 0; i < 20u; i++)
        horizontal_tiles[i] = top_tile;
    set_bkg_tiles(0, top_tile_y, 20, 1, horizontal_tiles);
    for (uint8_t i = 0; i < 20u; i++)
        horizontal_tiles[i] = bottom_tile;
    set_bkg_tiles(0, bottom_tile_y, 20, 1, horizontal_tiles);
    set_bkg_tiles(0, top_tile_y, 1, 1, &top_left_corner);
    set_bkg_tiles(19, top_tile_y, 1, 1, &top_right_corner);
    set_bkg_tiles(0, bottom_tile_y, 1, 1, &bottom_left_corner);
    set_bkg_tiles(19, bottom_tile_y, 1, 1, &bottom_right_corner);
}

void qix_game_render(qix_state_t *state)
{
    qix_sprite_t *player = NULL;
    qix_sprite_t *sparx = NULL;
    uint8_t sparx_tile = 0;

    if (!state || !state->initialized)
        return;
    player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    if (player->x != g_render_cache.player_x ||
        player->y != g_render_cache.player_y ||
        player->visible != g_render_cache.player_visible) {
        g_render_cache.player_x = player->x;
        g_render_cache.player_y = player->y;
        g_render_cache.player_visible = player->visible;
        if (player->visible)
            move_sprite(player->id, player->x, player->y);
        else
            move_sprite(player->id, 0, 0);
    }
    for (uint8_t i = 0u; i < QIX_SPARX_COUNT; i++) {
        sparx = &state->sprites[(uint8_t)(QIX_SPARX_FIRST_INDEX + i)];
        sparx_tile = (uint8_t)(1u + ((state->sparx_frame + i) % 6u));
        if (sparx_tile != g_render_cache.sparx_tile[i]) {
            set_sprite_tile(sparx->id, sparx_tile);
            g_render_cache.sparx_tile[i] = sparx_tile;
        }
        if (sparx->x != g_render_cache.sparx_x[i] ||
            sparx->y != g_render_cache.sparx_y[i] ||
            sparx->visible != g_render_cache.sparx_visible[i]) {
            g_render_cache.sparx_x[i] = sparx->x;
            g_render_cache.sparx_y[i] = sparx->y;
            g_render_cache.sparx_visible[i] = sparx->visible;
            if (sparx->visible)
                move_sprite(sparx->id, sparx->x, sparx->y);
            else
                move_sprite(sparx->id, 0, 0);
        }
    }
    if (state->nb_lifes != g_render_cache.nb_lifes ||
        state->captured_zone != g_render_cache.captured_zone ||
        state->quota != g_render_cache.quota ||
        state->score != g_render_cache.score)
        qix_render_topbar(state, &g_render_cache);
    if (state->board_full_dirty ||
        state->board_dirty != g_render_cache.board_dirty_token)
        qix_render_board_full(state, &g_render_cache);
    else if (state->board_dirty_count != 0u)
        qix_render_board_dirty(state, &g_render_cache);
    qix_render_game_over(state, &g_render_cache);
    qix_render_enemy_cached(&state->enemy, &g_render_cache);
}
