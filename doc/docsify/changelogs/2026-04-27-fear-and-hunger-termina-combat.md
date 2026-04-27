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
- Added battle UI text for:
  - enemy name
  - player HP
  - enemy HP
  - combat messages
  - action menu

### Combat loop

- Added a compact turn-based combat state.
- Added player actions:
  - `ATTACK`
  - `BLOCK`
  - `DODGE`
  - `GIVEUP`
- `ATTACK` now directly damages Henry.
- `BLOCK` reduces incoming enemy damage.
- `DODGE` gives a chance to avoid the enemy attack.
- `GIVEUP` ends the fight.
- Added win/loss state handling and `START` retry.

### Controls

- Added `START` validation support in the main menu so the game can be entered
  with the keyboard Enter key in SameBoy.
- Added `START` validation support inside combat actions.

## Changed

- Simplified the initial combat design by removing targeted body-part attacks.
- Replaced body-part HP tracking with a single enemy HP value.
- Updated battle status text from `BODY` to `ENEMY`.
- Kept data compact by using `uint8_t` state values and static tile data.

## Technical Notes

- The player character is rendered with background tiles to avoid exceeding the
  Game Boy hardware sprite limit.
- Henry is rendered with sprites so the enemy can remain visually separated
  from the background.
- The implementation avoids dynamic allocation and keeps the combat state small.

## Files

- `include/games/termina_game.h`
- `src/games/termina/termina_game.c`
- `src/games/termina/termina_logic.c`
- `src/games/termina/termina_render.c`
- `src/games/game_registry.c`
- `src/scenes/main_menu/main_menu_logic.c`
