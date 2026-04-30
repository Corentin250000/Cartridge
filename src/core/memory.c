/*
** EPITECH PROJECT, 2026
** memory.c
** File description:
** Cartridge_mirror
*/

// "core/" to avoid calling the default lib <memory.h>
#include "core/memory.h"
#include "game.h"
#include <gb/gb.h>
#include <string.h>

#if defined(ENABLE_RAM_MBC5)
#define SRAM_ENABLE() do { ENABLE_RAM_MBC5; } while (0)
#define SRAM_DISABLE() do { DISABLE_RAM_MBC5; } while (0)
#define SRAM_BANK(x) do { SWITCH_RAM_MBC5(x); } while (0)
#else
#error "MBC5 required for SRAM helpers in memory.c"
#endif

static uint16_t memory_checksum(const uint8_t *data, uint16_t size)
{
    uint16_t sum = 0;
    uint16_t i = 0;

    if (!data)
        return 0;
    for (i = 0; i < size; i++)
        sum = (uint16_t)(sum + data[i]);
    return sum;
}

static uint8_t *memory_entry_base(const game_descriptor_t *game)
{
    if (!game || game->save_capacity == 0)
        return NULL;
    if ((uint32_t)game->save_offset + SAVE_HEADER_SIZE + game->save_capacity > SRAM_SIZE)
        return NULL;
    return SRAM_BASE + game->save_offset;
}

static uint8_t memory_get_byte(uint32_t value, uint8_t shift)
{
    return (uint8_t)((value >> shift) & 0xFFu);
}

static void memory_write_header(uint8_t *base, uint16_t size, uint16_t checksum)
{
    base[0] = memory_get_byte((uint32_t)SAVE_MAGIC, 0);
    base[1] = memory_get_byte((uint32_t)SAVE_MAGIC, 8);
    base[2] = memory_get_byte((uint32_t)SAVE_MAGIC, 16);
    base[3] = memory_get_byte((uint32_t)SAVE_MAGIC, 24);
    base[4] = memory_get_byte((uint32_t)SAVE_VERSION, 0);
    base[5] = memory_get_byte((uint32_t)SAVE_VERSION, 8);
    base[6] = memory_get_byte((uint32_t)size, 0);
    base[7] = memory_get_byte((uint32_t)size, 8);
    base[8] = memory_get_byte((uint32_t)checksum, 0);
    base[9] = memory_get_byte((uint32_t)checksum, 8);
}

static bool memory_read_header(const uint8_t *base, uint16_t *size, uint16_t *checksum)
{
    uint32_t magic = 0;
    uint16_t version = 0;

    magic |= (uint32_t)base[0];
    magic |= (uint32_t)base[1] << 8;
    magic |= (uint32_t)base[2] << 16;
    magic |= (uint32_t)base[3] << 24;
    version |= (uint16_t)base[4];
    version |= (uint16_t)base[5] << 8;
    if (magic != SAVE_MAGIC || version != SAVE_VERSION)
        return false;
    *size = (uint16_t)base[6] | ((uint16_t)base[7] << 8);
    *checksum = (uint16_t)base[8] | ((uint16_t)base[9] << 8);
    return true;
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
    uint8_t *base = NULL;
    const uint8_t *payload = (const uint8_t *)data;
    uint16_t checksum = 0;

    if (!game || !data)
        return false;
    if (size > game->save_capacity)
        return false;
    base = memory_entry_base(game);
    if (!base)
        return false;
    checksum = memory_checksum(payload, size);
    SRAM_ENABLE();
    SRAM_BANK(0);
    memory_write_header(base, size, checksum);
    memcpy(base + SAVE_HEADER_SIZE, payload, size);
    SRAM_DISABLE();
    return true;
}

bool memory_load_data(const char *game_id, void *out, uint16_t max_size, uint16_t *out_size)
{
    const game_descriptor_t *game = game_registry_find(game_id);
    const uint8_t *base = NULL;
    uint16_t size = 0;
    uint16_t checksum = 0;
    uint16_t computed = 0;

    if (!game || !out || !out_size)
        return false;
    base = memory_entry_base(game);
    if (!base)
        return false;
    SRAM_ENABLE();
    SRAM_BANK(0);
    if (memory_read_header(base, &size, &checksum) == false) {
        SRAM_DISABLE();
        return false;
    }
    if (size > game->save_capacity || size > max_size) {
        SRAM_DISABLE();
        return false;
    }
    memcpy(out, base + SAVE_HEADER_SIZE, size);
    computed = memory_checksum((const uint8_t *)out, size);
    SRAM_DISABLE();
    if (computed != checksum)
        return false;
    *out_size = size;
    return true;
}

void memory_clear_data(const char *game_id)
{
    const game_descriptor_t *game = game_registry_find(game_id);
    uint8_t *base = NULL;

    if (!game)
        return;
    base = memory_entry_base(game);
    if (!base)
        return;
    SRAM_ENABLE();
    SRAM_BANK(0);
    memset(base, 0, SAVE_HEADER_SIZE + game->save_capacity);
    SRAM_DISABLE();
}

bool memory_save_exists(const char *game_id)
{
    const game_descriptor_t *game = game_registry_find(game_id);
    const uint8_t *base = NULL;
    uint16_t size = 0;
    uint16_t checksum = 0;

    if (!game)
        return false;
    base = memory_entry_base(game);
    if (!base)
        return false;
    SRAM_ENABLE();
    SRAM_BANK(0);
    if (memory_read_header(base, &size, &checksum) == false) {
        SRAM_DISABLE();
        return false;
    }
    SRAM_DISABLE();
    return true;
}
