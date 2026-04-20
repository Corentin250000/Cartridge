/*
** EPITECH PROJECT, 2026
** render.c
** File description:
** Cartridge_mirror
*/

#include <gb/gb.h>
#include <gbdk/console.h>
#include <gbdk/font.h>
#include "render.h"
#include "scene_manager.h"

static uint8_t render_palette_fade_towards_black(uint8_t palette, uint8_t level)
{
    uint8_t result = 0;
    uint8_t color = 0;
    uint8_t value = 0;

    for (color = 0; color < 4; color++) {
        value = (uint8_t)((palette >> (color * 2)) & 0x03u);
        value = (uint8_t)((value + level > 3u) ? 3u : value + level);
        result |= (uint8_t)(value << (color * 2));
    }
    return result;
}

static void render_apply_scene_transition(scene_manager_t *scene_manager)
{
    uint8_t level = 0;

    if (!scene_manager || scene_manager->transition_phase == SCENE_TRANSITION_DONE)
        return;
    if (scene_manager->transition_phase == SCENE_TRANSITION_HOLD_BLACK) {
        BGP_REG = 0xFF;
        OBP0_REG = 0xFF;
        OBP1_REG = 0xFF;
        return;
    }
    level = scene_manager->transition_step;
    if (scene_manager->transition_phase == SCENE_TRANSITION_FADE_TO_BLACK) {
        BGP_REG = render_palette_fade_towards_black(scene_manager->source_bgp,
            level);
        OBP0_REG = render_palette_fade_towards_black(scene_manager->source_obp0,
            level);
        OBP1_REG = render_palette_fade_towards_black(scene_manager->source_obp1,
            level);
        return;
    }
    BGP_REG = render_palette_fade_towards_black(scene_manager->target_bgp, level);
    OBP0_REG = render_palette_fade_towards_black(scene_manager->target_obp0,
        level);
    OBP1_REG = render_palette_fade_towards_black(scene_manager->target_obp1,
        level);
}

bool render_ctor(render_t *render)
{
    (void)render;
    font_init();
    font_set(font_load(font_ibm));
    return true;
}

void render_dtor(render_t *render)
{
    (void)render;
    return;
}

void render_begin(render_t *render, scene_manager_t *scene_manager)
{
    (void)render;
    (void)scene_manager;
    return;
}

void render_end(render_t *render, scene_manager_t *scene_manager)
{
    (void)render;
    render_apply_scene_transition(scene_manager);
    wait_vbl_done();
    return;
}

void render_draw_text(uint8_t tile_x, uint8_t tile_y, const char *text)
{
    uint8_t x = tile_x;

    if (!text)
        return;
    while (*text && x < 20) {
        gotoxy(x, tile_y);
        setchar(*text);
        x++;
        text++;
    }
}
