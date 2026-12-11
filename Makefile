CC      = gcc
CFLAGS  = -Wall -Wextra -std=c99 -Iinclude -MMD -MP
LDFLAGS = -lm
TARGET  = energie

SRC = src/main.c src/csv.c src/reseau.c src/apprentissage.c
OBJ = $(SRC:src/%.c=build/%.o)

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $@ $(LDFLAGS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c $< -o $@

build:
	mkdir -p build

clean:
	rm -rf build $(TARGET)

.PHONY: all clean

-include $(OBJ:.o=.d)