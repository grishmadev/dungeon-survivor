CC := gcc
CFLAGS := -lm -std=c17 -Wall -Wextra -Werror -Iinclude $(shell sdl2-config --cflags) $(shell pkg-config --cflags SDL2_ttf SDL2_image)
LDLIBS := $(shell sdl2-config --libs) $(shell pkg-config --libs SDL2_ttf SDL2_image)
TARGET := ./build/dungeon-survivor
OBJS := ./build/main.o ./build/game.o ./build/controls.o ./build/utils.o ./build/components.o

.PHONY: all clean run

all: $(TARGET)

$(TARGET): $(OBJS) | ./build
	$(CC) $(CFLAGS) -o $@ $(OBJS) $(LDLIBS)

./build/%.o: src/%.c include/game.h include/controls.h include/utils.h | ./build
	$(CC) $(CFLAGS) -c $< -o $@

./build:
	mkdir -p ./build

run: $(TARGET)
	$(TARGET)

clean:
	rm -rf ./build
