# Memory Banking

This project uses Game Boy ROM banking so one cartridge can contain several
games without overflowing the fixed 16 KiB code area.

## Hardware Model

The Game Boy CPU can address cartridge ROM in two visible windows:

```text
0x0000-0x3FFF  Fixed ROM bank 0
0x4000-0x7FFF  Switchable ROM bank
```

Bank 0 is always visible. It must contain the entry point, the engine frame
loop, the cartridge main menu, shared systems, and the code that decides which
bank to load next.

Only one switchable ROM bank is visible at a time. Loading Qix's bank means
Persona and Termina code are not executable until another `SWITCH_ROM(...)`
call maps their bank.

## Current Bank Map

The project defines the runtime bank IDs in `include/games/banks.h`:

```c
#define MAIN_ROM_BANK    ((uint8_t)0u)
#define QIX_ROM_BANK     ((uint8_t)1u)
#define PERSONA_ROM_BANK ((uint8_t)2u)
#define TERMINA_ROM_BANK ((uint8_t)3u)
```

Current layout:

| Bank | Contents | Build placement |
| --- | --- | --- |
| 0 | `main.c`, main menu, scene manager, render, input, audio, memory, shared utils, registry | no `-Wf-bo` flag |
| 1 | Qix menu and Qix game | `-Wf-bo1` |
| 2 | Persona menu and Persona game | `-Wf-bo2` |
| 3 | Termina menu and Termina game | `-Wf-bo3` |
| 4-7 | currently unused capacity | add future games here |

The Makefile and `banks.h` must always agree. If `PONG_ROM_BANK` is defined as
4 but the Makefile compiles Pong with `-Wf-bo5`, selecting Pong will switch to
bank 4 and call code that was actually linked into bank 5.

## Compile-Time Placement

GBDK's `lcc` assigns a C file to a ROM bank with `-Wf-boN`.

The Makefile keeps explicit source and object lists for each bank:

```make
BANK0_SRC = shared engine and main menu files
BANK1_SRC = Qix menu and game files
BANK2_SRC = Persona menu and game files
BANK3_SRC = Termina menu and game files

BANK0_OBJ = $(BANK0_SRC:%.c=$(OBJ_DIR)/bank0/%.o)
BANK1_OBJ = $(BANK1_SRC:%.c=$(OBJ_DIR)/bank1/%.o)
BANK2_OBJ = $(BANK2_SRC:%.c=$(OBJ_DIR)/bank2/%.o)
BANK3_OBJ = $(BANK3_SRC:%.c=$(OBJ_DIR)/bank3/%.o)
OBJS = $(BANK0_OBJ) $(BANK1_OBJ) $(BANK2_OBJ) $(BANK3_OBJ)
```

Each bank has its own compile rule:

```make
bank0 objects -> no -Wf-bo flag
bank1 objects -> -Wf-bo1
bank2 objects -> -Wf-bo2
bank3 objects -> -Wf-bo3
```

Every object for the real ROM is compiled under:

```text
build/obj/cartridge/
```

The normal cartridge compile also defines all game feature flags:

```make
-DCARTRIDGE_QIX -DCARTRIDGE_PERSONA -DCARTRIDGE_TERMINA
```

Those defines control which registry entries are visible in the cartridge menu.
They do not select the runtime bank. Runtime bank selection comes from the
`scene_bank` field in `game_descriptor_t`.

## Runtime Ownership

`game_descriptor_t` stores the bank for the first scene of each game:

```c
typedef struct game_descriptor_s {
    const char *name;
    scene_t *(*create_scene)(void);
    uint8_t scene_bank;
    uint16_t save_offset;
    uint16_t save_capacity;
} game_descriptor_t;
```

`src/games/game_registry.c` binds game name, factory, bank, and save slot:

```c
{PERSONA_GAME_NAME, persona_menu_scene_create, PERSONA_ROM_BANK,
    SLOT_SIZE(QIX_SIZE), PERSONA_SIZE}
```

The registry is the source of truth used by:

- the main menu, to know which bank to switch to before creating the game scene
- the save system, to find the correct SRAM slot
- game integration documentation, to prevent drift between menu, bank, and save
  metadata

Persona's menu and battle scenes are both in bank 2, so transitions between
them use normal same-bank scene transitions.

## Scene Manager Bank Tracking

`scene_manager_t` stores two bank IDs:

```c
uint8_t current_scene_bank;
uint8_t pending_scene_bank;
```

`current_scene_bank` is the bank containing the active scene's callbacks.
`pending_scene_bank` is the bank containing the scene that will become active
after the fade-to-black phase.

The scene manager switches banks before callback execution:

```text
scene_manager_update:
    SWITCH_ROM(current_scene_bank)
    current_scene->update(...)
    SWITCH_ROM(MAIN_ROM_BANK)

scene_manager_render:
    SWITCH_ROM(current_scene_bank)
    current_scene->render(...)
    SWITCH_ROM(MAIN_ROM_BANK)

scene_manager_call_dtor:
    save CURRENT_BANK
    SWITCH_ROM(current_scene_bank)
    current_scene->dtor(...)
    restore saved bank
```

The frame loop remains in bank 0. Game callbacks run only while their game bank
is mapped.

## Music Tables And Banks

Built-in music tables currently live in ROM bank 0 inside `src/core/audio.c`.
Game and menu code selects them by enum with `audio_set_music_track`, and the
main loop advances the sequencer after `scene_manager_update` restores bank 0.

`audio_t` still records `current_music_bank`, and `audio_play_music`
temporarily switches to that bank before reading the next row. With the current
ROM0-only track API this value is `MAIN_ROM_BANK`, but the field keeps the
sequencer explicit about where its table is stored.

One-shot SFX are also stored in ROM0 and played through `audio_play_sfx`.
`audio_play_sound` remains available for immediate five-register rows.

## Transition Rules

There are two transition APIs:

```c
bool scene_manager_transition_to(scene_manager_t *manager,
    scene_t *new_scene, audio_t *audio);

bool scene_manager_transition_to_bank(scene_manager_t *manager,
    scene_t *new_scene, uint8_t scene_bank, audio_t *audio);
```

Use `scene_manager_transition_to` only when the source and target scenes are in
the same currently mapped bank.

Examples:

- Qix menu -> Qix game: same bank, use `scene_manager_transition_to`.
- Persona game -> Persona menu: same bank, use `scene_manager_transition_to`.
- Termina menu -> Termina game: same bank, use `scene_manager_transition_to`.

Use `scene_manager_transition_to_bank` when crossing banks.

Examples:

- Main menu -> selected game menu: switch to the selected game's bank, create
  the scene, pass `selected_game->scene_bank`.
- Qix menu -> main menu: create `main_menu_scene_create()` in bank 0 and pass
  `MAIN_ROM_BANK`.
- Persona menu -> main menu: pass `MAIN_ROM_BANK`.
- Termina menu -> main menu: pass `MAIN_ROM_BANK`.

Do not create a scene from another bank without switching to that bank first.
Scene factories are regular near functions; the correct bank must already be
mapped before the function pointer is called.

## Why The Previous Warnings Were Dangerous

Warnings such as:

```text
Warning: Write from one bank spans into the next. 0x7ff5 -> 0x8014 (bank 1 -> 2)
Warning: Write from one bank spans into the next. 0xbff0 -> 0xc00f (bank 2 -> 3)
```

mean one section did not fit inside its 16 KiB bank and crossed the boundary
into the next bank. On hardware, bank windows are not a flat continuous memory
range. A function or data table spanning that boundary can be called or read
with the wrong ROM bank visible, causing corrupted code execution and crashes.

The correct fix is to control placement:

1. Compile each game into its own bank with `-Wf-boN`.
2. Keep common runtime code in bank 0.
3. Switch banks before calling banked scene factories/callbacks.
4. Split large game files if a single bank overflows.

## Adding A New Game Bank

To add another game, for example Pong:

1. Add a bank constant:

```c
#define PONG_ROM_BANK ((uint8_t)4u)
```

2. Add the source group:

```make
BANK4_SRC = \
    src/scenes/pong_menu/pong_menu_scene.c \
    src/scenes/pong_menu/pong_menu_logic.c \
    src/scenes/pong_menu/pong_menu_render.c \
    src/games/pong/pong_game.c \
    src/games/pong/pong_logic.c \
    src/games/pong/pong_render.c
```

3. Include it in the cartridge:

```make
BANK4_OBJ = $(BANK4_SRC:%.c=$(OBJ_DIR)/bank4/%.o)
OBJS = $(BANK0_OBJ) $(BANK1_OBJ) $(BANK2_OBJ) $(BANK3_OBJ) $(BANK4_OBJ)
```

4. Add the bank compile rule:

```make
$(OBJ_DIR)/bank4/%.o: %.c
    mkdir -p $(dir $@)
    $(LCC) $(CFLAGS) $(DEFINES) -Wf-bo4 -c -o $@ $<
```

5. Add the cartridge define:

```make
DEFINES = ... -DCARTRIDGE_PONG
```

6. Register the game:

```c
#if defined(CARTRIDGE_PONG)
    {PONG_GAME_NAME, pong_menu_scene_create, PONG_ROM_BANK,
        SLOT_SIZE(QIX_SIZE) + SLOT_SIZE(PERSONA_SIZE) + SLOT_SIZE(TERMINA_SIZE),
        PONG_SIZE},
#endif
```

7. Any transition from Pong back to the main menu must call
   `scene_manager_transition_to_bank(..., MAIN_ROM_BANK, ...)`.

## Rules That Prevent Banking Bugs

- Keep the frame loop, registry, and shared systems in bank 0.
- Keep each game menu in the same bank as its game.
- Use the explicit `_bank` scene manager API for cross-bank transitions.
- Use the default scene transition API only within the same bank.
- Never assume another game's code is callable while a different game bank is
  loaded.
- Treat bank-span warnings as fatal.
- Keep bank constants, Makefile bank flags, and registry entries synchronized.
- If a bank approaches 16 KiB, split optional features, large tables, or assets
  into another bank before adding more gameplay code.
