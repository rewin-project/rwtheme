CC_LINUX = x86_64-w64-mingw32-gcc

ifeq ($(OS),Windows_NT)
	CC = gcc
else
	CC = $(CC_LINUX)
endif

RESOURCES_SRC = $(wildcard resources/*)
RESOURCES = $(RESOURCES_SRC:resources/%=bin/resources/%)

.PHONY: all clean clean-all

all: $(RESOURCES) bin/rwthemehook.dll bin/rwtheme.exe 

clean:
	rm bin/rwtheme.exe || exit 0
	rm bin/rwthemehook.dll || exit 0

clean-all:
	rm -rf bin || exit 0
	$(MAKE) -C rwthemehook clean
	$(MAKE) -C rwtheme clean

bin:
	mkdir -p bin

bin/resources: bin
	mkdir -p bin/resources

bin/resources/%: resources/% | bin/resources
	cp "$^" "$@"

bin/rwtheme.exe: bin
	$(MAKE) -C rwtheme CC="$(CC)"
	cp "rwtheme/$@" "$@" 

bin/rwthemehook.dll: bin
	$(MAKE) -C rwthemehook CC="$(CC)"
	cp "rwthemehook/$@" "$@" 

