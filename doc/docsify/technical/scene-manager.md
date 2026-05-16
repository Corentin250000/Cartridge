# Scene Manager

This page documents the scene manager runtime flow, transition state machine,
and the low-level video/audio work performed during scene switches.

## Responsibilities

- Own the active `scene_t` and the pending target scene.
- Drive per-frame update/render calls for the active scene.
- Orchestrate palette fades and visual resets during transitions.

## Core State

`scene_manager_t` stores:
- `current_scene`, `pending_scene`
- `current_scene_bank`, `pending_scene_bank`
- transition phase and counters
- source and target palettes (`BGP_REG`, `OBP0_REG`, `OBP1_REG`)

Constants:
- `SCENE_TRANSITION_STEP_FRAMES` (10)
- `SCENE_TRANSITION_HOLD_FRAMES` (10)
- `SCENE_TRANSITION_MAX_STEP` (3)

## Transition Timeline

Transitions are a 3-phase state machine with a step counter:

```mermaid
stateDiagram-v2
    [*] --> Done
    Done --> FadeToBlack: transition_to()
    FadeToBlack --> HoldBlack: step == MAX
    HoldBlack --> FadeFromBlack: hold frames
    FadeFromBlack --> Done: step == 0
```

Phase behavior:
- **FadeToBlack**: increment `transition_step` every 10 frames and play a
  short sound for each step.
- **HoldBlack**: wait 10 frames at full black.
- **FadeFromBlack**: decrement step every 10 frames and play reverse steps.
- **Done**: regular scene update/render.

## What Happens at Full Black

When the fade hits full black:

1. Video state is cleared with `scene_manager_clear_video_state()`.
2. Custom font tiles are reloaded (`render_reload_custom_font`).
3. The pending scene becomes the active scene.
4. The manager runs one update tick on the new scene with input forced to zero.
5. The palette registers are captured as the fade target.

This is done to prevent transient inputs from affecting the new scene and to
capture scene-specific palette defaults.

## Video Reset Details

`scene_manager_clear_video_state()`:
- waits for VBlank
- turns LCD off
- hides background, window, and sprites
- resets `BGP_REG`, `OBP0_REG`, `OBP1_REG` to white
- clears all sprites by moving them offscreen
- loads an empty tile into BG and sprite memory
- writes a blank BG tile map

The LCD is turned back on after the black hold when the fade-from-black phase
begins.

This avoids tile/sprite leakage across scenes.

## Audio During Transitions

`scene_manager_transition_to` calls `audio_stop_music()`.
During fade steps, it plays a short sound table for each palette step
(see `g_fade_to_black_sounds` and `g_fade_from_black_sounds`).

## Update vs Render

- `scene_manager_update` drives transitions and scene updates.
- `scene_manager_render` calls the active scene render only when no transition
  is active.

During transitions, update logic is frozen while palettes fade.

## Constraints and Pitfalls

- `scene_manager_transition_to` returns false if a transition is already running.
- `scene_manager_set` performs an immediate switch without fades.
- If a scene does not set its palettes during the first update tick, the
  fade target will remain at the previous palette values.
