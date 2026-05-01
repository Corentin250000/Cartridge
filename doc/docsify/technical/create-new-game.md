# How To Create A New Game

This guide describes the current integration path used by the project (same architecture as `Qix`).

## 1. Add the Public Game Header

Create a new header in `include/games/`, for example:
- `include/games/pong_game.h`

Define:
- game state struct (`pong_state_t`)
- optional sprite/entity structs
- create/update/render/dtor function prototypes
- `scene_t *pong_game_create(void);`

Use fixed-width integer types (`uint8_t`, etc.) for counters and coordinates.

## 2. Add the Game Source Folder and Files

Create:
- `src/games/pong/pong_game.c`
- `src/games/pong/pong_logic.c`
- `src/games/pong/pong_render.c`

Match the current split:
- `*_game.c`: scene wrapper callbacks + static scene/state + `*_create()`
- `*_logic.c`: gameplay update
- `*_render.c`: VRAM/sprite/tile setup and per-frame draw updates

## 3. Implement the Scene Wrapper (`*_game.c`)

Follow the existing pattern used by `qix_game_create`:
- keep a static `scene_t`
- keep a static state struct
- initialize once using `state->initialized` in update callback
- call logic/render/dtor helpers

Minimal skeleton:

```c
static void pong_scene_update(scene_t *scene, app_t *app)
{
    pong_state_t *state = (pong_state_t *)scene->state;

    if (!app)
        return;
    if (!state->initialized)
        pong_game_ctor(state);
    pong_game_update(state, &app->input);
}

scene_t *pong_game_create(void)
{
    static pong_state_t pong_state;
    static scene_t pong_scene = {
        "pong",
        &pong_state,
        pong_scene_update,
        pong_scene_render,
        pong_scene_dtor
    };

    return &pong_scene;
}
```

## 4. Implement Constructor/Destructor and Rendering (`*_render.c`)

In `pong_game_ctor`:
- initialize state fields/sprites
- configure palettes (`BGP_REG`, `OBP0_REG`, `OBP1_REG`) if needed
- perform VRAM setup (`set_bkg_data`, `set_bkg_tiles`, `set_sprite_data`, `set_sprite_tile`)
- wrap heavy display changes with `wait_vbl_done()` + `DISPLAY_OFF`/`DISPLAY_ON`

In `pong_game_render`:
- update only what changes per frame (usually sprite positions/visibility)

In `pong_game_dtor`:
- hide sprites or reset lightweight state

## 5. Implement Gameplay Update (`*_logic.c`)

Use the input helpers from `include/core/input.h`:
- `input_pressed` for one-shot actions
- `input_held` for continuous movement

Keep movement bounded with explicit limits (`MIN_X`, `MAX_X`, etc.), same as current `Qix`.

## 6. Register the New Game in the Menu Registry

Edit `src/games/game_registry.c`:

1. Add include:
```c
#include "pong_game.h"
```

2. Add descriptor entry in `g_games`:
```c
// [Name] [Scene Factory] [Save Offset] [Save Capacity]
{"Pong", pong_game_create, 0x0400u, 0x0400u},
```

The main menu automatically reads `game_registry_count()` and `game_registry_get()`, so new entries appear without menu logic changes.

Choose `save_offset` and `save_capacity` so that every game entry stays inside SRAM
($A000-$BFFF, size `0x2000`) and does not overlap other saves.

## 6.1 Add Save/Load Logic (Optional)

If the game needs persistence, store a compact struct and use the memory helpers:

```c
pong_save_t save = {0};
uint16_t out_size = 0;

memory_save_data("Pong", &save, (uint16_t)sizeof(save));
if (memory_load_data("Pong", &save, (uint16_t)sizeof(save), &out_size) &&
    out_size == sizeof(save)) {
    // apply loaded data
}

if (memory_save_exists("Pong")) {
    // show a "Continue" option in the menu
}
```

## 7. Build and Validate

Build:
```sh
make
```

Validate:
- Game appears in main menu list
- Scene transition works when pressing the gameboy's `A` button
- Game initializes once and renders correctly
- Returning/re-entering scene does not leave stale sprites/tiles

## 8. Recommended File Checklist

- `include/games/<name>_game.h`
- `src/games/<name>/<name>_game.c`
- `src/games/<name>/<name>_logic.c`
- `src/games/<name>/<name>_render.c`
- update `src/games/game_registry.c`
