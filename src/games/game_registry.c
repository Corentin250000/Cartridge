/*
** EPITECH PROJECT, 2026
** game_registry.c
** File description:
** Cartridge_mirror
*/

#include "game.h"
#include "qix_game.h"
#include "termina_game.h"

static const game_descriptor_t g_games[] = {
    {"Termina", termina_game_create},
    {"Qix", qix_game_create},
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
