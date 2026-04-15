/*
** EPITECH PROJECT, 2026
** input.h
** File description:
** Cartridge_mirror
*/

#ifndef INPUT_H_
#define INPUT_H_

#include <stdbool.h>

typedef struct input_s {
    bool running;
} input_t;

bool input_ctor(input_t *input);
void input_dtor(input_t *input);
void input_poll(input_t *input);

#endif /* INPUT_H_ */
