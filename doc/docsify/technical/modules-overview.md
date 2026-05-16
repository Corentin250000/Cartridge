# Modules Overview

This page explains the current modules and how they interact in runtime.

## Runtime Flow (High Level)

Execution starts in `main.c` and runs:
- `app_ctor(&app)`
- `scene_manager_set_bank(..., main_menu_scene_create(), MAIN_ROM_BANK)`
- main loop:
- `input_poll(&app.input)`
- `scene_manager_update(&app.scenes, &app)`
- `audio_play_music(&app.audio)`
- `render_begin(&app.render, &app.scenes)`
- `scene_manager_render(&app.scenes, &app)`
- `render_end(&app.render, &app.scenes)`
- `app_dtor(&app)` on exit

Core file: `src/main.c`

The build emits one ROM, `Cartridge.gb`. The shared main menu stays in ROM bank
0, and each game/menu pair is compiled into its own switchable bank. The main
menu uses `game_registry` to find the selected game's scene factory and ROM
bank before transitioning.

## `app` Module

Purpose:
- Owns global runtime state and all subsystems.

Data:
- `running`
- `input`
- `render`
- `audio`
- `scenes`
- `memory`

API:
- `app_ctor`, `app_dtor`, `app_quit`

Files:
- `include/core/app.h`
- `src/core/app.c`

## `input` Module

Purpose:
- Poll joypad once per frame and expose edge/held helpers.

Data:
- `last_keys` (previous frame)
- `keys` (current frame)

API:
- `input_ctor`, `input_dtor`, `input_poll`
- inline helpers:
- `input_pressed`
- `input_released`
- `input_held`

Implementation details:
- Uses `joypad()` from GBDK.
- Edge detection is done by comparing current and previous bitmasks.

Files:
- `include/core/input.h`
- `src/core/input.c`

## `scene_manager` Module

Purpose:
- Own scene lifecycle and transitions.
- Route per-frame update/render to the active scene.

Data:
- `current_scene`, `pending_scene`
- `current_scene_bank`, `pending_scene_bank`
- transition phase/counters/steps
- source/target palettes for fade transitions

API:
- `scene_manager_ctor`, `scene_manager_dtor`
- `scene_manager_set`
- `scene_manager_set_bank`
- `scene_manager_transition_to`
- `scene_manager_transition_to_bank`
- `scene_manager_update`
- `scene_manager_render`

Implementation details:
- Transition phases:
- fade to black
- hold black
- fade from black
- done
- Scene switch occurs during black hold.
- Clears display and sprite/tile state during switch.
- Stops music when transition starts.
- Switches to `current_scene_bank` before scene update/render/dtor callbacks,
  then switches back to bank 0.
- Uses explicit `_bank` APIs when crossing between the main menu and a game
  bank.

Files:
- `include/core/scene_manager.h`
- `src/core/scene_manager.c`

## `render` Module

Purpose:
- Frame boundary synchronization and shared text rendering helpers.

Data:
- currently minimal (`render_t` with `running` flag)

API:
- `render_ctor`, `render_dtor`
- `render_begin`, `render_end`
- `render_reload_custom_font`
- `render_draw_text`

Implementation details:
- Loads a custom font tile set into background tile memory.
- Converts ASCII-like input to font tile indices.
- Waits for VBlank in `render_end`.
- Applies scene transition palette fades in `render_end`.

Files:
- `include/core/render.h`
- `src/core/render.c`

## `audio` Module

Purpose:
- Encapsulate sound register writes and simple music sequencing.

Data:
- current music table pointer
- current music bank
- current music length/index
- frame tick and step period

API:
- `audio_ctor`, `audio_dtor`
- `audio_set_music_track`
- `audio_stop_music`
- `audio_play_sound`
- `audio_play_sfx`
- `audio_play_music`

Implementation details:
- `audio_play_music` is called each frame by the main loop.
- Register writes are rate-limited by `music_step_frames`.
- `audio_set_music_track` selects built-in ROM0 music tables and avoids reset
  work if the same track table is already active.

Files:
- `include/core/audio.h`
- `src/core/audio.c`

## `memory` Module

Purpose:
- Provide SRAM save/load helpers for games.

Data:
- Save header constants (`SAVE_MAGIC`, `SAVE_VERSION`, `SAVE_HEADER_SIZE`).

API:
- `memory_ctor`, `memory_dtor`
- `memory_save_data`, `memory_load_data`
- `memory_clear_data`, `memory_save_exists`

Implementation details:
- Uses cartridge SRAM enable/disable helpers and stays on SRAM bank 0.
- Each game owns a fixed SRAM slice from `game_registry` (`save_offset`, `save_capacity`).
- Header validation + checksum prevents loading invalid or corrupted data.
- Writes header + payload to the primary registry slot, then disables SRAM.
- Clearing a save zeroes the entire slot, including header and payload.

Files:
- `include/core/memory.h`
- `src/core/memory.c`

## `scene` Interface Module

Purpose:
- Defines the generic scene contract used by scene manager.

Contract:
- `name`
- `state` pointer
- function pointers:
- `update`
- `render`
- `dtor`

Files:
- `include/scenes/scene.h`

## `main_menu` Scene Module

Purpose:
- Game selection UI and bootstrap point for playable scenes.

Behavior:
- Initializes background/font usage and menu state.
- Renders game list from game registry.
- Handles up/down selection and `A` to launch selected game through scene transition.
- Selects the main menu music track each frame (deduplicated by the audio
  module when the same table is already active).

Files:
- `include/scenes/main_menu_scene.h`
- `src/scenes/main_menu/main_menu_scene.c`
- `src/scenes/main_menu/main_menu_logic.c`
- `src/scenes/main_menu/main_menu_render.c`

## `game registry` Module

Purpose:
- Central list of available games shown in the main menu.
- Filters entries with `CARTRIDGE_QIX`, `CARTRIDGE_PERSONA`, and
  `CARTRIDGE_TERMINA`.
- Stores each game's entry scene bank so the main menu can switch before
  calling the scene factory.

Data:
- static array of
  `game_descriptor_t { name, create_scene, scene_bank, save_offset, save_capacity }`

API:
- `game_registry_count`
- `game_registry_get`
- `game_registry_find`

Files:
- `include/games/game.h`
- `src/games/game_registry.c`

## Game Modules (Example: `Qix`)

Pattern:
- `<game>_game.c`: scene wrapper + static state
- `<game>_logic.c`: update logic
- `<game>_render.c`: constructor/render/destructor graphics path

Example files:
- `include/games/qix_game.h`
- `src/games/qix/qix_game.c`
- `src/games/qix/qix_logic.c`
- `src/games/qix/qix_render.c`

## `utils` Modules

Purpose:
- Shared utility code used across games and systems.

Current state:
- `gb_random` provides the shared hardware-seeded PRNG used by games.
- `assets` provides shared blank/white tile data.
- `config` provides small numeric/string helpers such as `uint8_to_str`,
  `uint16_to_str`, and `my_strlen`.

Files:
- `include/utils/gb_random.h`, `src/utils/gb_random.c`
- `include/utils/assets.h`, `src/utils/assets.c`
- `include/utils/config.h`, `src/utils/config.c`
