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
      combat/combat.c \
      enemies/enimies.c \
      treasures/treasures.c \
      hero/hero.c

HEADERS = $(wildcard *.h */*.h)

game.exe: $(SRC) $(HEADERS)
	$(CC) $(CFLAGS) $(SRC) -o game.exe
