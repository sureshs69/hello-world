/*
 * wc.c — a small clone of the Unix `wc` command.
 *
 * GOAL (for you to implement):
 *   Read from the files named on the command line, or from stdin if no
 *   files are given, and print three counts per input:
 *
 *       <lines> <words> <bytes> <name>
 *
 *   - lines: number of newline characters ('\n')
 *   - words: maximal runs of non-whitespace characters
 *   - bytes: total number of bytes read
 *
 *   When more than one file is given, also print a final "total" line.
 *   When reading stdin, the real `wc` prints no name — match that.
 *
 * This file compiles and runs as-is, but every count is currently 0.
 * Your job is to fill in count_stream() (and wire up totals in main()).
 *
 * Build & test from this directory:
 *       make            # build with warnings + sanitizers
 *       make test       # run the checks in tests/run_tests.sh
 *       ./wc wc.c       # try it by hand
 *
 * Hints:
 *   - `getc`/`fgetc` returns an int; the sentinel EOF does not fit in a char.
 *   - <ctype.h> gives you isspace().
 *   - Track whether you are currently "inside a word" to count word runs.
 */

#include <stdio.h>
#include <ctype.h>
#include <string.h>

struct counts {
    long lines;
    long words;
    long bytes;
};

/*
 * Read every byte from `stream` and accumulate counts into `*out`.
 * Return 0 on success. (There is nothing to fail here yet, but keeping a
 * return code is good practice for when you add error handling.)
 *
 * TODO: implement the counting loop. Right now it reads nothing.
 */
static int count_stream(FILE *stream, struct counts *out)
{
    (void)stream; /* silence the unused-parameter warning until you use it */

    out->lines = 0;
    out->words = 0;
    out->bytes = 0;

    /* Your code goes here. */

    return 0;
}

static void print_counts(const struct counts *c, const char *name)
{
    /* The real wc right-justifies in fields; simple spacing is fine to start. */
    printf("%8ld %8ld %8ld", c->lines, c->words, c->bytes);
    if (name) {
        printf(" %s", name);
    }
    printf("\n");
}

int main(int argc, char **argv)
{
    struct counts total = {0, 0, 0};
    int status = 0;

    if (argc < 2) {
        /* No filenames: read stdin, print without a name. */
        struct counts c;
        count_stream(stdin, &c);
        print_counts(&c, NULL);
        return 0;
    }

    for (int i = 1; i < argc; i++) {
        FILE *f = fopen(argv[i], "rb");
        if (!f) {
            fprintf(stderr, "wc: %s: cannot open\n", argv[i]);
            status = 1;
            continue;
        }

        struct counts c;
        count_stream(f, &c);
        print_counts(&c, argv[i]);
        fclose(f);

        /* TODO: add c's fields into `total` so the summary line is correct. */
    }

    if (argc > 2) {
        print_counts(&total, "total");
    }

    return status;
}
