/*
** EPITECH PROJECT, 2026
** audio.h
** File description:
** Cartridge_mirror
*/

#ifndef AUDIO_H_
#define AUDIO_H_

#include <stdbool.h>

typedef struct audio_s {
    bool running;
} audio_t;

bool audio_ctor(audio_t *audio);
void audio_dtor(audio_t *audio);

#endif /* AUDIO_H_ */
