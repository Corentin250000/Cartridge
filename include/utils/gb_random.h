/*
** EPITECH PROJECT, 2026
** gb_random.h
** Simple random number generator for Game Boy
*/

#ifndef GB_RANDOM_H_
#define GB_RANDOM_H_

void gb_srand(unsigned int seed);
unsigned int gb_srand_from_hw(void);
unsigned int gb_rand(void);
unsigned int gb_rand_range(unsigned int min, unsigned int max);

#endif /* GB_RANDOM_H_ */
