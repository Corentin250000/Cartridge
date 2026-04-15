##
## EPITECH PROJECT, 2026
## Cartridge_mirror
## File description:
## Makefile
##

GBDK_HOME = /opt/gbdk
LCC = $(GBDK_HOME)/bin/lcc

ROM = game_name.gb
SRC = src/main.c \

CFLAGS = -I$(GBDK_HOME)/include
LDFLAGS = -Wl-m -Wl-j

all: $(ROM)

$(ROM): $(SRC)
	$(LCC) $(CFLAGS) $(LDFLAGS) -o $(ROM)

clean:
	rm -f *.o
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
