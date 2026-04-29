# Input System

This page details how input sampling works and how to use it safely in gameplay code.

## Overview

The input module wraps the GBDK `joypad()` call and exposes:
- one-shot events (pressed/released)
- continuous state (held)

It keeps the previous frame's key state so edge transitions can be detected.

## Data Layout

`input_t` is a 2-byte struct:
- `last_keys`: bitmask from previous frame
- `keys`: bitmask from current frame

The mask bits are the `J_*` constants from GBDK (`J_LEFT`, `J_A`, ...).

## Frame Timeline

The intended order inside the main loop is:

1. `input_poll(&app.input)`
2. `scene_manager_update(&app.scenes, &app)`

This guarantees every scene sees a stable input snapshot for the frame.

## Edge Detection

These helpers are `static inline` in the header and compile away:

- `input_pressed(input, key)`
- `input_released(input, key)`
- `input_held(input, key)`

The logic is pure bitmask math:
- pressed: bit set in `keys` but not in `last_keys`
- released: bit clear in `keys` but set in `last_keys`
- held: bit set in `keys`

## Initialization Rules

- `input_ctor` sets `last_keys = 0` and reads `keys = joypad()`
- `input_poll` must be called once per frame

If `input_poll` is skipped, edge helpers can fire multiple times because
`last_keys` will lag behind.

## Example Usage

```c
if (input_pressed(input, J_A)) {
    // one-shot action
}
if (input_held(input, J_LEFT)) {
    // continuous movement
}
```

## Notes

- `input_dtor` is currently a no-op. It exists for symmetry with other modules.
- This module does not debounce beyond the built-in GBDK behavior.
