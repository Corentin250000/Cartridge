/*
** EPITECH PROJECT, 2026
** game.h
** File description:
** Cartridge_mirror
*/

#ifndef GAME_H_
#define GAME_H_

#include <stddef.h>
#include "scene.h"

typedef struct game_descriptor_s {
	const char *name;
	scene_t *(*create_scene)(void);
} game_descriptor_t;

size_t game_registry_count(void);
const game_descriptor_t *game_registry_get(size_t index);

#endif /* GAME_H_ */
