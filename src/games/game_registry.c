/*
** EPITECH PROJECT, 2026
** game_registry.c
** File description:
** Cartridge_mirror
*/

/**
 * @file game_registry.c
 * @brief Compile-time filtered registry for split cartridge builds.
 */

#include "game.h"
#include "qix_game.h"
#include "termina_game.h"
#include "termina_menu_scene.h"
#include "qix_menu_scene.h"
#include "persona_menu_scene.h"
#include "persona_game.h"
#include "core/memory.h"
#include "banks.h"

static const game_descriptor_t g_games[] = {
#if defined(CARTRIDGE_QIX)
    {QIX_GAME_NAME, qix_menu_scene_create,
        QIX_ROM_BANK,
        0u,
        QIX_SIZE},
#endif
#if defined(CARTRIDGE_PERSONA)
    {PERSONA_GAME_NAME, persona_menu_scene_create,
        PERSONA_ROM_BANK,
        SLOT_SIZE(QIX_SIZE),
        PERSONA_SIZE},
#endif
#if defined(CARTRIDGE_TERMINA)
    {TERMINA_GAME_NAME, termina_menu_scene_create,
        TERMINA_ROM_BANK,
        SLOT_SIZE(QIX_SIZE) + SLOT_SIZE(PERSONA_SIZE),
        TERMINA_SIZE},
#endif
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
