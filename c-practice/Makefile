# Makefile for the C practice sandbox.
#
# The flags below are the modern "catch my bugs for me" defaults:
#   -Wall -Wextra   turn on a broad set of warnings
#   -Wshadow        warn when a local variable hides another
#   -g              keep debug symbols (for gdb/lldb and nicer sanitizer traces)
#   -O1             light optimization; sanitizers work best with some
#   -fsanitize=address,undefined
#                   AddressSanitizer + UndefinedBehaviorSanitizer. These catch
#                   out-of-bounds access, use-after-free, signed overflow, and
#                   more — at runtime, with a readable report. This is the
#                   biggest upgrade over the C tooling you may remember.
#
# Try `make` then `make test`. If you ever want a plain build without
# sanitizers, run:  make CFLAGS='-Wall -Wextra -g -O2'

CC      := cc
CFLAGS  := -std=c11 -Wall -Wextra -Wshadow -g -O1 -fsanitize=address,undefined
LDFLAGS := -fsanitize=address,undefined

BIN := wc
SRC := wc.c

.PHONY: all test clean

all: $(BIN)

$(BIN): $(SRC)
	$(CC) $(CFLAGS) -o $@ $(SRC) $(LDFLAGS)

test: $(BIN)
	./tests/run_tests.sh

clean:
	rm -f $(BIN)
