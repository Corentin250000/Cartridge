/*
** EPITECH PROJECT, 2026
** persona_menu_scene.h
** File description:
** Cartridge_mirror
*/

#ifndef PERSONA_MENU_SCENE_H_
#define PERSONA_MENU_SCENE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"

#define PERSONA_MENU_SCENE_NAME "Persona-Menu"

#define PERSONA_MENU_OPTION_X ((uint8_t)3u)
#define PERSONA_MENU_OPTION_COUNT ((uint8_t)3u)
#define PERSONA_MENU_FIRST_OPTION_ROW ((uint8_t)8u)

typedef struct persona_menu_state_s {
    bool initialized;
    bool save_data_exists;
    uint8_t selected_option;
} persona_menu_state_t;

typedef struct {
    bool ready;
    bool save_data_exists;
    uint8_t selected_option;
} persona_menu_text_cache_t;

scene_t *persona_menu_scene_create(void);
void persona_menu_scene_ctor(persona_menu_state_t *state);
void persona_menu_scene_dtor(persona_menu_state_t *state);
void persona_menu_scene_update(persona_menu_state_t *state, input_t *input, app_t *app);
void persona_menu_scene_render(persona_menu_state_t *state);

#endif /* PERSONA_MENU_SCENE_H_ */
