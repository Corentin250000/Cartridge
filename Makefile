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

ROM = Cartridge.gb
SRC = $(shell find src/ -name "*.c")

CFLAGS = -Iinclude -Iinclude/core -Iinclude/games -Iinclude/scenes -Iinclude/utils -I$(GBDK_HOME)/include
LDFLAGS = -Wl-m -Wl-j -Wm-yt0x1B -Wm-yo32 -Wm-ya1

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
