# Optimization Techniques Currently Used

This page lists optimization techniques that are already implemented in the current codebase.

## 1. Frame-Synchronized Main Loop

- The render pipeline waits for VBlank each frame with `wait_vbl_done()` in `render_end`.
- This keeps updates synchronized with hardware refresh and avoids uncontrolled CPU spinning.
- File: `src/core/render.c`

## 2. Input Edge Detection Without Extra Passes

- Input is sampled once per frame in `input_poll`.
- The previous and current key states (`last_keys`, `keys`) are cached to compute:
- `input_pressed` (rising edge)
- `input_released` (falling edge)
- `input_held` (level)
- These helpers are `static inline` in the header to reduce call overhead.
- Files: `src/core/input.c`, `include/core/input.h`

## 3. One-Time Scene Initialization Guards

- Scenes use an `initialized` flag and run setup once in the first `update`.
- Heavy setup (VRAM/tile/sprite init) is avoided on every frame.
- Files: `src/games/qix/qix_game.c`, `src/scenes/main_menu/main_menu_scene.c`

## 4. Compile-Time/ROM Data for Graphics and Audio

- Tile, map, font, transition sound, and music tables are declared `static const` (or static arrays) and reused.
- This avoids per-frame regeneration and keeps runtime work mostly to copies/config writes.
- Files:
- `src/core/render.c` (font tiles)
- `src/core/scene_manager.c` (transition SFX tables)
- `src/scenes/main_menu/main_menu_logic.c` (music table)
- `src/games/qix/qix_render.c` (tile data and map)

## 5. Rate-Limited Music Tick

- Music playback is throttled with frame counters (`music_tick`, `music_step_frames`).
- Sound registers are only written when the step threshold is reached.
- This reduces unnecessary per-frame register writes.
- Files: `src/core/audio.c`, `include/core/audio.h`

## 6. Redundant Audio Setup Elimination

- `audio_set_music_track` exits early if the selected built-in table and length
  are already active.
- This avoids resetting music cursor/timers every frame when menu code repeatedly sets the same track.
- File: `src/core/audio.c`

## 7. Integer-Only Palette Fade Logic

- Scene transitions compute fades using bitwise extraction/packing of 2-bit palette colors.
- No floating-point math is used; only compact integer operations.
- Files: `src/core/render.c`, `src/core/scene_manager.c`

## 8. Controlled VRAM/LCD Updates

- Scene switches clear display state in a controlled sequence:
- wait VBlank
- `DISPLAY_OFF`
- clear background/sprites/tile data
- `DISPLAY_ON`
- This reduces visual artifacts and keeps VRAM writes in a safe flow.
- File: `src/core/scene_manager.c`

## 9. Small Fixed-Width State

- Core state uses `uint8_t` counters/indices and bounded loops for many hot paths.
- This keeps memory usage tight and math aligned with the target platform.
- Files: `include/core/*.h`, `include/games/qix_game.h`, `src/core/*.c`

## 10. Static Scene/State Allocation (No Runtime Heap)

- Scenes are returned from `*_create()` via static `scene_t` and static state structs.
- No dynamic allocations are used for scene lifecycle in the current implementation.
- Files: `src/scenes/main_menu/main_menu_scene.c`, `src/games/qix/qix_game.c`

## 11. Build/Link Configuration for GB Target

- Build is centralized through `lcc` and explicit include/link flags in `Makefile`.
- Linker/memory layout flags are predefined once and reused for reproducible cartridge builds.
- File: `Makefile`
