# Build And Cartridge Layout

The project now builds one playable Game Boy cartridge:

```sh
make
```

Output:

- `Cartridge.gb`

`Cartridge.gb` contains the shared engine, the main cartridge menu, Qix,
Persona, and Termina. The individual game ROMs (`Qix.gb`, `Persona.gb`,
`Termina.gb`) are legacy outputs and are no longer produced by the normal build.

## Cartridge Type

The linker uses:

```make
LDFLAGS = -Wm-yt0x1B -Wm-yo8 -Wm-ya1
```

Meaning:

- `-Wm-yt0x1B`: MBC5 + RAM + BATTERY cartridge.
- `-Wm-yo8`: 8 ROM banks, so the ROM is padded to 128 KiB.
- `-Wm-ya1`: external RAM is enabled for saves.

MBC5 is required because the cartridge uses ROM banking. Bank 0 is always
mapped at `0x0000-0x3FFF`; one switchable bank is mapped at
`0x4000-0x7FFF`.

## Source Groups

`Makefile` keeps one explicit source group per ROM bank:

- `BANK0_SRC`: engine, main menu, core systems, shared utilities, and game
  registry. These files stay in fixed bank 0 and are compiled without
  `-Wf-boN`.
- `BANK1_SRC`: Qix menu and Qix game files. These files are compiled into bank
  1 with `-Wf-bo1`.
- `BANK2_SRC`: Persona menu and Persona game files. These files are compiled
  into bank 2.
- `BANK3_SRC`: Termina menu and Termina game files. These files are compiled
  into bank 3.

The final object list is:

```make
BANK0_OBJ = $(BANK0_SRC:%.c=$(OBJ_DIR)/bank0/%.o)
BANK1_OBJ = $(BANK1_SRC:%.c=$(OBJ_DIR)/bank1/%.o)
BANK2_OBJ = $(BANK2_SRC:%.c=$(OBJ_DIR)/bank2/%.o)
BANK3_OBJ = $(BANK3_SRC:%.c=$(OBJ_DIR)/bank3/%.o)
OBJS = $(BANK0_OBJ) $(BANK1_OBJ) $(BANK2_OBJ) $(BANK3_OBJ)
```

There is only one object tree for the real cartridge:

```text
build/obj/cartridge/
```

## Bank Assignment

The Makefile assigns banks with one compile rule per bank:

```make
$(OBJ_DIR)/bank0/%.o: %.c
    $(LCC) $(CFLAGS) $(DEFINES) -c -o $@ $<

$(OBJ_DIR)/bank1/%.o: %.c
    $(LCC) $(CFLAGS) $(DEFINES) -Wf-bo1 -c -o $@ $<

$(OBJ_DIR)/bank2/%.o: %.c
    $(LCC) $(CFLAGS) $(DEFINES) -Wf-bo2 -c -o $@ $<

$(OBJ_DIR)/bank3/%.o: %.c
    $(LCC) $(CFLAGS) $(DEFINES) -Wf-bo3 -c -o $@ $<
```

The bank numbers must match `include/games/banks.h`:

```c
#define MAIN_ROM_BANK    0u
#define QIX_ROM_BANK     1u
#define PERSONA_ROM_BANK 2u
#define TERMINA_ROM_BANK 3u
```

If a source file is added to the wrong `BANK*_SRC` list, it will be compiled
into the wrong bank. The scene manager may then call code while a different bank
is loaded.

## Runtime Flow

The cartridge starts in bank 0:

```text
main.c -> main_menu_scene_create() -> main menu update/render
```

When the user selects a game, the main menu reads the chosen
`game_descriptor_t` from `game_registry`:

```c
{PERSONA_GAME_NAME, persona_menu_scene_create, PERSONA_ROM_BANK, ...}
```

The main menu then calls the fixed-bank helper
`scene_manager_transition_to_factory_bank(...)`, which:

1. Saves the current ROM bank.
2. Switches to `selected_game->scene_bank`.
3. Calls the selected game's first scene factory.
4. Restores the previous bank.
5. Starts a scene transition and stores the target bank in the scene manager.

During gameplay, `scene_manager` switches to `current_scene_bank` before calling:

- `scene->update`
- `scene->render`
- `scene->dtor`

It switches back to `MAIN_ROM_BANK` afterwards. This keeps the shared frame loop
in bank 0 while only the selected game bank is mapped for game callbacks.

## Saves

Saves still use one shared external SRAM layout. The registry stores each
game's save offset and capacity:

```c
{GAME_NAME, scene_factory, scene_bank, save_offset, save_capacity}
```

ROM banking does not change SRAM banking in this project. The game code bank
controls which code is executable; save slots still live in the same external
RAM address space managed by `src/core/memory.c`.

## Build Targets

Normal build:

```sh
make
```

Clean object/intermediate files:

```sh
make clean
```

Remove generated ROMs, including old standalone ROM names:

```sh
make fclean
```

Rebuild from scratch:

```sh
make re
```

## Failure Modes

`Warning: Write from one bank spans into the next` means a banked section
overflowed its 16 KiB bank. The fix is not to ignore the warning: split source
files more aggressively, move unrelated code out of the overflowing bank, or
assign new games to new banks.

Crash immediately after selecting a game usually means the scene factory or a
scene callback was called while the wrong ROM bank was selected. Check:

- `include/games/banks.h`
- `game_registry.c` scene bank values
- `Makefile` `BANK*_SRC` and `BANK*_OBJ` lists
- calls to `scene_manager_transition_to_bank` when crossing from game code back
  to the main menu
