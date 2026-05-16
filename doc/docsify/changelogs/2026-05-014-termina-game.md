# 2026-05-14 - Termina game

## Added

- Split-cartridge build documentation for `Qix.gb`, `Persona.gb`, and `Termina.gb`.
- Build/cartridge architecture page.
- Termina game documentation.
- Combat feedback animation notes for Marco and Henry.

## Changed

- Updated save-system documentation for cartridge SRAM slots, ROM filenames, and
  original SRAM offsets.
- Reordered documentation navigation into Guides, Architecture, Systems, and Games.
- Updated Termina documentation after removing the unused `OPTIONS` entry and switching combat randomness to the shared random module.
- Documented the final combat actor rendering path: both Marco and Henry use
  hardware sprites in 8x16 mode, with idle and hit feedback applied through the
  same `move_sprite` offset path.
- Documented the current dodge/block/ultimate behavior:
  - `DODGE` opens a `HEAD`/`TAIL` coinflip and fully avoids the incoming move
    only on success.
  - `BLOCK` reduces incoming damage by `80%`.
  - Henry telegraphs `ULT INCOMING` before the rare ultimate.
- Added wave difficulty scaling documentation and implementation notes:
  - every five cleared waves, Henry gains `5` max HP
  - Henry also gains `5` base damage
  - the ultimate damage scales by the same `5` damage step
  - the scaling wave starts with a centered, longer notification showing the
    new base damage

## Fixed

- Corrected stale documentation that still referenced MBC5 SRAM helpers and a single combined ROM.
- Corrected stale Termina rendering notes that described Marco as a background
  tile actor and Henry as the only sprite actor.
