/*
** EPITECH PROJECT, 2026
** gb_random.c
** Simple random number generator for Game Boy
*/

/**
 * @file gb_random.c
 * @brief Shared linear congruential pseudo-random number generator.
 */

#include <gb/gb.h>
#include "gb_random.h"

static uint16_t state = 1;

void gb_srand(unsigned int seed)
{
    if (seed == 0)
        seed = 1;
    state = (uint16_t)seed;
}

unsigned int gb_srand_from_hw(void)
{
    uint16_t seed;

    seed = DIV_REG;
    seed ^= ((uint16_t)TIMA_REG << 8);
    seed ^= ((uint16_t)LY_REG << 4);
    if (seed == 0)
        seed = 1;
    gb_srand(seed);
    return seed;
}

uint16_t gb_rand(void)
{
    state ^= state >> 7;
    state ^= state << 9;
    state ^= state >> 13;
    return state;
}

uint16_t gb_rand_range(uint16_t min, uint16_t max)
{
    if (max <= min)
        return min;
    return min + (gb_rand() % (max - min + 1));
}
