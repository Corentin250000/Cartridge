##
## EPITECH PROJECT, 2026
## Cartridge_mirror
## File description:
## Makefile
##

GBDK_HOME ?= /opt/gbdk
LCC       ?= $(GBDK_HOME)/bin/lcc

ifeq ($(wildcard $(LCC)),)
LCC := $(shell command -v lcc 2>/dev/null)
endif

ifeq ($(strip $(LCC)),)
$(error Could not find GBDK lcc. Install GBDK-2020 or set GBDK_HOME/LCC)
endif

NAME    = Cartridge.gb
OBJ_DIR = build/obj/cartridge

CFLAGS  = -Iinclude \
          -Iinclude/core \
          -Iinclude/games \
          -Iinclude/scenes \
          -Iinclude/utils \
          -I$(GBDK_HOME)/include

LDFLAGS = -Wm-yt0x1B -Wm-yo8 -Wm-ya1

DEFINES = -DCARTRIDGE_QIX \
          -DCARTRIDGE_PERSONA \
          -DCARTRIDGE_TERMINA

BANK0_SRC = \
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

BANK1_SRC = \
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

BANK2_SRC = \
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

BANK3_SRC = \
	src/scenes/termina_menu/termina_menu_scene.c \
	src/scenes/termina_menu/termina_menu_logic.c \
	src/scenes/termina_menu/termina_menu_render.c \
	src/scenes/termina_menu/termina_menu_data.c \
	src/games/termina/termina_logic.c \
	src/games/termina/termina_render.c \
	src/games/termina/termina_game.c

BANK0_OBJ = $(BANK0_SRC:%.c=$(OBJ_DIR)/bank0/%.o)
BANK1_OBJ = $(BANK1_SRC:%.c=$(OBJ_DIR)/bank1/%.o)
BANK2_OBJ = $(BANK2_SRC:%.c=$(OBJ_DIR)/bank2/%.o)
BANK3_OBJ = $(BANK3_SRC:%.c=$(OBJ_DIR)/bank3/%.o)

OBJS = $(BANK0_OBJ) $(BANK1_OBJ) $(BANK2_OBJ) $(BANK3_OBJ)

all: $(NAME)

$(NAME): $(OBJS)
	$(LCC) $(CFLAGS) $(LDFLAGS) -o $@ $^

$(OBJ_DIR)/bank0/%.o: %.c
	@mkdir -p $(dir $@)
	$(LCC) $(CFLAGS) $(DEFINES) -c -o $@ $<

$(OBJ_DIR)/bank1/%.o: %.c
	@mkdir -p $(dir $@)
	$(LCC) $(CFLAGS) $(DEFINES) -Wf-bo1 -c -o $@ $<

$(OBJ_DIR)/bank2/%.o: %.c
	@mkdir -p $(dir $@)
	$(LCC) $(CFLAGS) $(DEFINES) -Wf-bo2 -c -o $@ $<

$(OBJ_DIR)/bank3/%.o: %.c
	@mkdir -p $(dir $@)
	$(LCC) $(CFLAGS) $(DEFINES) -Wf-bo3 -c -o $@ $<

clean:
	$(RM) -r build
	$(RM) *.lst *.map *.noi *.sym *.ihx

fclean: clean
	$(RM) $(NAME)

re: fclean all

doc:
	npx docsify-cli serve doc/docsify

doxygen:
	doxygen Doxyfile

.PHONY: all clean fclean re doc doxygen
