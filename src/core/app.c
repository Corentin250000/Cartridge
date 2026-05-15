/*
** EPITECH PROJECT, 2026
** app.c
** File description:
** Cartridge_mirror
*/

/**
 * @file app.c
 * @brief Application lifecycle orchestration.
 */

#include "core/app.h"

bool app_ctor(app_t *app)
{
    if (!app)
        return false;
    app->running = true;
    if (!memory_ctor(&app->memory))
        return false;
    if (!input_ctor(&app->input))
        return false;
    if (!render_ctor(&app->render))
        return false;
    if (!audio_ctor(&app->audio))
        return false;
    if (!scene_manager_ctor(&app->scenes))
        return false;
    return true;
}

void app_dtor(app_t *app)
{
    if (!app)
        return;
    scene_manager_dtor(&app->scenes);
    audio_dtor(&app->audio);
    render_dtor(&app->render);
    input_dtor(&app->input);
    memory_dtor(&app->memory);
}

void app_quit(app_t *app)
{
    if (app)
        app->running = false;
}
