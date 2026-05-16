/*
** EPITECH PROJECT, 2026
** audio.h
** File description:
** Cartridge_mirror
*/

/**
 * @file audio.h
 * @brief Small Game Boy sound effect and music sequencer API.
 */

#ifndef AUDIO_H_
#define AUDIO_H_

#include <stdbool.h>
#include <gb/gb.h>

/** @brief Maximum number of rows in a music register table. */
#define MUSIC_MAX_LENGTH ((uint8_t)50u)
/** @brief Number of hardware sound registers stored per sound row. */
#define AUDIO_REG_COUNT ((uint8_t)5u)
/** @brief Default frame delay between music table rows. */
#define AUDIO_MUSIC_STEP_FRAMES ((uint8_t)12u)

/** @brief Master volume value written to `NR50_REG`. */
#define SOUND_VOLUME ((uint8_t)0x77)

/** @brief Runtime state for the music sequencer. */
typedef struct audio_s {
    /** @brief True while the audio subsystem is initialized. */
    bool running;
    /** @brief Active music table, or `NULL` when no music is playing. */
    const uint8_t (*current_music_table)[AUDIO_REG_COUNT];
    /** @brief ROM bank containing the active music table. */
    uint8_t current_music_bank;
    /** @brief Number of rows in the active music table. */
    uint8_t current_music_length;
    /** @brief Current row in the active music table. */
    uint8_t current_music_idx;
    /** @brief Frame counter for music row advancement. */
    uint8_t music_tick;
    /** @brief Frames to wait between music rows. */
    uint8_t music_step_frames;
} audio_t;

/** @brief Initialize Game Boy audio registers and sequencer state. */
bool audio_ctor(audio_t *audio);
/** @brief Stop audio playback and shut down the audio subsystem. */
void audio_dtor(audio_t *audio);
/** @brief Select a music table for sequenced playback. */
bool audio_set_music(audio_t *audio,
    const uint8_t music_table[MUSIC_MAX_LENGTH][AUDIO_REG_COUNT],
    uint8_t music_length);
/** @brief Stop the currently selected music table. */
void audio_stop_music(audio_t *audio);
/** @brief Play a one-row sound effect immediately. */
void audio_play_sound(const uint8_t reg[AUDIO_REG_COUNT]);
/** @brief Advance the active music sequence when enough frames elapsed. */
void audio_play_music(audio_t *audio);

#endif /* AUDIO_H_ */
