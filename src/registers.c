#include "registers.h"
#include <stdio.h>
#include <string.h>
#include <ctype.h>

/*
 * parse_register - convert a register name to its number.
 *
 * Accepts:
 *   xN  where N is 0..31          (canonical RISC-V)
 *   zero, ra, sp, gp, tp,
 *   t0-t6, s0-s11, a0-a7         (ABI aliases)
 *
 * Returns the register number (0-31) or -1 for invalid input.
 */
int parse_register(const char *name)
{
    if (!name) return -1;

    /* ---- canonical xN form ---- */
    if (name[0] == 'x' || name[0] == 'X') {
        const char *p = name + 1;
        if (*p == '\0') return -1;          /* "x" alone is invalid */
        int n = 0;
        while (*p) {
            if (!isdigit((unsigned char)*p)) return -1;
            n = n * 10 + (*p - '0');
            p++;
        }
        if (n < 0 || n > 31) return -1;
        return n;
    }

    /* ---- ABI aliases ---- */
    static const struct { const char *alias; int num; } abi[] = {
        {"zero", 0},
        {"ra",   1},
        {"sp",   2},
        {"gp",   3},
        {"tp",   4},
        {"t0",   5}, {"t1",  6}, {"t2",  7},
        {"s0",   8}, {"fp",  8},
        {"s1",   9},
        {"a0",  10}, {"a1", 11}, {"a2", 12}, {"a3", 13},
        {"a4",  14}, {"a5", 15}, {"a6", 16}, {"a7", 17},
        {"s2",  18}, {"s3", 19}, {"s4", 20}, {"s5", 21},
        {"s6",  22}, {"s7", 23}, {"s8", 24}, {"s9", 25},
        {"s10", 26}, {"s11",27},
        {"t3",  28}, {"t4", 29}, {"t5", 30}, {"t6", 31},
        {NULL,  -1}
    };

    for (int i = 0; abi[i].alias != NULL; i++) {
        if (strcmp(name, abi[i].alias) == 0)
            return abi[i].num;
    }

    return -1;
}
