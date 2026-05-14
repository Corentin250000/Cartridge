/*
** EPITECH PROJECT, 2026
** game_registry.c
** File description:
** Cartridge_mirror
*/

#include "game.h"
#include "qix_game.h"
#include "qix_menu_scene.h"
#include "persona_menu_scene.h"
#include "persona_game.h"
#include <string.h>

static const game_descriptor_t g_games[] = {
    // [Name] [Scene Factory] [Save Offset] [Save Capacity]
    {QIX_GAME_NAME, qix_menu_scene_create, 0x0000u, 0x0400u},
    {PERSONA_GAME_NAME, persona_menu_scene_create, 0x0400u, 12u},
};

size_t game_registry_count(void)
{
    return sizeof(g_games) / sizeof(g_games[0]);
}

const game_descriptor_t *game_registry_get(size_t index)
{
    if (index >= game_registry_count())
        return NULL;
    return &g_games[index];
}

const game_descriptor_t *game_registry_find(const char *name)
{
    size_t index = 0;

    if (!name)
        return NULL;
    for (index = 0; index < game_registry_count(); index++) {
        if (strcmp(g_games[index].name, name) == 0)
            return &g_games[index];
    }
    return NULL;
}
