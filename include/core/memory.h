/*
** EPITECH PROJECT, 2026
** memory.h
** File description:
** Cartridge_mirror
*/

#ifndef MEMORY_H_
#define MEMORY_H_

#include <stdbool.h>

typedef struct memory_s {
    bool running;
} memory_t;

bool memory_ctor(memory_t *memory);
void memory_dtor(memory_t *memory);

#endif /* MEMORY_H_ */
