/*
** EPITECH PROJECT, 2026
** termina_menu_data.h
** File description:
** Generated Termina menu background data
*/

/**
 * @file termina_menu_data.h
 * @brief Generated tiles and map for the Termina menu background.
 */

#ifndef TERMINA_MENU_DATA_H_
#define TERMINA_MENU_DATA_H_

#include <stdint.h>
#include "render.h"

/** @brief First VRAM tile index used by the Termina menu background. */
#define TERMINA_MENU_BG_TILE_START \
    ((uint8_t)(CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT))
/** @brief Number of generated background tiles. */
#define TERMINA_MENU_BG_TILE_COUNT ((uint8_t)208u)
/** @brief Width of the Termina menu tile map in tiles. */
#define TERMINA_MENU_BG_MAP_WIDTH ((uint8_t)20u)
/** @brief Height of the Termina menu tile map in tiles. */
#define TERMINA_MENU_BG_MAP_HEIGHT ((uint8_t)18u)

/** @brief Generated 2bpp tile data for the Termina menu background. */
extern const uint8_t g_termina_menu_bg_tiles[];
/** @brief Generated tile map for the Termina menu background. */
extern const uint8_t g_termina_menu_bg_map[];

#endif /* TERMINA_MENU_DATA_H_ */
