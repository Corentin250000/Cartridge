# Save System (SRAM)

This page documents the SRAM save format and the memory module used to read and
write persistent data.

## Hardware Constraints

- External SRAM lives at `$A000-$BFFF`.
- This is a single 8 KB bank (`0x2000` bytes).
- The current implementation requires MBC5 (`ENABLE_RAM_MBC5`).

Constants:
- `SRAM_BASE` = `0xA000`
- `SRAM_SIZE` = `0x2000`

## Per-Game Save Slots

Each game declares a fixed SRAM slice in `game_registry`:

```c
// [Name] [Scene Factory] [Save Offset] [Save Capacity]
{QIX_GAME_NAME, qix_game_create, 0x0000u, 0x0400u},
```

The memory module validates that:
- `save_capacity > 0`
- `save_offset + SAVE_HEADER_SIZE + save_capacity <= SRAM_SIZE`

This prevents overlapping or out-of-bounds saves.

## Save Entry Layout

Each slot stores a header followed by the raw payload.

Header layout (10 bytes):
- Magic (4 bytes)
- Version (2 bytes)
- Payload size (2 bytes)
- Checksum (2 bytes)

```text
| magic (4) | version (2) | size (2) | checksum (2) | payload (size bytes) |
```

Constants:
- `SAVE_MAGIC` = `0x53415645` ("SAVE")
- `SAVE_VERSION` = `1`
- `SAVE_HEADER_SIZE` = `10`

## Checksum

The checksum is the sum of all payload bytes (uint16 overflow wraps):

$$\text{checksum} = \sum_{i=0}^{size-1} \text{payload}[i]$$

This detects:
- empty/invalid data
- partial writes
- simple corruption

## Write Flow

`memory_save_data(game_id, data, size)`:

1. Lookup the game entry in the registry.
2. Validate size and bounds.
3. Compute checksum.
4. Enable SRAM and select bank 0.
5. Write header.
6. Copy payload.
7. Disable SRAM.

If any validation fails, the function returns `false` and performs no write.

## Read Flow

`memory_load_data(game_id, out, max_size, out_size)`:

1. Lookup the game entry.
2. Enable SRAM and read header.
3. Validate magic/version.
4. Validate size against capacity and `max_size`.
5. Copy payload into `out`.
6. Compute checksum and compare.
7. Disable SRAM and return success/failure.

If validation fails, `out` is not modified beyond what was already copied, and
`out_size` is not updated.

## Additional Helpers

`memory_save_exists(game_id)`:

- Returns `true` if the save slot contains a valid header (magic + version).
- Does not validate payload checksum or size beyond header fields.

`memory_clear_data(game_id)`:

- Zeroes the full slot (header + payload) for the given game.
- Uses the slot capacity from `game_registry` and always targets bank 0.

## SRAM Layout Example

```mermaid
flowchart LR
    subgraph SRAM[SRAM $A000-$BFFF (0x2000)]
        A[Qix slot
        offset 0x0000
        capacity 0x0400]
        B[Next game slot
        offset 0x0400
        capacity 0x0400]
        C[...]
    end
```

## Payload Example

```c
typedef struct qix_save_s {
    uint8_t x;
    uint8_t y;
} qix_save_t;

qix_save_t save = { player->x, player->y };
memory_save_data(QIX_GAME_NAME, &save, (uint16_t)sizeof(save));
```

## Common Pitfalls

- Using a `save_offset`/`save_capacity` that overlaps another game.
- Forgetting to bump `SAVE_VERSION` when the payload layout changes.
- Calling `memory_load_data` with `max_size` smaller than the payload.
