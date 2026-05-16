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

/** @brief Length of the main menu music table. */
#define MAIN_MENU_MUSIC_LENGTH ((uint8_t)32u)
/** @brief Length of the Qix game music table. */
#define QIX_GAME_MUSIC_LENGTH ((uint8_t)48u)
/** @brief Length of the Persona menu music table. */
#define PERSONA_MENU_MUSIC_LENGTH ((uint8_t)50u)
/** @brief Length of the Termina menu music table. */
#define TERMINA_MENU_MUSIC_LENGTH ((uint8_t)50u)

/** @brief Maximum number of rows in a music register table. */
#define MUSIC_MAX_LENGTH ((uint8_t)50u)
/** @brief Number of hardware sound registers stored per sound row. */
#define AUDIO_REG_COUNT ((uint8_t)5u)
/** @brief Default frame delay between music table rows. */
#define AUDIO_MUSIC_STEP_FRAMES ((uint8_t)12u)

/** @brief Master volume value written to `NR50_REG`. */
#define SOUND_VOLUME ((uint8_t)0x77)

/** @brief Built-in music tracks stored in ROM bank 0. */
typedef enum {
    /** @brief Stop music playback. */
    AUDIO_TRACK_NONE = 0,
    /** @brief Cartridge selection menu music. */
    AUDIO_TRACK_MAIN_MENU,
    /** @brief Qix gameplay music. */
    AUDIO_TRACK_QIX_GAME,
    /** @brief Persona title menu music. */
    AUDIO_TRACK_PERSONA_MENU,
    /** @brief Termina title menu music. */
    AUDIO_TRACK_TERMINA_MENU
} audio_track_t;

/** @brief Built-in one-shot sound effects stored in ROM bank 0. */
typedef enum {
    /** @brief Persona neutral hit/action sound. */
    AUDIO_SFX_PERSONA_ATTACK = 0,
    /** @brief Persona weakness hit sound. */
    AUDIO_SFX_PERSONA_WEAK,
    /** @brief Persona item use sound. */
    AUDIO_SFX_PERSONA_ITEM,
    /** @brief Persona healing spell sound. */
    AUDIO_SFX_PERSONA_HEAL,
    /** @brief Termina attack wind-up sound. */
    AUDIO_SFX_TERMINA_ATTACK,
    /** @brief Termina enemy hit sound. */
    AUDIO_SFX_TERMINA_ENEMY_HIT,
    /** @brief Termina player hit sound. */
    AUDIO_SFX_TERMINA_PLAYER_HIT,
    /** @brief Termina block sound. */
    AUDIO_SFX_TERMINA_BLOCK,
    /** @brief Termina item sound. */
    AUDIO_SFX_TERMINA_ITEM,
    /** @brief Termina dodge sound. */
    AUDIO_SFX_TERMINA_DODGE,
    /** @brief Termina ultimate warning sound. */
    AUDIO_SFX_TERMINA_WARNING,
    /** @brief Number of built-in sound effects. */
    AUDIO_SFX_COUNT
} audio_sfx_t;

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
/** @brief Select one of the built-in ROM0 music tracks. */
bool audio_set_music_track(audio_t *audio, audio_track_t track);
/** @brief Stop the currently selected music table. */
void audio_stop_music(audio_t *audio);
/** @brief Play a one-row sound effect immediately. */
void audio_play_sound(const uint8_t reg[AUDIO_REG_COUNT]);
/** @brief Play a built-in one-shot sound effect. */
void audio_play_sfx(audio_sfx_t sfx);
/** @brief Advance the active music sequence when enough frames elapsed. */
void audio_play_music(audio_t *audio);

#endif /* AUDIO_H_ */
