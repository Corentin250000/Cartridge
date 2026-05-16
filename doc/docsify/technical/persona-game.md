# Persona Game

This page documents the Persona game implementation and how it integrates with the scene system.

## Overview

Persona is a turn-based battle prototype with a lightweight menu UI. The player fights a sequence of enemies, unlocks new personas, and receives item rewards between fights. Progress is persisted using the SRAM save helpers.

Key loop:
- Start a fight with `A` from the battle screen.
- Choose actions from the combat menu.
- Defeat all fights to reach the victory prompt.
- Press `A` to return to the Persona menu after the final win.

## Controls

### Persona Menu Scene

- `Up/Down`: move selection.
- `A`: confirm selection.
  - Continue: loads the saved data and enters the game.
  - New Game: clears save data and starts fresh.
  - Back: returns to the main menu.

### In Combat

- `Up/Down`: move menu cursor.
- `A`: confirm action.
- `B`: go back from submenus (persona/spell/item).

## Combat Flow

Actions:
- **ATK**: physical attack.
- **PERS**: switch the current persona (locked entries show as LOCKED).
- **SKILL**: cast a persona spell if enough SP is available.
- **ITEM**: consume a healing or SP restore item.
- **GUARD**: halves damage from the next enemy action.

Turns:
- The player acts first when a fight starts.
- After an action, the enemy performs a turn after a short delay.
- Damage is modified by elemental affinity:
  - Weakness doubles damage.
  - Resistance halves damage.
  - Guard halves damage again.

## Personas, Spells, Items

- Personas: Orpheus, JackFrost, PyroJack, Pixie, Succubus, Seraph.
- Spells: Agi (fire), Bufu (ice), Zio (electric), Garu (wind), Hama
  (light damage), Mudo (dark damage), Dia, Media.
- Items: Potion, SoulDrop, BigPotion, BigSoul.

## Save Data

The Persona game stores a compact save struct with:
- Current fight index.
- Player HP/SP and max values.
- Unlocked personas (bitfield).
- Equipped persona index.
- Item quantities.

Save data is written when a fight starts and after victory rewards are applied.
Loaded saves are sanitized before entering combat: fight index, unlocked
Persona bits, equipped Persona, HP/SP, and item counts are clamped to valid
gameplay ranges.

## Rendering Notes

- The battle arena uses a custom background tile map with pillar decorations.
- Sprites are metasprites built from the Persona sprite sheet and switch frames based on the action state.
- UI text uses the shared custom font renderer plus a row cache to minimize VRAM updates.

## Files

- `include/games/persona_game.h`
- `src/games/persona/persona_game.c`
- `src/games/persona/persona_logic.c`
- `src/games/persona/persona_input.c`
- `src/games/persona/persona_render.c`
- `src/games/persona/persona_rows.c`
- `src/games/persona/persona_sprite.c`
- `src/games/persona/persona_assets.c`
- `src/scenes/persona_menu/persona_menu_scene.c`
- `src/scenes/persona_menu/persona_menu_logic.c`
- `src/scenes/persona_menu/persona_menu_render.c`
