/*
** EPITECH PROJECT, 2026
** app.h
** File description:
** Cartridge_mirror
*/

/**
 * @file app.h
 * @brief Top-level application state and lifecycle.
 */

#ifndef APP_H_
#define APP_H_

#include <stdbool.h>
#include "input.h"
#include "render.h"
#include "audio.h"
#include "scene_manager.h"
#include "memory.h"

/** @brief Shared state owned by the main loop. */
typedef struct app_s {
    /** @brief False when the main loop should terminate. */
    bool running;
    /** @brief Current and previous joypad state. */
    input_t input;
    /** @brief Rendering subsystem state. */
    render_t render;
    /** @brief Audio subsystem state. */
    audio_t audio;
    /** @brief Active scene and transition state. */
    scene_manager_t scenes;
    /** @brief SRAM persistence subsystem state. */
    memory_t memory;
} app_t;

/**
 * @brief Initialize every application subsystem.
 * @param app Application object to initialize.
 * @return `true` when all subsystems initialized successfully.
 */
bool app_ctor(app_t *app);

/**
 * @brief Destroy every application subsystem in reverse ownership order.
 * @param app Application object to destroy.
 */
void app_dtor(app_t *app);

/**
 * @brief Request termination of the main loop.
 * @param app Application object to stop.
 */
void app_quit(app_t *app);

#endif /* APP_H_ */
