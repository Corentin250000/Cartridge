/*
** EPITECH PROJECT, 2026
** gb_random.c
** Simple random number generator for Game Boy
*/

#include <gb/gb.h>
#include "gb_random.h"

static unsigned int g_seed = 1;

void gb_srand(unsigned int seed)
{
    g_seed = seed;
}

unsigned int gb_srand_from_hw(void)
{
    unsigned int seed = ((unsigned int)DIV_REG << 8) | (unsigned int)TIMA_REG;
    if (seed == 0)
        seed = 1;
    gb_srand(seed);
    return seed;
}

unsigned int gb_rand(void)
{
    // Simple LCG: X_{n+1} = (aX_n + c) mod m
    g_seed = (g_seed * 1103515245 + 12345) & 0x7FFFFFFF;
    return (g_seed >> 8) & 0xFFFF;
}

unsigned int gb_rand_range(unsigned int min, unsigned int max)
{
    return min + (gb_rand() % (max - min + 1));
}
