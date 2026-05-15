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

static const unsigned char g_dark_bg_tile[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static const unsigned char g_player_sprite_tile[] = {
    0x10, 0x10, 0x28, 0x28,
    0x44, 0x44, 0x92, 0x92, 
    0x44, 0x44, 0x28, 0x28,
    0x10, 0x10, 0x00, 0x00
};

static const unsigned char g_enemy_sprite_tiles[QIX_ENEMY_TILE_COUNT * 16u] = {
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x01,0x01, 0x02,0x02, 0x04,0x04, 0x08,0x08,
    0x10,0x10, 0x20,0x20, 0x40,0x40, 0x80,0x80,
    0x01,0x01, 0x02,0x02, 0x04,0x04, 0x08,0x08,
    0x10,0x10, 0x20,0x20, 0x40,0x40, 0x80,0x80,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,

    0x80,0x80, 0x40,0x40, 0x20,0x20, 0x10,0x10,
    0x08,0x08, 0x04,0x04, 0x02,0x02, 0x01,0x01,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x80,0x80, 0x40,0x40, 0x20,0x20, 0x10,0x10,
    0x08,0x08, 0x04,0x04, 0x02,0x02, 0x01,0x01,

    0x01,0x01, 0x01,0x01, 0x01,0x01, 0x01,0x01,
    0x01,0x01, 0x01,0x01, 0x01,0x01, 0xFF,0xFF,
    0x80,0x80, 0x80,0x80, 0x80,0x80, 0x80,0x80,
    0x80,0x80, 0x80,0x80, 0x80,0x80, 0xFF,0xFF,
    0xFF,0xFF, 0x01,0x01, 0x01,0x01, 0x01,0x01,
    0x01,0x01, 0x01,0x01, 0x01,0x01, 0x01,0x01,
    0xFF,0xFF, 0x80,0x80, 0x80,0x80, 0x80,0x80,
    0x80,0x80, 0x80,0x80, 0x80,0x80, 0x80,0x80,

    0x80,0x80, 0x40,0x40, 0x20,0x20, 0x10,0x10,
    0x08,0x08, 0x04,0x04, 0x02,0x02, 0x01,0x01,
    0x01,0x01, 0x02,0x02, 0x04,0x04, 0x08,0x08,
    0x10,0x10, 0x20,0x20, 0x40,0x40, 0x80,0x80,
    0x01,0x01, 0x02,0x02, 0x04,0x04, 0x08,0x08,
    0x10,0x10, 0x20,0x20, 0x40,0x40, 0x80,0x80,
    0x80,0x80, 0x40,0x40, 0x20,0x20, 0x10,0x10,
    0x08,0x08, 0x04,0x04, 0x02,0x02, 0x01,0x01
};

static const unsigned char g_sparx_sprite_tiles[] = {
    0x00, 0x00, 0x10, 0x10,
    0x38, 0x38, 0x7C, 0x7C,
    0x38, 0x38, 0x10, 0x10,
    0x00, 0x00, 0x00, 0x00,

    0x00, 0x00, 0x08, 0x08,
    0x1C, 0x1C, 0x3E, 0x3E,
    0x1C, 0x1C, 0x08, 0x08,
    0x04, 0x04, 0x00, 0x00,

    0x10, 0x10, 0x54, 0x54,
    0x38, 0x38, 0xFE, 0xFE,
    0x38, 0x38, 0x54, 0x54,
    0x10, 0x10, 0x00, 0x00,

    0x00, 0x00, 0x28, 0x28,
    0x7C, 0x7C, 0xEE, 0xEE,
    0x7C, 0x7C, 0x28, 0x28,
    0x00, 0x00, 0x00, 0x00,

    0x10, 0x10, 0x10, 0x10,
    0x38, 0x38, 0x7C, 0x7C,
    0x38, 0x38, 0x10, 0x10,
    0x10, 0x10, 0x00, 0x00,

    0x00, 0x00, 0x44, 0x44,
    0x28, 0x28, 0xFE, 0xFE,
    0x28, 0x28, 0x44, 0x44,
    0x00, 0x00, 0x00, 0x00
};

static unsigned char g_dark_bg_map[20 * 18] = {0};

static qix_render_cache_t g_render_cache;

static const unsigned char g_line_tiles[8 * 16] = {
    0xFF,0xFF, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,

    0x00,0x00, 0xFF,0xFF, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,

    0x00,0x00, 0x00,0x00, 0xFF,0xFF, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,

    0x00,0x00, 0x00,0x00, 0x00,0x00, 0xFF,0xFF,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,

    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0xFF,0xFF, 0x00,0x00, 0x00,0x00, 0x00,0x00,

    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0xFF,0xFF, 0x00,0x00, 0x00,0x00,

    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0xFF,0xFF, 0x00,0x00,

    0x00,0x00, 0x00,0x00, 0x00,0x00, 0x00,0x00,
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0xFF,0xFF
};

static const unsigned char g_vline_tiles[8 * 16] = {
    0x80,0x80, 0x80,0x80, 0x80,0x80, 0x80,0x80,
    0x80,0x80, 0x80,0x80, 0x80,0x80, 0x80,0x80,

    0x40,0x40, 0x40,0x40, 0x40,0x40, 0x40,0x40,
    0x40,0x40, 0x40,0x40, 0x40,0x40, 0x40,0x40,

    0x20,0x20, 0x20,0x20, 0x20,0x20, 0x20,0x20,
    0x20,0x20, 0x20,0x20, 0x20,0x20, 0x20,0x20,

    0x10,0x10, 0x10,0x10, 0x10,0x10, 0x10,0x10,
    0x10,0x10, 0x10,0x10, 0x10,0x10, 0x10,0x10,

    0x08,0x08, 0x08,0x08, 0x08,0x08, 0x08,0x08,
    0x08,0x08, 0x08,0x08, 0x08,0x08, 0x08,0x08,

    0x04,0x04, 0x04,0x04, 0x04,0x04, 0x04,0x04,
    0x04,0x04, 0x04,0x04, 0x04,0x04, 0x04,0x04,

    0x02,0x02, 0x02,0x02, 0x02,0x02, 0x02,0x02,
    0x02,0x02, 0x02,0x02, 0x02,0x02, 0x02,0x02,

    0x01,0x01, 0x01,0x01, 0x01,0x01, 0x01,0x01,
    0x01,0x01, 0x01,0x01, 0x01,0x01, 0x01,0x01
};

static const unsigned char g_corner_tiles[4 * 16] = {
    0x00,0x00, 0x00,0x00, 0x00,0x00, 0xFF,0xFF,
    0x80,0x80, 0x80,0x80, 0x80,0x80, 0x80,0x80,

    0x00,0x00, 0x00,0x00, 0x00,0x00, 0xFF,0xFF,
    0x01,0x01, 0x01,0x01, 0x01,0x01, 0x01,0x01,

    0x80,0x80, 0x80,0x80, 0x80,0x80, 0x80,0x80,
    0x80,0x80, 0x80,0x80, 0x80,0x80, 0xFF,0xFF,

    0x01,0x01, 0x01,0x01, 0x01,0x01, 0x01,0x01,
    0x01,0x01, 0x01,0x01, 0x01,0x01, 0xFF,0xFF
};

static void qix_render_reset_cache(void)
{
    g_render_cache.player_x = 0xFFu;
    g_render_cache.player_y = 0xFFu;
    g_render_cache.player_visible = false;
    g_render_cache.sparx_x = 0xFFu;
    g_render_cache.sparx_y = 0xFFu;
    g_render_cache.sparx_tile = 0xFFu;
    g_render_cache.sparx_visible = false;
    g_render_cache.enemy_x = 0xFFu;
    g_render_cache.enemy_y = 0xFFu;
    g_render_cache.enemy_anim_frame = 0xFFu;
    g_render_cache.enemy_active = false;
    g_render_cache.nb_lifes = 0xFFu;
    g_render_cache.captured_zone = 0xFFu;
    g_render_cache.score = 0xFFFFu;
}

static void qix_game_topbar_render(qix_state_t *state);
static void qix_game_arena_render(void);
static void qix_game_enemy_render_cached(const qix_enemy_t *enemy);

void qix_game_ctor(qix_state_t *state)
{
    qix_sprite_t *player = NULL;
    uint8_t line_tile_start = (uint8_t)(CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT);

    if (!state)
        return;
    state->initialized = true;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].id = 0x00u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].tile = 0x00u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].x = ((QIX_MAX_X + 4u) >> 1) + 1u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].y = QIX_MAX_Y + 4u;
    state->sprites[QIX_PLAYER_SPRITE_INDEX].visible = true;
    state->sprites[QIX_SPARX_SPRITE_INDEX].id = 0x01u;
    state->sprites[QIX_SPARX_SPRITE_INDEX].tile = 0x01u;
    state->sprites[QIX_SPARX_SPRITE_INDEX].x = QIX_MIN_X - 3u;
    state->sprites[QIX_SPARX_SPRITE_INDEX].y = QIX_ARENA_MIN_Y - 3u;
    state->sprites[QIX_SPARX_SPRITE_INDEX].visible = true;
    state->nb_lifes = 0x03u;
    state->captured_zone = 0x00u;
    state->score = 0x0000u;
    state->sparx_direction = 0x00u;
    state->sparx_frame = 0x00u;
    state->sparx_move_tick = 0x00u;
    qix_enemy_init(&state->enemy, 1u, (uint16_t)sys_time);
    qix_render_reset_cache();
    BGP_REG = 0xE4;
    OBP0_REG = 0xE4;
    SPRITES_8x8;
    vsync();
    DISPLAY_OFF;
    set_bkg_data(0, 1, g_dark_bg_tile);
    set_bkg_data(line_tile_start, 8, g_line_tiles);
    set_bkg_data((uint8_t)(line_tile_start + 8u), 8, g_vline_tiles);
    set_bkg_data((uint8_t)(line_tile_start + 16u), 4, g_corner_tiles);
    set_bkg_tiles(0, 0, 20, 18, g_dark_bg_map);
    set_sprite_data(0, 1, g_player_sprite_tile);
    set_sprite_data(1, 6, g_sparx_sprite_tiles);
    set_sprite_data(QIX_ENEMY_TILE_START, QIX_ENEMY_TILE_COUNT, g_enemy_sprite_tiles);
    set_sprite_tile(QIX_ENEMY_SPRITE_ID, QIX_ENEMY_TILE_START);
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 1u), (uint8_t)(QIX_ENEMY_TILE_START + 1u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 2u), (uint8_t)(QIX_ENEMY_TILE_START + 2u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 3u), (uint8_t)(QIX_ENEMY_TILE_START + 3u));
    qix_game_enemy_render_cached(&state->enemy);
    player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    set_sprite_tile(player->id, player->tile);
    if (player->visible)
        move_sprite(player->id, player->x, player->y);
    else
        move_sprite(player->id, 0, 0);
    set_sprite_tile(state->sprites[QIX_SPARX_SPRITE_INDEX].id, state->sprites[QIX_SPARX_SPRITE_INDEX].tile);
    if (state->sprites[QIX_SPARX_SPRITE_INDEX].visible)
        move_sprite(state->sprites[QIX_SPARX_SPRITE_INDEX].id, state->sprites[QIX_SPARX_SPRITE_INDEX].x, state->sprites[QIX_SPARX_SPRITE_INDEX].y);
    else
        move_sprite(state->sprites[QIX_SPARX_SPRITE_INDEX].id, 0, 0);
    qix_game_topbar_render(state);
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

static void qix_game_topbar_render(qix_state_t *state)
{
    char captured_zone[4];
    char score[7];

    render_draw_text(0, 1, "QIX 75%");
    for (uint8_t i = 0; i < 3u; i++) {
        if (i < state->nb_lifes) {
            set_sprite_tile(i + 2u, 0);
            move_sprite(i + 2u, 62u + ((i + 1u) << 3), 24u);
        } else
            move_sprite(i + 2u, 0, 0);
    }
    render_clear_text(11, 1, 4u);
    render_draw_text(11, 1, uint8_to_str(state->captured_zone, captured_zone));
    render_draw_text(11 + my_strlen(captured_zone), 1, "%");
    render_clear_text(15, 1, 5u);
    uint16_to_str(state->score, score);
    render_draw_text(20 - my_strlen(score), 1, score);
    g_render_cache.nb_lifes = state->nb_lifes;
    g_render_cache.captured_zone = state->captured_zone;
    g_render_cache.score = state->score;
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

static void qix_game_enemy_hide_cached(void)
{
    for (uint8_t i = 0u; i < QIX_ENEMY_SPRITE_COUNT; i++)
        move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + i), 0u, 0u);
    g_render_cache.enemy_active = false;
}

static void qix_game_enemy_update_tiles(uint8_t anim_frame)
{
    uint8_t tile = (uint8_t)(QIX_ENEMY_TILE_START +
        (uint8_t)(anim_frame * QIX_ENEMY_TILES_PER_FRAME));

    set_sprite_tile(QIX_ENEMY_SPRITE_ID, tile);
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 1u), (uint8_t)(tile + 1u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 2u), (uint8_t)(tile + 2u));
    set_sprite_tile((uint8_t)(QIX_ENEMY_SPRITE_ID + 3u), (uint8_t)(tile + 3u));
    g_render_cache.enemy_anim_frame = anim_frame;
}

static void qix_game_enemy_update_position(uint8_t x, uint8_t y)
{
    uint8_t left = (uint8_t)(x - 4u);
    uint8_t top = (uint8_t)(y - 4u);

    move_sprite(QIX_ENEMY_SPRITE_ID, left, top);
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 1u), (uint8_t)(left + 8u), top);
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 2u), left, (uint8_t)(top + 8u));
    move_sprite((uint8_t)(QIX_ENEMY_SPRITE_ID + 3u), (uint8_t)(left + 8u),
        (uint8_t)(top + 8u));
    g_render_cache.enemy_x = x;
    g_render_cache.enemy_y = y;
    g_render_cache.enemy_active = true;
}

static void qix_game_enemy_render_cached(const qix_enemy_t *enemy)
{
    if (!enemy)
        return;
    if (!enemy->active) {
        if (g_render_cache.enemy_active)
            qix_game_enemy_hide_cached();
        return;
    }
    if (enemy->anim_frame != g_render_cache.enemy_anim_frame)
        qix_game_enemy_update_tiles(enemy->anim_frame);
    if (enemy->x != g_render_cache.enemy_x ||
        enemy->y != g_render_cache.enemy_y ||
        !g_render_cache.enemy_active)
        qix_game_enemy_update_position(enemy->x, enemy->y);
}

void qix_game_render(qix_state_t *state)
{
    qix_sprite_t *player = NULL;
    qix_sprite_t *sparx = NULL;
    uint8_t sparx_tile = 0;

    if (!state || !state->initialized)
        return;
    player = &state->sprites[QIX_PLAYER_SPRITE_INDEX];
    sparx = &state->sprites[QIX_SPARX_SPRITE_INDEX];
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
    sparx_tile = (uint8_t)(1u + state->sparx_frame);
    if (sparx_tile != g_render_cache.sparx_tile) {
        set_sprite_tile(sparx->id, sparx_tile);
        g_render_cache.sparx_tile = sparx_tile;
    }
    if (sparx->x != g_render_cache.sparx_x ||
        sparx->y != g_render_cache.sparx_y ||
        sparx->visible != g_render_cache.sparx_visible) {
        g_render_cache.sparx_x = sparx->x;
        g_render_cache.sparx_y = sparx->y;
        g_render_cache.sparx_visible = sparx->visible;
        if (sparx->visible)
            move_sprite(sparx->id, sparx->x, sparx->y);
        else
            move_sprite(sparx->id, 0, 0);
    }
    if (state->nb_lifes != g_render_cache.nb_lifes ||
        state->captured_zone != g_render_cache.captured_zone ||
        state->score != g_render_cache.score)
        qix_game_topbar_render(state);
    qix_game_enemy_render_cached(&state->enemy);
}
