#include <stdio.h>
#include <assert.h>
#include "registers.h"

int main(void)
{
    int pass = 0, fail = 0;

#define CHK(expr, expected) \
    do { int got = (expr); \
         if (got == (expected)) { pass++; } \
         else { printf("FAIL: %s => %d, want %d\n", #expr, got, expected); fail++; } \
    } while (0)

    /* Canonical xN */
    CHK(parse_register("x0"),  0);
    CHK(parse_register("x1"),  1);
    CHK(parse_register("x15"), 15);
    CHK(parse_register("x31"), 31);

    /* ABI aliases */
    CHK(parse_register("zero"),  0);
    CHK(parse_register("ra"),    1);
    CHK(parse_register("sp"),    2);
    CHK(parse_register("gp"),    3);
    CHK(parse_register("tp"),    4);
    CHK(parse_register("t0"),    5);
    CHK(parse_register("t1"),    6);
    CHK(parse_register("t2"),    7);
    CHK(parse_register("s0"),    8);
    CHK(parse_register("fp"),    8);
    CHK(parse_register("s1"),    9);
    CHK(parse_register("a0"),   10);
    CHK(parse_register("a1"),   11);
    CHK(parse_register("a7"),   17);
    CHK(parse_register("s2"),   18);
    CHK(parse_register("s11"),  27);
    CHK(parse_register("t6"),   31);

    /* Invalid */
    CHK(parse_register("x32"),  -1);
    CHK(parse_register("x"),    -1);
    CHK(parse_register(""),     -1);
    CHK(parse_register("abc"),  -1);
    CHK(parse_register(NULL),   -1);

    printf("test_registers: %d passed, %d failed\n", pass, fail);
    return fail ? 1 : 0;
}
