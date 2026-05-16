# Audio System

This page documents the audio wrapper and the simple music sequencer.

## Responsibilities

- Provide a minimal stateful interface for music playback.
- Play one-shot sound effects with explicit register writes.
- Enforce a fixed step rate for music sequencing.

## Data Model

`audio_t` stores:
- `current_music_table`: pointer to a table of register frames
- `current_music_bank`: ROM bank that contains the active music table
- `current_music_length`: frame count
- `current_music_idx`: current frame index
- `music_tick`: frame timer
- `music_step_frames`: step size (default `AUDIO_MUSIC_STEP_FRAMES`)

Constants:
- `MUSIC_MAX_LENGTH` = 50
- `AUDIO_REG_COUNT` = 5 (NR10..NR14)
- `SOUND_VOLUME` = 0x77

## One-shot Sound Playback

`audio_play_sound(reg)` writes:
- `NR52_REG` (enable)
- `NR50_REG` (volume)
- `NR51_REG` (routing)
- `NR10..NR14` from `reg[0..4]`

The input is a 5-byte array. This is used both for SFX and for each music frame.

## Music Tables

A music table is an array of `AUDIO_REG_COUNT` entries:

```c
static const uint8_t music_table[][AUDIO_REG_COUNT] = {
    {0x00, 0x80, 0xF1, 0x48, 0x87},
    {0x00, 0x80, 0xF1, 0x38, 0x87}
};
```

`audio_set_music(audio, music_table, length)`:
- rejects `length > MUSIC_MAX_LENGTH`
- accepts `length == 0` to clear music
- resets the frame index if the table changes
- captures `CURRENT_BANK` so banked game music can be read later from the main
  loop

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

## Usage Notes

- Call `audio_play_music` in the main loop, after `scene_manager_update`.
- Call `audio_set_music` from the scene/game bank that owns the table; the audio
  system stores that bank for future sequencer reads.
- Keep music tables small; each frame is a full register snapshot.
- For short SFX, call `audio_play_sound` directly.
