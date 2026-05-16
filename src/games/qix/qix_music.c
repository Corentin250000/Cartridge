/*
** EPITECH PROJECT, 2026
** qix_music.c
** File description:
** Qix music data and playback helper
*/

#include "qix_music.h"
#include "audio.h"

void qix_play_music_if_needed(app_t *app)
{
    if (!app)
        return;
    audio_set_music_track(&app->audio, AUDIO_TRACK_QIX_GAME);
}
