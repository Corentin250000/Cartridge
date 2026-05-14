/*
** EPITECH PROJECT, 2026
** gb_random.h
** Simple random number generator for Game Boy
*/

#ifndef GB_RANDOM_H_
#define GB_RANDOM_H_

#include <gb/gb.h>

void gb_srand(unsigned int seed);
unsigned int gb_srand_from_hw(void);
uint16_t gb_rand(void);
uint16_t gb_rand_range(uint16_t min, uint16_t max);

#endif /* GB_RANDOM_H_ */
