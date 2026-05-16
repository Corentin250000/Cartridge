# Audio System

This page documents the audio wrapper, built-in track selection, one-shot
sound effects, and the simple music sequencer.

## Responsibilities

- Provide a minimal stateful interface for built-in music playback.
- Play one-shot sound effects with explicit register writes.
- Enforce a fixed step rate for music sequencing.

## Data Model

`audio_t` stores:
- `running`: whether the subsystem is active
- `current_music_table`: pointer to the active built-in register-frame table
- `current_music_bank`: ROM bank that contains the active music table
- `current_music_length`: frame count
- `current_music_idx`: current frame index
- `music_tick`: frame timer
- `music_step_frames`: step size (default `AUDIO_MUSIC_STEP_FRAMES`)

Constants:
- `MUSIC_MAX_LENGTH` = 50
- `AUDIO_REG_COUNT` = 5 (NR10..NR14)
- `AUDIO_MUSIC_STEP_FRAMES` = 12
- `SOUND_VOLUME` = 0x77

Public track IDs:
- `AUDIO_TRACK_NONE`
- `AUDIO_TRACK_MAIN_MENU`
- `AUDIO_TRACK_QIX_GAME`
- `AUDIO_TRACK_PERSONA_MENU`
- `AUDIO_TRACK_TERMINA_MENU`

Public SFX IDs are declared in `audio_sfx_t` and cover the built-in Persona and
Termina combat sounds.

## One-shot Sound Playback

`audio_play_sound(reg)` writes:
- `NR52_REG` (enable)
- `NR50_REG` (volume)
- `NR51_REG` (routing)
- `NR10..NR14` from `reg[0..4]`

The input is a 5-byte array. This is used both by the built-in SFX wrapper and
for each music frame.

`audio_play_sfx(sfx)` validates the enum value and plays the corresponding
ROM0 SFX row.

## Music Tables

A music table is an array of `AUDIO_REG_COUNT` entries:

```c
static const uint8_t music_table[][AUDIO_REG_COUNT] = {
    {0x00, 0x80, 0xF1, 0x48, 0x87},
    {0x00, 0x80, 0xF1, 0x38, 0x87}
};
```

Built-in music tables currently live in `src/core/audio.c` and are selected by
track ID:

```c
audio_set_music_track(&app->audio, AUDIO_TRACK_MAIN_MENU);
audio_set_music_track(&app->audio, AUDIO_TRACK_QIX_GAME);
```

`audio_set_music_track(audio, track)`:
- accepts `AUDIO_TRACK_NONE` to stop music
- maps known track IDs to ROM0 music tables
- rejects unknown track IDs
- leaves sequencing state unchanged when the requested table is already active
- resets the frame index and primes the tick when the track changes

## Sequencer Tick

`audio_play_music` is called once per frame and:

1. increments `music_tick`
2. if `music_tick < music_step_frames`, does nothing
3. otherwise resets tick
4. switches to `current_music_bank`
5. plays the current frame
6. restores the previous ROM bank and advances index

If the index reaches `current_music_length`, it loops to zero.

## Safe Defaults

- `music_step_frames` is clamped to 1 when zero.
- `audio_stop_music` clears table and resets indices without touching registers.
- `audio_set_music_track(AUDIO_TRACK_NONE)` is the public way to request no
  music.

## Usage Notes

- Call `audio_play_music` in the main loop, after `scene_manager_update`.
- Call `audio_set_music_track` from menus or games that want one of the built-in
  tracks.
- Keep built-in music tables small; each frame is a full register snapshot.
- For built-in short SFX, call `audio_play_sfx`; use `audio_play_sound` only
  when code has a literal five-register row to play immediately.
