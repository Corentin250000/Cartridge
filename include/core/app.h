/*
** EPITECH PROJECT, 2026
** app.h
** File description:
** Cartridge_mirror
*/

#ifndef APP_H_
#define APP_H_

#include <stdbool.h>
#include "input.h"
#include "render.h"
#include "audio.h"
#include "scene_manager.h"
#include "memory.h"

typedef struct app_s {
    bool running;
    input_t input;
    render_t render;
    audio_t audio;
    scene_manager_t scenes;
    memory_t memory;
} app_t;

bool app_ctor(app_t *app);
void app_dtor(app_t *app);
void app_quit(app_t *app);

#endif /* APP_H_ */
