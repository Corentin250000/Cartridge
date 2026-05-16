# 2026-05-16 - All audio in global module

## Added

- `audio_track_t` and `audio_sfx_t` enums in `audio.h` for built-in music
  tracks and sound effects.

## Changed

- Games now select music and sound effects through the audio module enums
  instead of owning separate audio tables locally.

## Fixed
