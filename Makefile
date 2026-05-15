##
## EPITECH PROJECT, 2026
## Cartridge_mirror
## File description:
## Makefile
##

GBDK_HOME ?= /opt/gbdk
LCC ?= $(GBDK_HOME)/bin/lcc

ifeq ($(wildcard $(LCC)),)
LCC := $(shell command -v lcc 2>/dev/null)
endif

ifeq ($(strip $(LCC)),)
$(error Could not find GBDK lcc. Install GBDK-2020 or set GBDK_HOME/LCC)
endif

ROMS = Qix.gb Persona.gb Termina.gb

COMMON_SRC = \
	src/scenes/main_menu/main_menu_scene.c \
	src/scenes/main_menu/main_menu_logic.c \
	src/scenes/main_menu/main_menu_render.c \
	src/core/memory.c \
	src/core/render.c \
	src/core/input.c \
	src/core/scene_manager.c \
	src/core/audio.c \
	src/core/app.c \
	src/utils/gb_random.c \
	src/utils/config.c \
	src/utils/assets.c \
	src/main.c \
	src/games/game_registry.c

QIX_SRC = \
	src/scenes/qix_menu/qix_menu_scene.c \
	src/scenes/qix_menu/qix_menu_logic.c \
	src/scenes/qix_menu/qix_menu_render.c \
	src/games/qix/qix_game.c \
	src/games/qix/qix_board.c \
	src/games/qix/qix_save.c \
	src/games/qix/qix_music.c \
	src/games/qix/qix_render_assets.c \
	src/games/qix/qix_render_board.c \
	src/games/qix/qix_render_enemy.c \
	src/games/qix/qix_render_hud.c \
	src/games/qix/qix_render.c \
	src/games/qix/qix_enemy.c \
	src/games/qix/qix_logic.c

PERSONA_SRC = \
	src/scenes/persona_menu/persona_menu_scene.c \
	src/scenes/persona_menu/persona_menu_render.c \
	src/scenes/persona_menu/persona_menu_logic.c \
	src/games/persona/persona_assets.c \
	src/games/persona/persona_input.c \
	src/games/persona/persona_menu.c \
	src/games/persona/persona_game.c \
	src/games/persona/persona_rows.c \
	src/games/persona/persona_update.c \
	src/games/persona/persona_render.c \
	src/games/persona/persona_logic.c \
	src/games/persona/persona_sprite.c \
	src/games/persona/persona_combat.c

TERMINA_SRC = \
	src/scenes/termina_menu/termina_menu_scene.c \
	src/scenes/termina_menu/termina_menu_logic.c \
	src/scenes/termina_menu/termina_menu_render.c \
	src/scenes/termina_menu/termina_menu_data.c \
	src/games/termina/termina_logic.c \
	src/games/termina/termina_render.c \
	src/games/termina/termina_game.c

CFLAGS = -Iinclude -Iinclude/core -Iinclude/games -Iinclude/scenes -Iinclude/utils -I$(GBDK_HOME)/include
LDFLAGS = -Wm-yt0x1B -Wm-yo8 -Wm-ya1

all: $(ROMS)

Qix.gb: $(COMMON_SRC) $(QIX_SRC)
	$(LCC) $(CFLAGS) -DCARTRIDGE_QIX $(LDFLAGS) -o $@ $(COMMON_SRC) $(QIX_SRC)

Persona.gb: $(COMMON_SRC) $(PERSONA_SRC)
	$(LCC) $(CFLAGS) -DCARTRIDGE_PERSONA $(LDFLAGS) -o $@ $(COMMON_SRC) $(PERSONA_SRC)

Termina.gb: $(COMMON_SRC) $(TERMINA_SRC)
	$(LCC) $(CFLAGS) -DCARTRIDGE_TERMINA $(LDFLAGS) -o $@ $(COMMON_SRC) $(TERMINA_SRC)

clean:
	find src -name '*.o' -type f -delete
	rm -f *.lst
	rm -f *.map
	rm -f *.noi
	rm -f *.sym
	rm -f *.ihx

fclean: clean
	rm -f $(ROMS)
	rm -f Cartridge.gb

re: fclean all

doc:
	npx docsify-cli serve doc/docsify

doxygen:
	doxygen Doxyfile

.PHONY: all clean fclean re doc doxygen Qix.gb Persona.gb Termina.gb
