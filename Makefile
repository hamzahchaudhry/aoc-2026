CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -Icommon
DEBUG_FLAGS = -Og -g3 -fsanitize=address,undefined -fno-omit-frame-pointer

LIBCURL_FLAGS = $(shell curl-config --cflags)
LIBCURL_LIBS = $(shell curl-config --libs)

COMMON_FILES = common/puzzle_input.c common/puzzle_input.h

.PHONY: all clean

all: build/day1 build/day1_debug

build/day1: day1/day1.c $(COMMON_FILES) Makefile
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LIBCURL_FLAGS) -O2 $(filter %.c,$^) -o $@ $(LIBCURL_LIBS)

build/day1_debug: day1/day1.c $(COMMON_FILES) Makefile
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(LIBCURL_FLAGS) $(filter %.c,$^) -o $@ $(LIBCURL_LIBS)

clean:
	rm -rf build
