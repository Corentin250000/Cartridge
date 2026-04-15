/*
** EPITECH PROJECT, 2026
** input.h
** File description:
** Cartridge_mirror
*/

#ifndef INPUT_H_
#define INPUT_H_

#include <gb/gb.h>
#include <stdbool.h>

typedef struct input_s {
    uint8_t last_keys;
    uint8_t keys;
} input_t;

bool input_ctor(input_t *input);
void input_dtor(input_t *input);
void input_poll(input_t *input);

// "inline" suggests the compiler to replace the function call with its
//          code directly inside the target file for optimization purposes
static inline uint8_t input_pressed(input_t *input, uint8_t key)
{
    return (input->keys & key) && !(input->last_keys & key);
}
static inline uint8_t input_released(input_t *input, uint8_t key)
{
    return !(input->keys & key) && (input->last_keys & key);
}
static inline uint8_t input_held(input_t *input, uint8_t key)
{
    return (input->keys & key);
}

#endif /* INPUT_H_ */
