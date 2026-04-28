# 2026-04-28 – Audio wrapper and music integration

## Overview

This PR introduces a simple audio wrapper for Game Boy sound and wires it into the main loop and scene transitions. It also adds a main menu music table to validate the new playback flow.

---

## Added

- `audio_t` wrapper with music table handling and sound playback helpers.
- Main loop music tick via `audio_play_music(&app.audio)`.
- Scene transition sounds for fade to/from black.
- Main menu music data and per-frame music selection.

## Changed

- `scene_manager_transition_to` now accepts an `audio_t *` to stop music during transitions.

## Fixed

- _No entries yet._
