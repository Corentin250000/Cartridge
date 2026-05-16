/*
** EPITECH PROJECT, 2026
** config.c
** File description:
** Cartridge_mirror
*/

#include "utils/config.h"

char *uint8_to_str(uint8_t value, char buffer[4])
{
	unsigned int val = (unsigned int)value;
	char rev[4];
	int idx = 0;

	if (val == 0) {
		buffer[0] = '0';
		buffer[1] = '\0';
		return buffer;
	}
	while (val > 0 && idx < (int)(sizeof(rev) - 1)) {
		rev[idx++] = (char)('0' + (val % 10u));
		val /= 10u;
	}
	for (int i = 0; i < idx; ++i)
		buffer[i] = rev[idx - 1 - i];
	buffer[idx] = '\0';
	return buffer;
}

char *uint16_to_str(uint16_t value, char buffer[6])
{
	unsigned int val = (unsigned int)value;
	char rev[6];
	int idx = 0;

	if (val == 0) {
		buffer[0] = '0';
		buffer[1] = '\0';
		return buffer;
	}
	while (val > 0 && idx < (int)(sizeof(rev) - 1)) {
		rev[idx++] = (char)('0' + (val % 10u));
		val /= 10u;
	}
	for (int i = 0; i < idx; ++i)
		buffer[i] = rev[idx - 1 - i];
	buffer[idx] = '\0';
	return buffer;
}

uint8_t my_strlen(const char *str)
{
    uint8_t i = 0;

    for (; str[i] != '\0'; ++i);
    return i;
}
