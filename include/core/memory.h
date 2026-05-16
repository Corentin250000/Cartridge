/*
** EPITECH PROJECT, 2026
** memory.h
** File description:
** Cartridge_mirror
*/

/**
 * @file memory.h
 * @brief External cartridge SRAM save/load API.
 *
 * Save payloads are wrapped in a small header containing a magic value,
 * version, payload size, and checksum. Game names are resolved through the game
 * registry so split cartridges keep their original SRAM offsets.
 */

#ifndef MEMORY_H_
#define MEMORY_H_

#include <stdbool.h>
#include <stdint.h>

/** @brief Start address of external SRAM on Game Boy. */
#define SRAM_BASE ((uint8_t *)0xA000u)
/** @brief Size of one accessible SRAM bank window (`$A000-$BFFF`). */
#define SRAM_SIZE 0x2000u
/** @brief Marker stored before payloads to detect valid save entries. */
#define SAVE_MAGIC 0x53415645u
/** @brief Save format version used for compatibility checks. */
#define SAVE_VERSION 1u
/** @brief Bytes used by the save header: magic, version, size, checksum. */
#define SAVE_HEADER_SIZE 10u

/** @brief SRAM subsystem runtime state. */
typedef struct memory_s {
    /** @brief True while the memory subsystem is initialized. */
    bool running;
} memory_t;

/**
 * @brief Initialize the SRAM subsystem.
 * @param memory Memory subsystem state.
 * @return `true` when initialized.
 */
bool memory_ctor(memory_t *memory);

/**
 * @brief Shut down the SRAM subsystem.
 * @param memory Memory subsystem state.
 */
void memory_dtor(memory_t *memory);

/**
 * @brief Save one game's payload into its registry-defined SRAM slot.
 * @param game_id Stable game name.
 * @param data Payload bytes to persist.
 * @param size Payload size in bytes.
 * @return `true` when the payload was written.
 */
bool memory_save_data(const char *game_id, const void *data, uint16_t size);

/**
 * @brief Load one game's payload from SRAM.
 * @param game_id Stable game name.
 * @param out Destination buffer.
 * @param max_size Destination buffer capacity.
 * @param out_size Optional payload size output.
 * @return `true` when a valid payload was loaded.
 */
bool memory_load_data(const char *game_id, void *out, uint16_t max_size, uint16_t *out_size);

/**
 * @brief Clear one game's save header and payload bytes.
 * @param game_id Stable game name.
 */
void memory_clear_data(const char *game_id);

/**
 * @brief Check whether a valid save payload exists for a game.
 * @param game_id Stable game name.
 * @return `true` when the save header and checksum are valid.
 */
bool memory_save_exists(const char *game_id);

#endif /* MEMORY_H_ */
