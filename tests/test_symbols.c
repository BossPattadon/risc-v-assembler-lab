#include <stdio.h>
#include "symbols.h"

static int pass = 0, fail = 0;

static void chk_int(int got, int want, const char *lbl) {
    if (got == want) pass++;
    else { printf("FAIL %s: got %d want %d\n", lbl, got, want); fail++; }
}

int main(void)
{
    symbols_init();
    chk_int(symbols_count(), 0, "empty count");

    /* basic add + find */
    chk_int(symbols_add("start", 0),   0, "add start");
    chk_int(symbols_add("loop",  12),  0, "add loop");
    chk_int(symbols_add("done",  24),  0, "add done");
    chk_int(symbols_count(), 3, "count after 3");

    chk_int(symbols_find("start"),  0, "find start");
    chk_int(symbols_find("loop"),  12, "find loop");
    chk_int(symbols_find("done"),  24, "find done");

    /* not found */
    chk_int(symbols_find("nope"), -1, "find nope");

    /* duplicate detection */
    chk_int(symbols_add("loop", 100), -1, "dup loop");

    printf("test_symbols: %d passed, %d failed\n", pass, fail);
    return fail ? 1 : 0;
}
