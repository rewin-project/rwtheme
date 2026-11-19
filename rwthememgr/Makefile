CC ?= gcc
CFLAGS ?= -MMD -MP -Wall -Wextra -Iinclude -I../rwthemehook/include
LDFLAGS ?= -municode 
LDLIBS ?= -lpathcch

SRC = $(wildcard src/*.c)
OBJ = $(SRC:src/%.c=build/%.o)
DEP = $(OBJ:.o=.d)

TARGET ?= rwthememgr.exe
DLL_NAME ?= rwthemehook.dll

ifeq ($(DEBUG),)
	CFLAGS += -O2
else
	CFLAGS += -O0 -g# -fsanitize=address
	# LDFLAGS += -fsanitize=address
endif

.PHONY: all run debug clean rwthemehook-clean rwthemehook-build

all: bin/$(TARGET)

run: bin/$(TARGET)
	$<

debug: bin/$(TARGET)
	gdb $<

clean:
	rm -rf build bin

rwthemehook-clean:
	TARGET=$(DLL_NAME) $(MAKE) -C ../rwthemehook clean

rwthemehook-build:
	TARGET=$(DLL_NAME) $(MAKE) -C ../rwthemehook

build:
	mkdir -p build

bin:
	mkdir -p bin

bin/$(DLL_NAME): bin
	$(MAKE) -C ../rwthemehook
	cp ../rwthemehook/bin/$(DLL_NAME) bin/$(DLL_NAME)

bin/$(TARGET): $(OBJ) | bin bin/$(DLL_NAME)
	$(CC) $(LDFLAGS) -o $@ $^ $(LDLIBS)

build/%.o: src/%.c | build
	$(CC) $(CFLAGS) -c -o $@ $<

-include $(DEP)
