/*
** EPITECH PROJECT, 2026
** audio.h
** File description:
** Cartridge_mirror
*/

#ifndef AUDIO_H_
#define AUDIO_H_

#include <stdbool.h>
#include <gb/gb.h>

#define MUSIC_MAX_LENGTH ((uint8_t)50u)
#define AUDIO_REG_COUNT ((uint8_t)5u)
#define AUDIO_MUSIC_STEP_FRAMES ((uint8_t)12u)

#define SOUND_VOLUME ((uint8_t)0x77)

typedef struct audio_s {
    bool running;
    const uint8_t (*current_music_table)[AUDIO_REG_COUNT];
    uint8_t current_music_length;
    uint8_t current_music_idx;
    uint8_t music_tick;
    uint8_t music_step_frames;
} audio_t;

bool audio_ctor(audio_t *audio);
void audio_dtor(audio_t *audio);
bool audio_set_music(audio_t *audio,
    const uint8_t music_table[MUSIC_MAX_LENGTH][AUDIO_REG_COUNT],
    uint8_t music_length);
void audio_stop_music(audio_t *audio);
void audio_play_sound(const uint8_t reg[AUDIO_REG_COUNT]);
void audio_play_music(audio_t *audio);

#endif /* AUDIO_H_ */
