/*
** EPITECH PROJECT, 2026
** audio.c
** File description:
** Cartridge_mirror
*/

/**
 * @file audio.c
 * @brief Game Boy audio register setup, sound effects, and simple sequencing.
 */

#include "audio.h"
#include "banks.h"

bool audio_ctor(audio_t *audio)
{
    if (!audio)
        return false;
    audio->running = true;
    audio->current_music_table = NULL;
    audio->current_music_bank = MAIN_ROM_BANK;
    audio->current_music_length = 0;
    audio->current_music_idx = 0;
    audio->music_tick = 0;
    audio->music_step_frames = AUDIO_MUSIC_STEP_FRAMES;
    return true;
}

void audio_dtor(audio_t *audio)
{
    if (!audio)
        return;
    audio->running = false;
    audio->current_music_table = NULL;
    audio->current_music_bank = MAIN_ROM_BANK;
    audio->current_music_length = 0;
    audio->current_music_idx = 0;
    audio->music_tick = 0;
    audio->music_step_frames = AUDIO_MUSIC_STEP_FRAMES;
}

bool audio_set_music(audio_t *audio,
    const uint8_t music_table[MUSIC_MAX_LENGTH][AUDIO_REG_COUNT],
    uint8_t music_length)
{
    uint8_t music_bank = CURRENT_BANK;

    if (!audio)
        return false;
    if (music_length > MUSIC_MAX_LENGTH)
        return false;
    if (music_length != 0 && !music_table)
        return false;
    if (audio->current_music_table == music_table
        && audio->current_music_bank == music_bank
        && audio->current_music_length == music_length)
        return true;
    audio->current_music_table = music_table;
    audio->current_music_bank = music_bank;
    audio->current_music_length = music_length;
    audio->current_music_idx = 0;
    if (audio->music_step_frames == 0)
        audio->music_step_frames = 1;
    audio->music_tick = (uint8_t)(audio->music_step_frames - 1u);
    return true;
}

void audio_stop_music(audio_t *audio)
{
    if (!audio)
        return;
    audio->current_music_table = NULL;
    audio->current_music_bank = MAIN_ROM_BANK;
    audio->current_music_length = 0;
    audio->current_music_idx = 0;
    audio->music_tick = 0;
}

void audio_play_sound(const uint8_t reg[AUDIO_REG_COUNT])
{
    if (!reg)
        return;
    NR52_REG = 0x80;
    NR50_REG = SOUND_VOLUME;
    NR51_REG = 0x11;
    NR10_REG = reg[0];
    NR11_REG = reg[1];
    NR12_REG = reg[2];
    NR13_REG = reg[3];
    NR14_REG = reg[4];
}

void audio_play_music(audio_t *audio)
{
    uint8_t saved_bank = CURRENT_BANK;

    if (audio == NULL || !audio->running)
        return;
    if (audio->current_music_table == NULL || audio->current_music_length == 0)
        return;
    if (audio->music_step_frames == 0)
        audio->music_step_frames = 1;
    audio->music_tick++;
    if (audio->music_tick < audio->music_step_frames)
        return;
    audio->music_tick = 0;
    if (audio->current_music_idx >= audio->current_music_length)
        audio->current_music_idx = 0;
    SWITCH_ROM(audio->current_music_bank);
    audio_play_sound(audio->current_music_table[audio->current_music_idx]);
    SWITCH_ROM(saved_bank);
    audio->current_music_idx++;
    if (audio->current_music_idx >= audio->current_music_length)
        audio->current_music_idx = 0;
}
