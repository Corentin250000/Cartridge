/*
** EPITECH PROJECT, 2026
** main_menu_scene.h
** File description:
** Cartridge_mirror
*/

#ifndef MAIN_MENU_SCENE_H_
#define MAIN_MENU_SCENE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"

typedef struct main_menu_state_s {
    bool initialized;
    uint8_t nb_of_options;
    uint8_t selected_option;
    uint8_t cursor_x;
    uint8_t cursor_y;
} main_menu_state_t;

scene_t *main_menu_scene_create(void);
void main_menu_scene_ctor(main_menu_state_t *state);
void main_menu_scene_dtor(main_menu_state_t *state);
void main_menu_scene_update(main_menu_state_t *state, input_t *input, app_t *app);
void main_menu_scene_render(main_menu_state_t *state);

#endif /* MAIN_MENU_SCENE_H_ */
