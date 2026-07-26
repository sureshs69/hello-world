#!/bin/sh
# Tiny test harness for the wc clone.
#
# Each case feeds a fixture to ./wc and checks the leading three numbers
# (lines words bytes) against known-good values. It ignores the filename
# column and exact spacing, so you can format print_counts however you like.
#
# Exit status is 0 only if every case passes, so `make test` fails loudly
# until your implementation is correct.

set -u

# Run from the project root regardless of where the script is invoked.
cd "$(dirname "$0")/.." || exit 2

WC=./wc
if [ ! -x "$WC" ]; then
    echo "error: build first (run 'make')" >&2
    exit 2
fi

pass=0
fail=0

# check <fixture> <expected-lines> <expected-words> <expected-bytes>
check() {
    fixture=$1
    exp="$2 $3 $4"
    # Collapse the first three whitespace-separated fields into "L W B".
    got=$($WC "$fixture" | awk '{print $1, $2, $3}')
    if [ "$got" = "$exp" ]; then
        pass=$((pass + 1))
        printf '  ok   %-24s -> %s\n' "$fixture" "$got"
    else
        fail=$((fail + 1))
        printf '  FAIL %-24s expected [%s] got [%s]\n' "$fixture" "$exp" "$got"
    fi
}

echo "running wc tests..."

# Fixtures and their known counts (lines words bytes).
check tests/fixtures/empty.txt      0  0   0
check tests/fixtures/hello.txt      1  2  13
check tests/fixtures/three.txt      3  3   6
check tests/fixtures/spaces.txt     1  4  24

# stdin path: no filename argument.
stdin_got=$(printf 'a b c\n' | $WC | awk '{print $1, $2, $3}')
if [ "$stdin_got" = "1 3 6" ]; then
    pass=$((pass + 1))
    printf '  ok   %-24s -> %s\n' "(stdin)" "$stdin_got"
else
    fail=$((fail + 1))
    printf '  FAIL %-24s expected [1 3 6] got [%s]\n' "(stdin)" "$stdin_got"
fi

echo
echo "passed: $pass   failed: $fail"
[ "$fail" -eq 0 ]
