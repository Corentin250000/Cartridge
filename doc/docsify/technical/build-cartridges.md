# Build And Cartridge Layout

The project builds three separate Game Boy ROMs instead of one combined ROM:

```sh
make
```

Outputs:

- `Qix.gb`
- `Persona.gb`
- `Termina.gb`

## Why Split ROMs

The project uses MBC5 with external SRAM saves and does not use ROM/code
banking. A single combined ROM with all game code and assets can overflow the
fixed code area and corrupt the game at runtime. Splitting the games into
separate cartridges keeps each ROM small while preserving the full feature set.

The default cartridge header is `0x1B` (`MBC5 + RAM + BATTERY`). It can be
overridden for compatibility tests:

```sh
make CARTRIDGE_TYPE=3
```

## Source Groups

`Makefile` defines:

- `COMMON_SRC`: engine, main menu, core systems, shared utilities, and registry.
- `QIX_SRC`: Qix menu and game files.
- `PERSONA_SRC`: Persona menu and game files.
- `TERMINA_SRC`: Termina menu/combat files.

Each ROM is compiled with one cartridge define:

```text
CARTRIDGE_QIX
CARTRIDGE_PERSONA
CARTRIDGE_TERMINA
```

`src/games/game_registry.c` uses those defines so the menu only exposes the
game built into that cartridge.

## Runtime Flow

Each ROM still starts in the shared main menu. Because the registry is filtered
at compile time, the menu contains one game entry for that cartridge.

This keeps a consistent scene flow:

```text
main.c -> main_menu_scene -> selected game/menu scene
```

## Saves

Save offsets keep the original shared SRAM layout even though the ROMs are now
split. This allows old combined-cartridge saves to be reused when the emulator
loads the matching `.sav` file.

Emulators commonly name save files after the ROM. If an old save was named
`Cartridge.sav`, copy or rename it to the ROM save name you want to test, such
as `Termina.sav`.

## Build Targets

```sh
make Qix.gb
make Persona.gb
make Termina.gb
make fclean
```

`make fclean` removes all generated ROMs and the old `Cartridge.gb` name.
