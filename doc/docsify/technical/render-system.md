# Render System

This page documents the shared rendering helpers and how frame boundaries are
synchronized with VBlank.

## Responsibilities

- Provide a custom font stored in BG tiles.
- Expose `render_draw_text` for UI text.
- Apply scene transition palette fades at frame end.

## Custom Font Tiles

The custom font is a fixed tile set stored in ROM and loaded into BG VRAM
using `set_bkg_data`.

Tile indices:
- `CUSTOM_FONT_TILE_START` = 1
- Space = 1
- Arrow `>` = 2
- Percent `%` = 3
- Digits = 4..13
- Letters = 14..39
- `:`, `-`, `?`, `.`, `&` follow the letters

The helper `render_custom_font_tile_for_char()` maps ASCII to those tiles.
Unknown characters map to space.

## Frame Boundary

`render_end` is called once per frame and does:

1. `vsync()` to sync with VBlank
2. `render_apply_scene_transition()` to apply palette fades

This keeps palette changes synced to the VBlank window and prevents flicker.

`render_begin` is currently a no-op. It exists for symmetry and future use.

## Text Rendering

`render_draw_text(tile_x, tile_y, text)`:
- converts each character into a tile index
- writes one tile per character with `set_bkg_tiles`
- stops at `\0` or when the line hits tile column 20

This is safe for menus and HUDs that are BG-tile based.

`render_clear_text` clears up to `RENDER_CLEAR_ROW_MAX` tiles by writing spaces.

The render module also provides `render_typewriter_*` helpers for progressive
text reveal in menu/combat UI.

## Transition Palette Behavior

`render_apply_scene_transition()`:
- if phase is `HOLD_BLACK`, forces all palettes to white
- if phase is `FADE_TO_BLACK`, increments each color entry toward white
- if phase is `FADE_FROM_BLACK`, decrements from white to target palette

The fade algorithm clamps each 2-bit color channel to 3.

## Extending the Font

If you add tiles:
- update `CUSTOM_FONT_TILE_COUNT`
- extend `g_custom_font_tiles`
- update mapping in `render_custom_font_tile_for_char`

All tiles are 16 bytes (2bpp) and must follow GBDK expectations.
