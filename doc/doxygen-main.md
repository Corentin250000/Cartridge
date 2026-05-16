# Cartridge Mirror Code Reference

This Doxygen site is generated from the C source and headers in `src/` and
`include/`.

## Build

```sh
make doxygen
```

Generated HTML is written to:

```text
doc/doxygen/html/index.html
```

## Scope

The configuration extracts all symbols, including static functions, so the code
reference can be used for review and merge validation even when functions do not
yet have hand-written Doxygen comments.

## Architecture Entry Points

- `src/main.c`: application entry point and main loop.
- `include/core/app.h`: shared runtime state.
- `include/scenes/scene.h`: scene interface contract.
- `src/core/scene_manager.c`: scene lifecycle and transitions.
- `src/games/game_registry.c`: cartridge-filtered game registry and SRAM slot
  metadata.
- `src/core/memory.c`: cartridge SRAM save/load helpers.

## Game Modules

- Qix: `include/games/qix_game.h`, `src/games/qix/`,
  `src/scenes/qix_menu/`.
- Persona: `include/games/persona_game.h`, `src/games/persona/`,
  `src/scenes/persona_menu/`.
- Termina: `include/games/termina_game.h`, `src/games/termina/`.

## Diagrams

Graphviz-backed diagrams are enabled for:

- structs and relationships
- include dependencies
- caller/callee relationships
- directory relationships

If diagrams are missing, verify that `dot` from Graphviz is installed and
available in `PATH`.
