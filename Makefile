CC_LINUX = x86_64-w64-mingw32-gcc

ifeq ($(OS),Windows_NT)
	CC = gcc
else
	CC = $(CC_LINUX)
endif

RESOURCES_SRC = $(wildcard resources/*)
RESOURCES = $(RESOURCES_SRC:resources/%=bin/resources/%)

.PHONY: all clean

all: $(RESOURCES) bin/rwthemehook.dll bin/rwtheme.exe 

clean:
	rm -rf bin
	$(MAKE) -C rwthemehook clean
	$(MAKE) -C rwtheme clean

bin:
	mkdir -p bin

bin/resources: bin
	mkdir -p bin/resources

bin/resources/%: resources/% | bin/resources
	cp "$^" "$@"

rwtheme/bin/rwtheme.exe:
	$(MAKE) -C rwtheme CC="$(CC)"

rwthemehook/bin/rwthemehook.dll:
	$(MAKE) -C rwthemehook CC="$(CC)"

bin/rwtheme.exe: rwtheme/bin/rwtheme.exe | bin
	cp "$^" "$@"

bin/rwthemehook.dll: rwthemehook/bin/rwthemehook.dll | bin
	cp "$^" "$@"

