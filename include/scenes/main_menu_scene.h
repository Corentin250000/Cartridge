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

#define MAIN_MENU_SCENE_NAME "Main-Menu"

#define MAIN_MENU_TITLE_X ((uint8_t)6u)
#define MAIN_MENU_TITLE_Y ((uint8_t)4u)
#define MAIN_MENU_OPTION_X ((uint8_t)3u)

#define MAIN_MENU_BG_TILE_START (CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT)
#define MAIN_MENU_BG_TILE_COUNT 6u
#define MAIN_MENU_BG_WIDTH 20u
#define MAIN_MENU_BG_HEIGHT 18u

typedef struct main_menu_state_s {
    bool initialized;
    uint8_t game_count;
    uint8_t first_option_row;
    uint8_t max_visible_games;
    uint8_t selected_option;
} main_menu_state_t;

typedef struct {
    bool ready;
    uint8_t game_count;
    uint8_t first_option_row;
    uint8_t max_visible_games;
    uint8_t selected_option;
} main_menu_text_cache_t;

scene_t *main_menu_scene_create(void);
void main_menu_scene_ctor(main_menu_state_t *state);
void main_menu_scene_dtor(main_menu_state_t *state);
void main_menu_scene_update(main_menu_state_t *state, input_t *input, app_t *app);
void main_menu_scene_render(main_menu_state_t *state);

#endif /* MAIN_MENU_SCENE_H_ */
