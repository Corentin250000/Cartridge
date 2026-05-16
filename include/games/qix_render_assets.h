/*
** EPITECH PROJECT, 2026
** qix_render_assets.h
** File description:
** Qix render asset declarations
*/

#ifndef QIX_RENDER_ASSETS_H_
#define QIX_RENDER_ASSETS_H_

#include <stdint.h>
#include "qix_enemy.h"

extern const uint8_t g_qix_player_sprite_tile[16u];
extern const uint8_t g_qix_enemy_sprite_tiles[QIX_ENEMY_TILE_COUNT * 16u];
extern const uint8_t g_qix_sparx_sprite_tiles[6u * 16u];
extern const uint8_t g_qix_line_tiles[8u * 16u];
extern const uint8_t g_qix_vline_tiles[8u * 16u];
extern const uint8_t g_qix_corner_tiles[4u * 16u];
extern const uint8_t g_qix_claim_tiles[2u * 16u];

#endif /* QIX_RENDER_ASSETS_H_ */
