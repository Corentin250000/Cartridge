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

ROM = game_name.gb
SRC = src/main.c \
	src/core/app.c \
	src/core/audio.c \
	src/core/input.c \
	src/core/memory.c \
	src/core/render.c \
	src/core/scene_manager.c \
	src/scenes/main_menu_scene.c \
	src/games/qix/qix_game.c \
	src/games/qix/qix_logic.c \
	src/games/qix/qix_render.c \

CFLAGS = -Iinclude -Iinclude/core -Iinclude/games -Iinclude/scenes -Iinclude/utils -I$(GBDK_HOME)/include
LDFLAGS = -Wl-m -Wl-j

all: $(ROM)

$(ROM): $(SRC)
	$(LCC) $(CFLAGS) $(LDFLAGS) -o $(ROM) $(SRC)

clean:
	find src -name '*.o' -type f -delete
	rm -f *.lst
	rm -f *.map
	rm -f *.noi
	rm -f *.sym

fclean: clean
	rm -f $(ROM)

re: fclean all

doc:
	npx docsify-cli serve doc/docsify

.PHONY: all clean fclean re doc
