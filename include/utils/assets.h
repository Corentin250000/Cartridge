/*
** EPITECH PROJECT, 2026
** assets.h
** File description:
** Shared asset tiles
*/

/**
 * @file assets.h
 * @brief Shared one-tile graphics used by multiple scenes.
 */

#ifndef ASSETS_H_
#define ASSETS_H_

#include <stdint.h>

/** @brief Blank background tile alias. */
#define ASSET_TILE_BLANK_BG g_asset_tile_blank_bg
/** @brief White background tile alias kept for readability at call sites. */
#define ASSET_TILE_WHITE_BG g_asset_tile_blank_bg
/** @brief Solid white sprite tile alias. */
#define ASSET_TILE_WHITE_SPRITE g_asset_tile_white_sprite

/** @brief Blank 2bpp background tile. */
extern const uint8_t g_asset_tile_blank_bg[16];
/** @brief Solid white 2bpp sprite tile. */
extern const uint8_t g_asset_tile_white_sprite[16];

#endif /* ASSETS_H_ */
