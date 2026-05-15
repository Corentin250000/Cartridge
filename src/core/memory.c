/*
** EPITECH PROJECT, 2026
** Cartridge_mirror
** File description:
** memory.c
*/

/**
 * @file memory.c
 * @brief MBC1 SRAM persistence implementation with save headers.
 */

#include "core/memory.h"
#include "game.h"
#include <gb/gb.h>
#include <string.h>
#include <stdbool.h>
#include <stdint.h>

// MBC1 SRAM is typically 8KB max (0x2000)
#define SRAM_SIZE_BYTES 0x2000
// MBC1 --> we force BANK 0 only.
#define SRAM_ENABLE()  ENABLE_RAM
#define SRAM_DISABLE() DISABLE_RAM
#define SRAM_BANK(x)   (void)(x)

static uint16_t memory_checksum(const uint8_t *data, uint16_t size)
{
    uint16_t sum = 0;

    if (!data)
        return 0;
    for (uint16_t i = 0; i < size; i++)
        sum += data[i];
    return sum;
}

static uint8_t *memory_entry_base(const game_descriptor_t *game)
{
    if (!game || game->save_capacity == 0)
        return NULL;
    if (game->save_offset + SAVE_HEADER_SIZE + game->save_capacity > SRAM_SIZE_BYTES)
        return NULL;
    return SRAM_BASE + game->save_offset;
}

static uint8_t memory_get_byte(uint32_t value, uint8_t shift)
{
    return (uint8_t)((value >> shift) & 0xFFu);
}

static void memory_write_header(uint8_t *base, uint16_t size, uint16_t checksum)
{
    base[0] = memory_get_byte(SAVE_MAGIC, 0);
    base[1] = memory_get_byte(SAVE_MAGIC, 8);
    base[2] = memory_get_byte(SAVE_MAGIC, 16);
    base[3] = memory_get_byte(SAVE_MAGIC, 24);
    base[4] = memory_get_byte(SAVE_VERSION, 0);
    base[5] = memory_get_byte(SAVE_VERSION, 8);
    base[6] = memory_get_byte(size, 0);
    base[7] = memory_get_byte(size, 8);
    base[8] = memory_get_byte(checksum, 0);
    base[9] = memory_get_byte(checksum, 8);
}

static bool memory_read_header(const uint8_t *base, uint16_t *size, uint16_t *checksum)
{
    uint32_t magic = 0;
    uint16_t version = 0;

    magic  = (uint32_t)base[0]
           | ((uint32_t)base[1] << 8)
           | ((uint32_t)base[2] << 16)
           | ((uint32_t)base[3] << 24);
    version = (uint16_t)base[4] | ((uint16_t)base[5] << 8);
    if (magic != SAVE_MAGIC || version != SAVE_VERSION)
        return false;
    *size = (uint16_t)base[6] | ((uint16_t)base[7] << 8);
    *checksum = (uint16_t)base[8] | ((uint16_t)base[9] << 8);
    return true;
}

static bool memory_validate_entry(const uint8_t *base, uint16_t capacity,
    uint16_t max_size, uint16_t *out_size)
{
    uint16_t size;
    uint16_t checksum;
    uint16_t computed;

    if (!memory_read_header(base, &size, &checksum))
        return false;
    if (size > capacity || size > max_size)
        return false;
    computed = memory_checksum(base + SAVE_HEADER_SIZE, size);
    if (computed != checksum)
        return false;
    *out_size = size;
    return true;
}

static const uint8_t *memory_find_load_base(const game_descriptor_t *game,
    uint16_t max_size, uint16_t *out_size)
{
    const uint8_t *base = memory_entry_base(game);

    if (!base)
        return NULL;
    if (memory_validate_entry(base, game->save_capacity, max_size, out_size))
        return base;
    if (game->save_offset != 0u &&
        memory_validate_entry(SRAM_BASE, game->save_capacity, max_size,
            out_size))
        return SRAM_BASE;
    return NULL;
}

bool memory_ctor(memory_t *memory)
{
    if (!memory)
        return false;
    memory->running = true;
    return true;
}

void memory_dtor(memory_t *memory)
{
    if (!memory)
        return;
    memory->running = false;
}

bool memory_save_data(const char *game_id, const void *data, uint16_t size)
{
    const game_descriptor_t *game = game_registry_find(game_id);
    uint8_t *base;
    const uint8_t *payload = (const uint8_t *)data;
    uint16_t checksum;

    if (!game || !data)
        return false;
    if (size > game->save_capacity)
        return false;
    base = memory_entry_base(game);
    if (!base)
        return false;
    checksum = memory_checksum(payload, size);
    SRAM_ENABLE();
    memory_write_header(base, size, checksum);
    memcpy(base + SAVE_HEADER_SIZE, payload, size);
    SRAM_DISABLE();
    return true;
}

bool memory_load_data(const char *game_id, void *out, uint16_t max_size, uint16_t *out_size)
{
    const game_descriptor_t *game = game_registry_find(game_id);
    const uint8_t *base;
    uint16_t size = 0;

    if (!game || !out || !out_size)
        return false;
    SRAM_ENABLE();
    base = memory_find_load_base(game, max_size, &size);
    if (!base) {
        SRAM_DISABLE();
        return false;
    }
    memcpy(out, base + SAVE_HEADER_SIZE, size);
    SRAM_DISABLE();
    *out_size = size;
    return true;
}

void memory_clear_data(const char *game_id)
{
    const game_descriptor_t *game = game_registry_find(game_id);
    uint8_t *base;
    uint16_t total;

    if (!game)
        return;
    base = memory_entry_base(game);
    if (!base)
        return;
    total = SAVE_HEADER_SIZE + game->save_capacity;
    SRAM_ENABLE();
    memset(base, 0, total);
    SRAM_DISABLE();
}

bool memory_save_exists(const char *game_id)
{
    const game_descriptor_t *game = game_registry_find(game_id);
    uint16_t size;
    const uint8_t *base;

    if (!game)
        return false;
    SRAM_ENABLE();
    base = memory_find_load_base(game, game->save_capacity, &size);
    SRAM_DISABLE();
    return base != NULL;
}
