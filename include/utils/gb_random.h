/*
** EPITECH PROJECT, 2026
** gb_random.h
** Simple random number generator for Game Boy
*/

/**
 * @file gb_random.h
 * @brief Shared pseudo-random number generator for Game Boy gameplay.
 */

#ifndef GB_RANDOM_H_
#define GB_RANDOM_H_

#include <gb/gb.h>

/** @brief Seed the shared pseudo-random number generator. */
void gb_srand(unsigned int seed);
/** @brief Seed the generator from hardware timing entropy. */
unsigned int gb_srand_from_hw(void);
/** @brief Return the next 16-bit pseudo-random value. */
uint16_t gb_rand(void);
/** @brief Return a pseudo-random value in an inclusive range. */
uint16_t gb_rand_range(uint16_t min, uint16_t max);

#endif /* GB_RANDOM_H_ */
