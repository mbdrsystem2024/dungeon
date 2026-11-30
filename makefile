CC = gcc
CFLAGS = -std=c11 -Wall -Wextra

SRC = main.c \
      render/render.c \
      dataclasses/dataclasses.c \
      input/input.c \
      validation/validation.c \
      menu/menu.c \
      dungeon/dungeon.c \
      save/save.c \
      combat/combat.c 

HEADERS = $(wildcard *.h */*.h)

game.exe: $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o game.exe