CC ?= gcc
CFLAGS ?= -fPIC -MMD -MP -Wall -Wextra -Iinclude -DDLL
LDFLAGS ?= -shared
LDLIBS ?= -lgdi32

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)
DEP = $(OBJ:.o=.d)

TARGET ?= rwthemehook.dll

ifeq ($(DEBUG),)
	CFLAGS += -O2
else
	CFLAGS += -O0 -g# -fsanitize=address
	# LDFLAGS += -fsanitize=address
endif

.PHONY: all clean

all: bin/$(TARGET)

clean:
	rm -rf build bin

build:
	mkdir -p build

bin:
	mkdir -p bin

bin/$(TARGET): $(OBJ) | bin
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

-include $(DEP)
