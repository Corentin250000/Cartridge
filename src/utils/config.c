/*
** EPITECH PROJECT, 2026
** config.c
** File description:
** Cartridge_mirror
*/

#include "utils/config.h"

char *uint8_to_str(uint8_t value, char buffer[4])
{
	uint8_t remainder = value;
	uint8_t hundreds = 0;
	uint8_t tens = 0;
	uint8_t ones = 0;

	for (; remainder >= 100; remainder -= 100)
		hundreds++;
	for (; remainder >= 10; remainder -= 10)
		tens++;
	ones = remainder;
	if (hundreds > 0) {
		buffer[0] = (char) ('0' + hundreds);
		buffer[1] = (char) ('0' + tens);
		buffer[2] = (char) ('0' + ones);
		buffer[3] = '\0';
		return buffer;
	}
	if (tens > 0) {
		buffer[0] = (char) ('0' + tens);
		buffer[1] = (char) ('0' + ones);
		buffer[2] = '\0';
		return buffer;
	}
	buffer[0] = (char) ('0' + ones);
	buffer[1] = '\0';
	return buffer;
}

uint8_t my_strlen(const char *str)
{
    uint8_t i = 0;

    for (; str[i] != '\0'; ++i);
    return i;
}
