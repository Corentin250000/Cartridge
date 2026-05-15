# Save System (SRAM)

This page documents the SRAM save format and the memory module used to read and
write persistent data.

## Hardware Constraints

- External SRAM lives at `$A000-$BFFF`.
- The project uses one 8 KB SRAM bank (`0x2000` bytes).
- ROMs are built as MBC5 + RAM + battery by default (`CARTRIDGE_TYPE=27`,
  header byte `0x1B`).
- The runtime stays on SRAM bank 0 and does not use RAM banking.

Constants:
- `SRAM_BASE` = `0xA000`
- `SRAM_SIZE` = `0x2000`

## Split-Cartridge Layout

The build produces three ROMs:

- `Qix.gb`
- `Persona.gb`
- `Termina.gb`

Each ROM contains only the selected game entry at compile time, but the save
offsets intentionally keep the original combined-cartridge SRAM layout:

```text
Qix     offset 0
Persona offset SLOT_SIZE(QIX_SIZE)
Termina offset SLOT_SIZE(QIX_SIZE) + SLOT_SIZE(PERSONA_SIZE)
```

This keeps old combined-cartridge `.sav` files compatible when they are copied
or renamed for the split ROM filenames.

Emulators usually bind save files to ROM filenames. For example, `Termina.gb`
normally loads `Termina.sav`, not `Cartridge.sav`.

## Per-Game Save Slots

Each game declares a fixed SRAM slice in `game_registry`:

```c
{PERSONA_GAME_NAME, persona_menu_scene_create,
    SLOT_SIZE(QIX_SIZE),
    PERSONA_SIZE},
```

The memory module validates that:
- `save_capacity > 0`
- `save_offset + SAVE_HEADER_SIZE + save_capacity <= SRAM_SIZE`

This prevents out-of-bounds saves. Offsets must still be kept non-overlapping
when new games are added.

Current payloads:

- Qix stores a three-entry leaderboard and the current three-letter tag.
- Persona stores progression, equipped Persona, resources, and inventory.
- Termina stores a three-entry wave leaderboard and the current three-letter
  tag. The wave score increases by one each time a Termina fight is won.

## Save Entry Layout

Each slot stores a header followed by the raw payload.

Header layout:

```text
| magic (4) | version (2) | size (2) | checksum (2) | payload (size bytes) |
```

Constants:
- `SAVE_MAGIC` = `0x53415645` (`SAVE`)
- `SAVE_VERSION` = `1`
- `SAVE_HEADER_SIZE` = `10`

## Checksum

The checksum is the 16-bit sum of all payload bytes:

```text
checksum = payload[0] + payload[1] + ... + payload[size - 1]
```

This detects empty data, partial writes, and simple corruption.

## Write Flow

`memory_save_data(game_id, data, size)`:

1. Looks up the game entry in the registry.
2. Validates size and slot bounds.
3. Computes the checksum.
4. Enables SRAM.
5. Writes header and payload at the primary registry slot.
6. Disables SRAM.

Writes always target the current registry slot. Compatibility fallback is read
only.

## Read Flow

`memory_load_data(game_id, out, max_size, out_size)`:

1. Looks up the game entry.
2. Enables SRAM.
3. Validates header, size, and checksum at the registry slot.
4. If that fails and the game offset is not zero, tries offset `0` as a
   compatibility fallback for temporary split-cartridge saves.
5. Copies payload into `out`.
6. Disables SRAM and updates `out_size`.

If validation fails, the function returns `false`.

## Additional Helpers

`memory_save_exists(game_id)`:

- Returns `true` only when a save entry has valid magic/version, size, and
  checksum.
- Uses the same primary-slot plus offset-0 fallback as `memory_load_data`.

`memory_clear_data(game_id)`:

- Zeroes the primary registry slot only.
- Does not erase fallback offset-0 compatibility data.

## SRAM Layout Example

```mermaid
flowchart LR
    subgraph SRAM["SRAM $A000-$BFFF (0x2000)"]
        A["Qix slot<br/>offset 0"]
        B["Persona slot<br/>offset SLOT_SIZE(QIX_SIZE)"]
        C["Termina slot<br/>offset SLOT_SIZE(QIX_SIZE) + SLOT_SIZE(PERSONA_SIZE)"]
        D["Free SRAM"]
    end
```

## Common Pitfalls

- Renaming a ROM without also renaming/copying the matching `.sav` file.
- Setting every split cartridge to offset `0`, which breaks compatibility with
  the original shared SRAM layout.
- Using a `save_offset`/`save_capacity` that overlaps another game.
- Forgetting to bump `SAVE_VERSION` when the payload layout changes.
