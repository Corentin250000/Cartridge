/*
** EPITECH PROJECT, 2026
** game.h
** File description:
** Cartridge_mirror
*/

/**
 * @file game.h
 * @brief Cartridge game registry descriptors.
 *
 * This header defines the metadata used by the main menu and save system to
 * discover the games compiled into the current cartridge build.
 */

#ifndef GAME_H_
#define GAME_H_

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "scene.h"

/** @brief Convert a payload size into its SRAM footprint including metadata. */
#define SLOT_SIZE(size) (SAVE_HEADER_SIZE + (size))

/** @brief Static description of one selectable game. */
typedef struct game_descriptor_s {
	/** @brief Stable game name used for display and save lookup. */
	const char *name;
	/** @brief Factory creating the first scene for this game. */
	scene_t *(*create_scene)(void);
	/** @brief ROM bank containing the entry scene factory. */
	uint8_t scene_bank;
	/** @brief Offset of this game's save slot inside external SRAM. */
	uint16_t save_offset;
	/** @brief Maximum payload size accepted for this game's save data. */
	uint16_t save_capacity;
} game_descriptor_t;

/**
 * @brief Return the number of games available in the current cartridge build.
 * @return Number of registry entries.
 */
size_t game_registry_count(void);

/**
 * @brief Return a game descriptor by index.
 * @param index Registry index in the range `[0, game_registry_count())`.
 * @return Descriptor pointer, or `NULL` when the index is out of range.
 */
const game_descriptor_t *game_registry_get(size_t index);

/**
 * @brief Find a game descriptor by stable name.
 * @param name Game name to search for.
 * @return Descriptor pointer, or `NULL` if no registered game matches.
 */
const game_descriptor_t *game_registry_find(const char *name);

#endif /* GAME_H_ */
