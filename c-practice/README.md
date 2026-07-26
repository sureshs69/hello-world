# C practice sandbox

A ready-to-code warm-up project. The goal isn't to learn C — you know C — it's
to rebuild the muscle memory of the full write → compile → test → debug loop,
with modern tooling doing the bug-hunting for you.

## The loop

```sh
cd c-practice
make          # build wc with warnings + AddressSanitizer + UBSan
make test     # run the checks; they FAIL until you implement counting
./wc wc.c     # try it by hand once it works
```

Right now every count is 0, so 4 of the 5 tests fail. Your job:

1. Implement `count_stream()` in `wc.c` (count lines, words, bytes).
2. Accumulate each file's counts into `total` in `main()` so the summary
   line is correct for multi-file runs.

When `make test` prints `failed: 0`, you're done.

## Why the sanitizer flags matter

The `Makefile` builds with `-fsanitize=address,undefined`. This is the biggest
change to C tooling since you last coded: instead of hunting a segfault with
`printf`, the program stops at the exact line of an out-of-bounds read,
use-after-free, or signed overflow with a readable stack trace. Deliberately
introduce a bug (index past the end of an array) to see it fire — it's worth
knowing what the report looks like before you need it.

## When wc goes green — next challenges

Each is a self-contained sitting, roughly in increasing order:

- **`wc -l/-w/-c` flags** — parse options so you print only requested columns.
- **`head` / `tail`** — line buffering; `tail` is the interesting one.
- **`grep`** — start with fixed-string match, then add basic patterns.
- **`hexdump`** — offset formatting and the classic 16-bytes-per-row layout.
- **A ring buffer** or **bump allocator** — pure C, plays to your strengths.

Add new programs alongside `wc.c`; copy the `Makefile` pattern (or generalize
it to build several binaries).
