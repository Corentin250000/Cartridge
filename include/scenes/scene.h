/*
** EPITECH PROJECT, 2026
** scene.h
** File description:
** Cartridge_mirror
*/

/**
 * @file scene.h
 * @brief Generic scene interface used by the scene manager.
 */

#ifndef SCENE_H_
#define SCENE_H_

#include <stdbool.h>

typedef struct app_s app_t;

/** @brief Runtime scene object with callbacks and owned state. */
typedef struct scene_s {
    /** @brief Human-readable scene name, mainly for diagnostics/docs. */
    const char *name;
    /** @brief Scene-specific state block owned by the scene. */
    void *state;
    /** @brief Per-frame update callback. */
    void (*update)(struct scene_s *scene, app_t *app);
    /** @brief Per-frame render callback. */
    void (*render)(struct scene_s *scene, app_t *app);
    /** @brief Destructor callback releasing state and scene memory. */
    void (*dtor)(struct scene_s *scene);
} scene_t;

#endif /* SCENE_H_ */
