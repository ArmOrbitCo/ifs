# //todo: Keep Makefile support for simple builds; CMake is authoritative.

CC ?= cc
CFLAGS ?= -std=c11 -O2 -Wall -Wextra -Wpedantic -Iinclude
AR ?= ar

BUILD := build
LIB := $(BUILD)/libifs.a
TEST := $(BUILD)/test_ifs
SOURCES := src/tensor.c src/runtime.c src/network.c src/kernels.c

.PHONY: all test clean

all: $(LIB)

$(BUILD):
	mkdir -p $(BUILD)

$(LIB): $(SOURCES) | $(BUILD)
	$(CC) $(CFLAGS) -c $(SOURCES)
	$(AR) rcs $(LIB) tensor.o runtime.o network.o kernels.o
	rm -f tensor.o runtime.o network.o kernels.o

test: $(LIB)
	$(CC) $(CFLAGS) tests/test_ifs.c $(LIB) -o $(TEST)
	$(TEST)

clean:
	rm -rf $(BUILD)
