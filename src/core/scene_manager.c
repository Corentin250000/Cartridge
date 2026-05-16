/*
** EPITECH PROJECT, 2026
** scene_manager.c
** File description:
** Cartridge_mirror
*/

/**
 * @file scene_manager.c
 * @brief Scene ownership, swap, cleanup, and palette transition implementation.
 */

#include "scene_manager.h"
#include <gb/gb.h>
#include "app.h"
#include "banks.h"

static const unsigned char g_empty_tile_data[] = {
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00,
    0x00, 0x00, 0x00, 0x00
};

static unsigned char g_empty_tile_map[20 * 18] = {0};

static const uint8_t g_fade_to_black_sounds[SCENE_TRANSITION_MAX_STEP + 1u]
[AUDIO_REG_COUNT] = {
    {0x00, 0x00, 0x00, 0x00, 0x00},
    {0x00, 0x80, 0xF1, 0x48, 0x87},
    {0x00, 0x80, 0xF1, 0x38, 0x87},
    {0x00, 0x80, 0xF1, 0x28, 0x87}
};

static const uint8_t g_fade_from_black_sounds[SCENE_TRANSITION_MAX_STEP + 1u]
[AUDIO_REG_COUNT] = {
    {0x00, 0x80, 0xF1, 0x48, 0x87},
    {0x00, 0x80, 0xF1, 0x38, 0x87},
    {0x00, 0x80, 0xF1, 0x28, 0x87},
    {0x00, 0x80, 0xF1, 0x18, 0x87}
};

static void scene_manager_clear_tile_data(void)
{
    uint16_t tile = 0u;

    for (tile = 0u; tile < 256u; tile++) {
        set_bkg_data(tile, 1, g_empty_tile_data);
        set_sprite_data(tile, 1, g_empty_tile_data);
    }
}

static void scene_manager_clear_video_state(void)
{
    uint8_t sprite_id = 0;

    vsync();
    DISPLAY_OFF;
    HIDE_BKG;
    HIDE_WIN;
    HIDE_SPRITES;
    BGP_REG = 0xFF;
    OBP0_REG = 0xFF;
    OBP1_REG = 0xFF;
    for (sprite_id = 0; sprite_id < 40u; sprite_id++)
        move_sprite(sprite_id, 0, 0);
    scene_manager_clear_tile_data();
    set_bkg_tiles(0, 0, 20, 18, g_empty_tile_map);
}

static void scene_manager_call_dtor(scene_manager_t *scene_manager)
{
    uint8_t saved_bank = CURRENT_BANK;

    if (!scene_manager->current_scene)
        return;
    SWITCH_ROM(scene_manager->current_scene_bank);
    if (scene_manager->current_scene->dtor)
        scene_manager->current_scene->dtor(scene_manager->current_scene);
    SWITCH_ROM(saved_bank);
}

static void scene_manager_set_now(scene_manager_t *scene_manager,
    scene_t *new_scene, uint8_t scene_bank)
{
    scene_manager_call_dtor(scene_manager);
    scene_manager->current_scene = new_scene;
    scene_manager->current_scene_bank = scene_bank;
}

static void scene_manager_capture_target_palette(scene_manager_t *scene_manager,
    app_t *app)
{
    input_t saved_input;

    if (!scene_manager || !app)
        return;
    saved_input = app->input;
    app->input.last_keys = 0;
    app->input.keys = 0;
    SWITCH_ROM(scene_manager->current_scene_bank);
    if (scene_manager->current_scene && scene_manager->current_scene->update)
        scene_manager->current_scene->update(scene_manager->current_scene, app);
    SWITCH_ROM(MAIN_ROM_BANK);
    app->input = saved_input;
    scene_manager->target_bgp = BGP_REG;
    scene_manager->target_obp0 = OBP0_REG;
    scene_manager->target_obp1 = OBP1_REG;
}

static void scene_manager_update_fade_to_black(scene_manager_t *scene_manager,
    app_t *app)
{
    scene_manager->transition_counter++;
    if (scene_manager->transition_counter < SCENE_TRANSITION_STEP_FRAMES)
        return;
    scene_manager->transition_counter = 0;
    if (scene_manager->transition_step < SCENE_TRANSITION_MAX_STEP)
        scene_manager->transition_step++;
    if (scene_manager->transition_step != 0 &&
        scene_manager->transition_step <= SCENE_TRANSITION_MAX_STEP)
        audio_play_sound(
            g_fade_to_black_sounds[scene_manager->transition_step]);
    if (scene_manager->transition_step != SCENE_TRANSITION_MAX_STEP)
        return;
    scene_manager->transition_phase = SCENE_TRANSITION_HOLD_BLACK;
    if (scene_manager->pending_scene) {
        scene_manager_clear_video_state();
        render_reload_custom_font(&app->render);
        scene_manager_set_now(scene_manager, scene_manager->pending_scene,
            scene_manager->pending_scene_bank);
        scene_manager->pending_scene = NULL;
        scene_manager->pending_scene_bank = MAIN_ROM_BANK;
        scene_manager_capture_target_palette(scene_manager, app);
        BGP_REG = 0xFF;
        OBP0_REG = 0xFF;
        OBP1_REG = 0xFF;
    }
}

static void scene_manager_update_hold_black(scene_manager_t *scene_manager)
{
    scene_manager->transition_counter++;
    if (scene_manager->transition_counter < SCENE_TRANSITION_HOLD_FRAMES)
        return;
    scene_manager->transition_counter = 0;
    scene_manager->transition_phase = SCENE_TRANSITION_FADE_FROM_BLACK;
    scene_manager->transition_step = SCENE_TRANSITION_MAX_STEP;
    vsync();
    DISPLAY_ON;
}

static void scene_manager_update_fade_from_black(scene_manager_t *scene_manager)
{
    scene_manager->transition_counter++;
    if (scene_manager->transition_counter < SCENE_TRANSITION_STEP_FRAMES)
        return;
    scene_manager->transition_counter = 0;
    if (scene_manager->transition_step <= SCENE_TRANSITION_MAX_STEP)
        audio_play_sound(
            g_fade_from_black_sounds[scene_manager->transition_step]);
    if (scene_manager->transition_step == 0) {
        scene_manager->transition_phase = SCENE_TRANSITION_DONE;
        BGP_REG = scene_manager->target_bgp;
        OBP0_REG = scene_manager->target_obp0;
        OBP1_REG = scene_manager->target_obp1;
        return;
    }
    scene_manager->transition_step--;
}

bool scene_manager_ctor(scene_manager_t *scene_manager)
{
    if (!scene_manager)
        return false;
    scene_manager->current_scene = NULL;
    scene_manager->pending_scene = NULL;
    scene_manager->current_scene_bank = MAIN_ROM_BANK;
    scene_manager->pending_scene_bank = MAIN_ROM_BANK;
    scene_manager->transition_phase = SCENE_TRANSITION_DONE;
    scene_manager->transition_step = 0;
    scene_manager->transition_counter = 0;
    scene_manager->source_bgp = 0xE4;
    scene_manager->source_obp0 = 0xE4;
    scene_manager->source_obp1 = 0xE4;
    scene_manager->target_bgp = 0xE4;
    scene_manager->target_obp0 = 0xE4;
    scene_manager->target_obp1 = 0xE4;
    return true;
}

void scene_manager_dtor(scene_manager_t *scene_manager)
{
    if (!scene_manager)
        return;
    scene_manager_call_dtor(scene_manager);
    scene_manager->current_scene = NULL;
    scene_manager->pending_scene = NULL;
    scene_manager->current_scene_bank = MAIN_ROM_BANK;
    scene_manager->pending_scene_bank = MAIN_ROM_BANK;
    scene_manager->transition_phase = SCENE_TRANSITION_DONE;
    return;
}

bool scene_manager_set(scene_manager_t *scene_manager, scene_t *new_scene)
{
    return scene_manager_set_bank(scene_manager, new_scene, CURRENT_BANK);
}

bool scene_manager_set_bank(scene_manager_t *scene_manager, scene_t *new_scene,
    uint8_t scene_bank)
{
    if (!scene_manager || !new_scene)
        return false;
    scene_manager_set_now(scene_manager, new_scene, scene_bank);
    scene_manager->pending_scene = NULL;
    scene_manager->pending_scene_bank = MAIN_ROM_BANK;
    scene_manager->transition_phase = SCENE_TRANSITION_DONE;
    return true;
}

bool scene_manager_transition_to(scene_manager_t *scene_manager, scene_t *new_scene, audio_t *audio)
{
    return scene_manager_transition_to_bank(scene_manager, new_scene,
        CURRENT_BANK, audio);
}

bool scene_manager_transition_to_bank(scene_manager_t *scene_manager,
    scene_t *new_scene, uint8_t scene_bank, audio_t *audio)
{
    if (!scene_manager || !new_scene ||
        scene_manager->transition_phase != SCENE_TRANSITION_DONE)
        return false;
    scene_manager->pending_scene = new_scene;
    scene_manager->pending_scene_bank = scene_bank;
    scene_manager->transition_phase = SCENE_TRANSITION_FADE_TO_BLACK;
    scene_manager->transition_step = 0;
    scene_manager->transition_counter = 0;
    scene_manager->source_bgp = BGP_REG;
    scene_manager->source_obp0 = OBP0_REG;
    scene_manager->source_obp1 = OBP1_REG;
    scene_manager->target_bgp = BGP_REG;
    scene_manager->target_obp0 = OBP0_REG;
    scene_manager->target_obp1 = OBP1_REG;
    audio_stop_music(audio);
    return true;
}

bool scene_manager_transition_to_factory_bank(scene_manager_t *scene_manager,
    scene_t *(*create_scene)(void), uint8_t scene_bank, audio_t *audio)
{
    uint8_t saved_bank = CURRENT_BANK;
    scene_t *new_scene = NULL;

    if (!scene_manager || !create_scene)
        return false;
    SWITCH_ROM(scene_bank);
    new_scene = create_scene();
    SWITCH_ROM(saved_bank);
    return scene_manager_transition_to_bank(scene_manager, new_scene,
        scene_bank, audio);
}

static void scene_manager_update_transition(scene_manager_t *scene_manager, app_t *app)
{
    if (scene_manager->transition_phase == SCENE_TRANSITION_FADE_TO_BLACK) {
        scene_manager_update_fade_to_black(scene_manager, app);
        return;
    }
    if (scene_manager->transition_phase == SCENE_TRANSITION_HOLD_BLACK) {
        scene_manager_update_hold_black(scene_manager);
        return;
    }
    scene_manager_update_fade_from_black(scene_manager);
}

void scene_manager_update(scene_manager_t *scene_manager, app_t *app)
{
    if (!scene_manager || !scene_manager->current_scene)
        return;
    if (scene_manager->transition_phase != SCENE_TRANSITION_DONE) {
        scene_manager_update_transition(scene_manager, app);
        return;
    }
    SWITCH_ROM(scene_manager->current_scene_bank);
    if (scene_manager->current_scene->update)
        scene_manager->current_scene->update(scene_manager->current_scene, app);
    SWITCH_ROM(MAIN_ROM_BANK);
    return;
}

void scene_manager_render(scene_manager_t *scene_manager, app_t *app)
{
    if (!scene_manager || !scene_manager->current_scene)
        return;
    if (scene_manager->transition_phase != SCENE_TRANSITION_DONE)
        return;
    SWITCH_ROM(scene_manager->current_scene_bank);
    if (scene_manager->current_scene->render)
        scene_manager->current_scene->render(scene_manager->current_scene, app);
    SWITCH_ROM(MAIN_ROM_BANK);
    return;
}
