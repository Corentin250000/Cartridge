/*
** EPITECH PROJECT, 2026
** scene.h
** File description:
** Cartridge_mirror
*/

#ifndef SCENE_H_
#define SCENE_H_

#include <stdbool.h>

typedef struct app_s app_t;

typedef struct scene_s {
    const char *name;
    void *state;
    void (*update)(struct scene_s *scene, app_t *app);
    void (*render)(struct scene_s *scene, app_t *app);
    void (*dtor)(struct scene_s *scene);
} scene_t;

#endif /* SCENE_H_ */
