/*
** EPITECH PROJECT, 2026
** main.c
** File description:
** Cartridge_mirror
*/

/**
 * @file main.c
 * @brief Game Boy entry point and frame loop.
 */

#include <gb/gb.h>
#include "app.h"
#include "scene_manager.h"
#include "input.h"
#include "render.h"
#include "main_menu_scene.h"
#include "gb_random.h"
#include "banks.h"

int main(void)
{
    app_t app;

    if (!app_ctor(&app))
        return 84;
    gb_srand_from_hw();
    scene_manager_set_bank(&app.scenes, main_menu_scene_create(),
        MAIN_ROM_BANK);
    while (app.running) {
        input_poll(&app.input);
        scene_manager_update(&app.scenes, &app);
        audio_play_music(&app.audio);
        render_begin(&app.render, &app.scenes);
        scene_manager_render(&app.scenes, &app);
        render_end(&app.render, &app.scenes);
    }
    app_dtor(&app);
    return 0;
}
