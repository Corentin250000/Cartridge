/*
** EPITECH PROJECT, 2026
** qix_menu_scene.h
** File description:
** Cartridge_mirror
*/

#ifndef QIX_MENU_SCENE_H_
#define QIX_MENU_SCENE_H_

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "scene.h"
#include "input.h"
#include "qix_game.h"

#define QIX_MENU_SCENE_NAME "Qix-Menu"

#define QIX_MENU_OPTION_COUNT 2u
#define QIX_MENU_OPTION_Y ((uint8_t)15u)
#define QIX_MENU_FIRST_OPTION_X ((uint8_t)2u)
#define QIX_MENU_X_OFFSET ((uint8_t)9u)

#define QIX_MENU_BG_TILE_START (CUSTOM_FONT_TILE_START + CUSTOM_FONT_TILE_COUNT)
#define QIX_MENU_BG_TILE_COUNT 53U
#define QIX_MENU_BG_WIDTH 20u
#define QIX_MENU_BG_HEIGHT 18u

typedef struct qix_menu_state_s {
    bool initialized;
    uint8_t selected_option;
    bool editing_tag;
    uint8_t selected_tag_char;
    qix_save_t data;
} qix_menu_state_t;

typedef struct {
    bool ready;
    uint8_t selected_option;
    bool editing_tag;
    uint8_t selected_tag_char;
    char current_tag[QIX_TAG_SIZE + 1];
} qix_menu_text_cache_t;

scene_t *qix_menu_scene_create(void);
void qix_menu_scene_ctor(qix_menu_state_t *state);
void qix_menu_scene_dtor(qix_menu_state_t *state);
void qix_menu_scene_update(qix_menu_state_t *state, input_t *input, app_t *app);
void qix_menu_scene_render(qix_menu_state_t *state);

#endif /* QIX_MENU_SCENE_H_ */
