/*
** EPITECH PROJECT, 2026
** memory.h
** File description:
** Cartridge_mirror
*/

#ifndef MEMORY_H_
#define MEMORY_H_

#include <stdbool.h>
#include <stdint.h>

#define SRAM_BASE ((uint8_t *)0xA000u)  // Start address of external SRAM on GB
#define SRAM_SIZE 0x2000u               // Size of a single SRAM bank ($A000-$BFFF)
#define SAVE_MAGIC 0x53415645u          // Our marker to detect valid data
#define SAVE_VERSION 1u                 // Save format version for compatibility
#define SAVE_HEADER_SIZE 10u            // Magic(4) + Version(2) + Size(2) + Checksum(2)

typedef struct memory_s {
    bool running;
} memory_t;

bool memory_ctor(memory_t *memory);
void memory_dtor(memory_t *memory);
bool memory_save_data(const char *game_id, const void *data, uint16_t size);
bool memory_load_data(const char *game_id, void *out, uint16_t max_size, uint16_t *out_size);
void memory_clear_data(const char *game_id);
bool memory_save_exists(const char *game_id);

#endif /* MEMORY_H_ */
