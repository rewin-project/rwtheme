CC ?= gcc
CFLAGS ?= -MMD -MP -Wall -Wextra -Iinclude -I../rwthemehook/include -I../cJSON
LDFLAGS ?= -municode 
LDLIBS ?= -lpathcch

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)
DEP = $(OBJ:.o=.d)

TARGET ?= rwtheme.exe

ifeq ($(DEBUG),)
	CFLAGS += -O2
else
	CFLAGS += -O0 -g -DDEBUG
endif

.PHONY: all clean

all: bin/$(TARGET)

clean:
	rm -rf build bin

build:
	mkdir -p build

build/libs:
	mkdir -p build/libs

bin:
	mkdir -p bin

bin/$(TARGET): $(OBJ) build/libs/cJSON.o | bin 
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

build/libs/cJSON.o: ../cJSON/cJSON.c | build/libs
	$(CC) $(CFLAGS) -c -o $@ $<

-include $(DEP)
