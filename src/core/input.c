/*
** EPITECH PROJECT, 2026
** input.c
** File description:
** Cartridge_mirror
*/

/**
 * @file input.c
 * @brief Joypad polling implementation.
 */

#include "input.h"

bool input_ctor(input_t *input)
{
    if (!input)
        return false;
    input->last_keys = 0;
    input->keys = joypad();
    return true;
}

void input_dtor(input_t *input)
{
    (void)input;
    return;
}

void input_poll(input_t *input)
{
    if (!input)
        return;
    input->last_keys = input->keys;
    input->keys = joypad();
    return;
}
