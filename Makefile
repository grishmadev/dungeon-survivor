CC := gcc
CFLAGS := -std=c17 -Wall -Wextra -Werror -Iinclude
SDL_ARGS := $(shell sdl2-config --cflags --libs)
TARGET := ./build/dungeon-survivor
OBJS := src/main.o src/game.o src/controls.c

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS) | build
	$(CC) $(CFLAGS) $(SDL_ARGS) -o $@ $(OBJS)

src/%.o: src/%.c include/%.h
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

run: $(TARGET)
	./$(TARGET)

clean:
	rm -rf ./build
