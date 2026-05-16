# Absolute Onboarding: Create A New Game

This guide is the complete integration path for adding a new playable game to this project.
It explains both:
- the implementation steps
- why each step is required by the current runtime architecture

The examples use `Pong`, but the same process applies to any game.

## 1. Understand How The Project Runs A Game

Before creating files, align with the real runtime flow:

1. `src/main.c` creates `app_t`, then sets the first scene to `main_menu_scene_create()`.
2. Every frame:
- `input_poll(&app.input)`
- `scene_manager_update(&app.scenes, &app)`
- `audio_play_music(&app.audio)`
- `render_begin(...)`
- `scene_manager_render(&app.scenes, &app)`
- `render_end(...)`
3. `scene_manager` owns the active `scene_t` and calls:
- `scene->update(scene, app)`
- `scene->render(scene, app)`
- `scene->dtor(scene)` when leaving the scene
4. The main menu reads games from `game_registry` and transitions to the selected game scene when `A` is pressed.

The project builds one cartridge, `Cartridge.gb`. The registry is filtered by
compile-time defines, and every game must also be assigned to a ROM bank. The
main menu remains in bank 0; the selected game bank is loaded only while that
game's scene callbacks are running.

## 2. Choose Your Integration Pattern

This repository currently uses two valid patterns:

- **Pattern A (direct game scene)**
Main menu entry points directly to the playable scene factory.

- **Pattern B (launcher scene + game scene, Qix/Persona/Termina-style)**
Main menu entry points to a dedicated pre-menu or title scene that then enters
the game scene.

Use Pattern A unless you need an intermediate UI (Continue/New Game/Back, difficulty selection, etc.).

## 3. Create The Public Header

Create `include/games/pong_game.h`.

Minimum content:
- game identifier constant used everywhere (`#define PONG_GAME_NAME "Pong"`)
- state structs (`pong_state_t`, optional sprite/entity structs)
- scene factory declaration (`scene_t *pong_game_create(void);`)
- lifecycle declarations:
- `pong_game_ctor`
- `pong_game_dtor`
- `pong_game_update`
- `pong_game_render`

Use fixed-width integer types (`uint8_t`, `uint16_t`) for coordinates and save payload fields.

Minimal template:

```c
#ifndef PONG_GAME_H_
#define PONG_GAME_H_

#include <stdbool.h>
#include <stdint.h>
#include "scene.h"
#include "input.h"

#define PONG_GAME_NAME "Pong"

typedef struct pong_state_s {
    bool initialized;
    uint8_t player_x;
    uint8_t player_y;
} pong_state_t;

scene_t *pong_game_create(void);
void pong_game_ctor(pong_state_t *state);
void pong_game_dtor(pong_state_t *state);
void pong_game_update(pong_state_t *state, input_t *input);
void pong_game_render(pong_state_t *state);

#endif /* PONG_GAME_H_ */
```

## 4. Create Source Files

Create `src/games/pong/` and split responsibilities like existing games:

- `pong_game.c`  
Scene wrapper callbacks + static scene/state + `pong_game_create`.

- `pong_logic.c`  
Gameplay rules and input-driven state mutations.

- `pong_render.c`  
GBDK video setup in ctor, per-frame visual updates in render, cleanup in dtor.

Add the new source files to a dedicated source list in `Makefile`.

Current build groups:
- `BANK0_SRC` for shared engine code in fixed ROM bank 0.
- `BANK1_SRC` for Qix code placed in ROM bank 1.
- `BANK2_SRC` for Persona code placed in ROM bank 2.
- `BANK3_SRC` for Termina code placed in ROM bank 3.

For a fourth game, add a new bank source list, add its object list to
`OBJS`, define a new bank in `include/games/banks.h`, and add a
matching compile rule with `-Wf-bo4`.

Example:

```make
BANK4_SRC = \
    src/scenes/pong_menu/pong_menu_scene.c \
    src/scenes/pong_menu/pong_menu_logic.c \
    src/scenes/pong_menu/pong_menu_render.c \
    src/games/pong/pong_game.c \
    src/games/pong/pong_logic.c \
    src/games/pong/pong_render.c

BANK4_OBJ = $(BANK4_SRC:%.c=$(OBJ_DIR)/bank4/%.o)
OBJS = $(BANK0_OBJ) $(BANK1_OBJ) $(BANK2_OBJ) $(BANK3_OBJ) $(BANK4_OBJ)
```

Then add a `bank4` compile rule that uses `-Wf-bo4`.

## 5. Implement The Scene Wrapper (`pong_game.c`)

Follow the current `scene_t` contract from `include/scenes/scene.h`.

Rules:
- keep one static `pong_state_t` and one static `scene_t`
- call ctor once with `state->initialized` guard
- delegate to logic/render helpers
- keep dtor lightweight and deterministic

Reference skeleton:

```c
#include "pong_game.h"
#include "app.h"

static void pong_scene_update(scene_t *scene, app_t *app)
{
    pong_state_t *state = (pong_state_t *)scene->state;

    if (!app)
        return;
    if (!state->initialized)
        pong_game_ctor(state);
    pong_game_update(state, &app->input);
}

static void pong_scene_render(scene_t *scene, app_t *app)
{
    pong_state_t *state = (pong_state_t *)scene->state;

    (void)app;
    pong_game_render(state);
}

static void pong_scene_dtor(scene_t *scene)
{
    pong_state_t *state = (pong_state_t *)scene->state;

    pong_game_dtor(state);
}

scene_t *pong_game_create(void)
{
    static pong_state_t pong_state;
    static scene_t pong_scene = {
        PONG_GAME_NAME,
        &pong_state,
        pong_scene_update,
        pong_scene_render,
        pong_scene_dtor
    };

    return &pong_scene;
}
```

## 6. Implement Constructor, Render, Destructor (`pong_render.c`)

### Constructor responsibilities

`pong_game_ctor` should:
- initialize gameplay state and sprite metadata
- configure palettes (`BGP_REG`, `OBP0_REG`, `OBP1_REG`) as needed
- set up tiles/sprites (`set_bkg_data`, `set_bkg_tiles`, `set_sprite_data`, `set_sprite_tile`)
- perform heavy VRAM/display updates inside a safe sequence:
- `wait_vbl_done()`
- `DISPLAY_OFF`
- VRAM operations
- `DISPLAY_ON`

Set `state->initialized = true` only after state is valid.

### Per-frame render responsibilities

`pong_game_render` should:
- return immediately when `state == NULL` or `!state->initialized`
- only push dynamic visual changes each frame (sprite moves, visibility changes)
- avoid expensive full-screen resets every frame

### Destructor responsibilities

`pong_game_dtor` should:
- hide/reset game-owned visual state (at least sprites you used)
- set `state->initialized = false`

This is required because the same static state object is reused every time the scene is re-entered.

## 7. Implement Gameplay Logic (`pong_logic.c`)

Use `input_t` helpers from `include/core/input.h`:
- `input_pressed(input, KEY)` for one-frame actions
- `input_held(input, KEY)` for continuous movement

Typical pattern:
- mutate gameplay state only in `pong_game_update`
- clamp coordinates with constants (`PONG_MIN_X`, `PONG_MAX_X`, etc.)
- keep render side-effect free from gameplay decisions

If your game needs a “back to menu” action:
- set a state flag in update
- perform the scene transition from the scene wrapper (`pong_game.c`) where
  `app_t` is available
- if the target is the cartridge main menu, use
  `scene_manager_transition_to_bank(..., MAIN_ROM_BANK, ...)`

## 8. Assign A ROM Bank

Edit `include/games/banks.h`.

Add one constant for the new game:

```c
#define PONG_ROM_BANK ((uint8_t)4u)
```

The number must match the Makefile's `-Wf-boN` assignment. If the constant says
bank 4 but the Makefile puts the files into bank 5, the main menu will switch
to the wrong bank before calling the scene factory.

## 9. Register The Game In `game_registry`

Edit `src/games/game_registry.c`.

1. Add include:

```c
#include "pong_game.h"
#include "banks.h"
```

2. Add a cartridge-gated entry in `g_games`.

Current save offsets are allocated with compact payload capacities:
- Qix starts at `0`.
- Persona starts at `SLOT_SIZE(QIX_SIZE)`.
- Termina starts at `SLOT_SIZE(QIX_SIZE) + SLOT_SIZE(PERSONA_SIZE)`.

So the next safe offset is:

`SLOT_SIZE(QIX_SIZE) + SLOT_SIZE(PERSONA_SIZE) + SLOT_SIZE(TERMINA_SIZE)`

Wrap the new entry in the matching cartridge define and include the scene bank:

```c
#if defined(CARTRIDGE_PONG)
    {PONG_GAME_NAME, pong_game_create, PONG_ROM_BANK,
        SLOT_SIZE(QIX_SIZE) + SLOT_SIZE(PERSONA_SIZE) + SLOT_SIZE(TERMINA_SIZE),
        PONG_SIZE},
#endif
```

Main menu integration is automatic for the cartridge build because
`main_menu_scene` renders `game_registry_get()` entries. The main menu will
switch to `PONG_ROM_BANK` before calling `pong_game_create`.

## 10. Add The Build Define And Bank Rule

Edit `Makefile`.

Add the game define to `DEFINES`:

```make
DEFINES = -DCARTRIDGE_QIX -DCARTRIDGE_PERSONA \
    -DCARTRIDGE_TERMINA -DCARTRIDGE_PONG
```

Add the object list and compile rule:

```make
BANK4_OBJ = $(BANK4_SRC:%.c=$(OBJ_DIR)/bank4/%.o)

$(OBJ_DIR)/bank4/%.o: %.c
    mkdir -p $(dir $@)
    $(LCC) $(CFLAGS) $(DEFINES) -Wf-bo4 -c -o $@ $<
```

This is the compile-time side of memory banking. The runtime side is the
`PONG_ROM_BANK` value stored in the registry.

## 11. Handle Cross-Bank Transitions

Inside a game bank, normal scene transitions are fine:

```c
scene_manager_transition_to(&app->scenes, pong_game_create(), &app->audio);
```

Use that only when both scenes live in the same bank, for example Pong menu to
Pong game.

When returning to the cartridge main menu, explicitly transition to bank 0:

```c
#include "banks.h"
#include "main_menu_scene.h"

scene_manager_transition_to_bank(&app->scenes,
    main_menu_scene_create(), MAIN_ROM_BANK, &app->audio);
```

This is required because the Pong menu runs while Pong's bank is mapped, but
`main_menu_scene_create` lives in bank 0.

## 12. Add Save Support (Optional But Recommended)

If you persist data:

1. Define a compact payload struct in your game header:

```c
typedef struct pong_save_s {
    uint8_t best_score;
    uint8_t last_level;
} pong_save_t;
```

2. Save with `memory_save_data(PONG_GAME_NAME, &save, sizeof(save))`.
3. Load with `memory_load_data(...)` and check `out_size == sizeof(pong_save_t)`.
4. Use `memory_save_exists(PONG_GAME_NAME)` for continue menus.
5. Use `memory_clear_data(PONG_GAME_NAME)` only for explicit reset/new game actions.

Important constraints from `core/memory.c`:
- payload size must be `<= save_capacity` from registry
- each slot also consumes a 10-byte header (`SAVE_HEADER_SIZE`)
- slot must stay inside SRAM (`0x2000` bytes total)

## 13. Build And Validate

Build:

```sh
make
```

This builds `Cartridge.gb`.

Validation checklist:

1. Game appears in the main cartridge menu.
2. `A` on the menu transitions to your scene.
3. First entry calls ctor exactly once (`initialized` gate works).
4. Re-entering the game after leaving does not keep stale sprites/tiles.
5. Returning to the main menu does not crash, which confirms the transition
   uses `MAIN_ROM_BANK`.
6. `make` prints no `Write from one bank spans into the next` warnings.
7. If save is enabled:
- write succeeds
- load succeeds
- corrupted/absent save fails safely
- reset clears slot as expected

## 14. Full File Checklist

Mandatory (Pattern A):
- `include/games/pong_game.h`
- `include/games/banks.h` updated with `PONG_ROM_BANK`
- `src/games/pong/pong_game.c`
- `src/games/pong/pong_logic.c`
- `src/games/pong/pong_render.c`
- update `src/games/game_registry.c`
- update `Makefile` with the new bank source list, cartridge define, object
  list, and compile rule

Optional (Pattern B launcher):
- `include/scenes/pong_menu_scene.h`
- `src/scenes/pong_menu/pong_menu_scene.c`
- `src/scenes/pong_menu/pong_menu_logic.c`
- `src/scenes/pong_menu/pong_menu_render.c`
- register `pong_menu_scene_create` instead of `pong_game_create`

## 15. Common Failure Cases

- Game not visible in menu: missing registry entry, wrong cartridge define, or
  missing source list entry in `Makefile`.
- Black/garbled screen on entry: unsafe VRAM update sequence (`DISPLAY_OFF`/VBlank misuse).
- Scene re-entry broken: dtor does not reset `initialized` or visual state.
- Save always failing: `game_id` mismatch with registry `name`.
- Random save corruption: overlapping `save_offset`/`save_capacity` allocations.
- Crash after selecting the game: registry `scene_bank`, `banks.h`, and
  the Makefile bank source/object lists do not agree, or the scene factory was
  called before switching banks.
- Crash when returning to main menu: game code used `scene_manager_transition_to`
  instead of `scene_manager_transition_to_bank(..., MAIN_ROM_BANK, ...)`.
- Linker bank-span warning: the game bank is larger than 16 KiB; split code,
  move shared code to bank 0 only when it is truly shared, or assign large
  optional data/code to another bank.
