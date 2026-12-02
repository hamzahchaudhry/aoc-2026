CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic
DEBUG_FLAGS = -Og -g3 -fsanitize=address,undefined -fno-omit-frame-pointer

LIBCURL_FLAGS = $(shell curl-config --cflags)
LIBCURL_LIBS = $(shell curl-config --libs)

.PHONY: all build/day1 build/day1_debug clean

all: build/day1 build/day1_debug

build/day1: day1.c Makefile
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(LIBCURL_FLAGS) $(LIBCURL_LIBS) -O2 $(filter %.c,$^) -o $@

build/day1_debug: day1.c Makefile
	mkdir -p $(@D)
	$(CC) $(CFLAGS) $(DEBUG_FLAGS) $(LIBCURL_FLAGS) $(LIBCURL_LIBS) $(filter %.c,$^) -o $@

clean:
	rm -rf build
