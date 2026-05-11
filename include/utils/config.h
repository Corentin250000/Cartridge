/*
** EPITECH PROJECT, 2026
** config.h
** File description:
** Cartridge_mirror
*/

#ifndef CONFIG_H_
    #define CONFIG_H_

    #include <stdint.h>

char *uint8_to_str(uint8_t value, char buffer[4]);
char *uint16_to_str(uint16_t value, char buffer[6]);
uint8_t my_strlen(const char *str);

#endif /* CONFIG_H_ */
