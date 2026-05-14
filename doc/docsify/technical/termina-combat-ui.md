# Termina Combat UI

## Goal

The Termina mini-game is a compact Game Boy combat prototype inspired by Fear
and Hunger 2 Termina. The current implementation focuses on a readable combat
screen, small state, and a rendering strategy that stays compatible with the
Game Boy sprite limit.

## Screen layout

### Termina menu

The Termina scene starts on a dedicated title menu before combat.

The menu uses the provided 160x144 background image converted to Game Boy
2bpp tiles. The tile set is deduplicated to stay under the available VRAM
budget while leaving space for the shared text font.

The menu displays:

- `TERMINA` in the top-right area
- `NEW GAME`
- `LEAVE`
- a three-entry leaderboard
- a three-letter player tag prompt

`NEW GAME` starts the combat and saves the selected tag. `LEAVE` returns to
the cartridge game menu. Pressing `B` enters tag editing; `LEFT` and `RIGHT`
select a character, and `UP` and `DOWN` cycle it from `A` to `Z`.

### Action screen

- Marco is displayed on the left side of the battle scene.
- Henry is displayed on the right side and slightly higher than Marco.
- Henry's HP is displayed directly under Henry.
- The action menu displays:
  - `ATTACK`
  - `BLOCK`
  - `DODGE`
  - `LEAVE`
- The main action screen intentionally does not display debug prompts, top-left
  enemy labels, or global player/enemy HP text.

### Target screen

Selecting `ATTACK` opens a target selection interface instead of applying
damage immediately.

The target screen displays:

- the selected target, currently `HENRY`
- Marco's name
- Marco's HP as `xxx/100`

Confirming the target attacks Henry. Pressing `B` returns to the action menu.

### Coinflip screen

Selecting `DODGE` opens a coinflip screen. During this screen, the normal
combat actions are hidden and only `HEAD` and `TAIL` can be selected.

Winning the coinflip displays a success message and fully dodges the next enemy
move. Losing the coinflip displays a failure message and takes the full damage
from that move.

`BLOCK` is separate from the coinflip and reduces incoming damage by `80%`.
Enemy attacks do not miss automatically.

Henry's ultimate attack is telegraphed one enemy turn before it lands. The
warning message is `ULT INCOMING`; the next unresolved enemy attack deals
exactly `50` damage unless the player wins the dodge coinflip and avoids that
incoming move. Its chance is controlled by `TERMINA_ULTIMATE_CHANCE`, currently
set to about `1/50`.

## Rendering strategy

Marco is rendered as background tiles. This keeps the player visible without
using hardware sprite slots.

Henry is rendered with hardware sprites. The enemy uses 32 sprites from a
32x64 asset split into 8x8 Game Boy tiles.

This split is important because the Game Boy can only display 40 hardware
sprites at once. Keeping Marco in the background leaves enough sprite budget
for Henry and future combat feedback.

The menu background, Marco tiles, Henry tiles, and text font are loaded as
separate video states. Entering combat reloads the combat tiles after the menu
so the two screens do not need to keep all graphics in VRAM at once.

The Termina menu video state is initialized in the scene constructor so scene
transitions capture the same palette as the normal in-game return path.

Scene transitions call the shared scene manager video clear. `NEW GAME`
transitions from the Termina menu to the combat scene through
`scene_manager_transition_to`, and combat `LEAVE` transitions back to the
Termina menu through the same path. The transition blanks the tile map, hides
sprites, and resets all tile slots before the next Termina video state loads
its own graphics.

Combat text is cached and only rewritten when the combat mode, cursor, HP, or
message changes. This avoids clearing and redrawing the lower UI every frame.

The active wave score is shown on the combat screen. Each defeated enemy adds
one wave to the current run, updates the leaderboard entry for the selected
tag when it improves the stored score, saves the Termina payload to SRAM, and
starts the next fight after the result message.

## Combat states

The combat loop uses small mode values:

- `TERMINA_MODE_MENU` for the dedicated Termina menu
- `TERMINA_MODE_ACTION` for the action menu
- `TERMINA_MODE_COINFLIP` for the dodge coinflip
- `TERMINA_MODE_TARGET` for target selection after `ATTACK`
- `TERMINA_MODE_RESULT` for short combat feedback
- `TERMINA_MODE_END` for loss and retry

The state stores HP, current mode, cursor position, result timer, and short
message pointers. The values are intentionally compact for Game Boy memory
constraints.

Termina persists a compact 15-byte payload: three leaderboard entries with a
three-character tag and one-byte wave score, plus the currently selected tag.

The ultimate warning uses a single `uint8_t` flag, `ultimate_pending`, instead
of a larger queued action structure.

Random combat outcomes use the shared `gb_random` module instead of a
Termina-local RNG.

## Controls

- On the Termina menu, `UP` and `DOWN` move between entries.
- On the Termina menu, `A` or `START` confirms the selected entry.
- On the Termina menu, `B` edits the current three-letter tag.
- While editing the tag, `LEFT` and `RIGHT` select a character.
- While editing the tag, `UP` and `DOWN` change the selected character.
- While editing the tag, `A`, `B`, or `START` accepts the tag.
- `UP` and `DOWN` move inside the action menu.
- `A` or `START` confirms the current action.
- `ATTACK` opens the target screen.
- `A` or `START` confirms Henry as the target.
- `DODGE` opens the coinflip screen.
- On the coinflip screen, `UP` and `DOWN` select `HEAD` or `TAIL`.
- On the coinflip screen, `A` or `START` confirms the selected side.
- `B` leaves the target screen.
- `LEAVE` returns from combat to the Termina title menu.
- `START` restarts after a loss.

## Files

- `include/games/termina_game.h`
- `include/games/termina_menu_data.h`
- `src/games/termina/termina_game.c`
- `src/games/termina/termina_logic.c`
- `src/games/termina/termina_menu_data.c`
- `src/games/termina/termina_render.c`
- `src/games/game_registry.c`
