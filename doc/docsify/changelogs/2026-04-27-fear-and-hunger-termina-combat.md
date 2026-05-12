# 2026-04-27 - Fear and Hunger 2 Termina combat prototype

## Overview

This changelog documents the first implementation pass for the Fear and Hunger
2 Termina inspired mini-game.

The work adds a dedicated combat scene for Game Boy using GBDK, with compact
state, sprite/tile based rendering, and a simple turn-based combat loop.

## Added

### Termina mini-game scene

- Added a new `Termina` game entry in the game registry.
- Added a dedicated scene lifecycle for the mini-game:
  - `termina_game_create`
  - `termina_game_ctor`
  - `termina_game_dtor`
  - `termina_game_update`
  - `termina_game_render`
- Integrated the scene with the existing menu and scene manager flow.

### Combat rendering

- Added a Game Boy friendly combat screen inspired by Fear and Hunger 2
  Termina.
- Converted Henry's 32x64 enemy sprite into 8x8 Game Boy tiles.
- Preserved the player character sprite and rendered it on the left side using
  background tiles.
- Rendered Henry on the right side using hardware sprites.
- Moved Henry higher on the screen so the enemy is visually separated from
  Marco.
- Added enemy HP directly under Henry.
- Added a cleaner action screen without debug prompts, top-left enemy labels,
  or global player/enemy HP text.
- Added a target selection screen opened from `ATTACK`, with:
  - Henry as the current target
  - Marco's name
  - Marco's HP displayed as `xxx/100`

### Termina menu

- Added a dedicated Termina title menu before the combat screen.
- Added the provided 160x144 menu background as compressed Game Boy tile data.
- Added menu entries:
  - `NEW GAME`
  - `OPTIONS`
  - `LEAVE`
- `NEW GAME` starts the Termina combat.
- `OPTIONS` is present but intentionally has no behavior yet.
- `LEAVE` returns to the global game menu from the Termina title menu.

### Combat loop

- Added a compact turn-based combat state.
- Added player actions:
  - `ATTACK`
  - `BLOCK`
  - `DODGE`
  - `LEAVE`
- `ATTACK` now opens the target selection interface.
- Confirming Henry in the target interface damages the enemy.
- `BLOCK` reduces incoming enemy damage by `80%`.
- `DODGE` opens a Fear and Hunger style coinflip with `HEAD` and `TAIL`.
- Winning the coinflip fully dodges the next enemy move.
- Losing the coinflip lets the enemy move hit for full damage.
- Henry has a rare ultimate attack that first warns the player with
  `ULT INCOMING`, then deals exactly `50` damage on the next enemy attack.
- Henry's ultimate chance is set to about `1/50`.
- Enemy attacks no longer miss by themselves; the player must use `BLOCK` or
  win the dodge coinflip to reduce or avoid damage.
- `LEAVE` returns to the Termina title menu during combat.
- Added win/loss state handling and `START` retry.

### Controls

- Added `START` validation support in the main menu so the game can be entered
  with the keyboard Enter key in SameBoy.
- Added `START` validation support inside combat actions.
- Added `B` support to leave the target selection screen and return to the
  action menu.

## Changed

- Simplified the initial combat design by removing targeted body-part attacks.
- Replaced body-part HP tracking with a single enemy HP value.
- Moved player HP from the main action screen to the target selection screen.
- Moved enemy HP from the main status text to the space under Henry.
- Replaced the old `GIVEUP` combat action with `LEAVE`.
- Added `TERMINA_MODE_COINFLIP` so the normal action menu is hidden while the
  player resolves a dodge coinflip.
- Cached combat text rendering so in-game text is only rewritten when the state
  changes, matching the Termina menu behavior and avoiding flicker.
- Kept data compact by using `uint8_t` state values and static tile data.

## Technical Notes

- The player character is rendered with background tiles to avoid exceeding the
  Game Boy hardware sprite limit.
- Henry is rendered with sprites so the enemy can remain visually separated
  from the background.
- The implementation avoids dynamic allocation and keeps the combat state small.
- The combat mode is split into action selection, target selection, result, and
  end states to keep input handling simple.
- The menu background is tile-deduplicated to fit in VRAM while keeping room
  for the shared text font.
- Henry's sprite tile indices are loaded after the text font and player tiles
  so combat text stays readable.

## Files

- `include/games/termina_game.h`
- `include/games/termina_menu_data.h`
- `src/games/termina/termina_game.c`
- `src/games/termina/termina_logic.c`
- `src/games/termina/termina_menu_data.c`
- `src/games/termina/termina_render.c`
- `src/games/game_registry.c`
- `src/scenes/main_menu/main_menu_logic.c`
