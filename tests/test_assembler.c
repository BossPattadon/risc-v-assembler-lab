#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "assembler.h"

/* Write a temporary .s file, assemble it, check first output line equals expected */
static int test_case(const char *asm_src, const char *expected_hex, const char *label)
{
    /* Write temp source */
    FILE *f = fopen("_tmp_test.s", "w");
    if (!f) { printf("FAIL %s: cannot write temp file\n", label); return 1; }
    fputs(asm_src, f);
    fclose(f);

    int rc = assemble_file("_tmp_test.s", "_tmp_test.hex");
    if (rc != 0) {
        printf("FAIL %s: assembler returned error\n", label);
        remove("_tmp_test.s"); remove("_tmp_test.hex");
        return 1;
    }

    FILE *out = fopen("_tmp_test.hex", "r");
    if (!out) { printf("FAIL %s: no output file\n", label); return 1; }
    char line[32]; line[0]='\0';
    fgets(line, sizeof(line), out);
    fclose(out);
    /* Strip newline */
    line[strcspn(line, "\r\n")] = '\0';

    remove("_tmp_test.s"); remove("_tmp_test.hex");

    if (strcmp(line, expected_hex) == 0) {
        printf("PASS %s\n", label);
        return 0;
    } else {
        printf("FAIL %s: got '%s', want '%s'\n", label, line, expected_hex);
        return 1;
    }
}

int main(void)
{
    int fail = 0;

    /* add x1, x2, x3  → 0x003100B3 */
    fail += test_case("add x1, x2, x3\n", "0x003100B3", "add");

    /* sub x3, x4, x5  → 0x405201B3 */
    fail += test_case("sub x3, x4, x5\n", "0x405201B3", "sub");

    /* addi x1, x0, 5  → 0x00500093 */
    fail += test_case("addi x1, x0, 5\n", "0x00500093", "addi");

    /* lw x5, 8(x6)    → 0x00832283 */
    fail += test_case("lw x5, 8(x6)\n", "0x00832283", "lw");

    /* sw x5, 4(x6)    → 0x00532223 */
    fail += test_case("sw x5, 4(x6)\n", "0x00532223", "sw");

    /* beq x1, x2, loop  with loop at +8 */
    fail += test_case(
        "beq x1, x2, loop\n"
        "addi x0, x0, 0\n"
        "loop:\n"
        "add x3, x1, x2\n",
        "0x00208463",   /* beq at PC=0, loop at PC=8 → offset=+8 */
        "beq+label"
    );

    /* jal x1, +4 (target is next instruction's label) */
    fail += test_case(
        "jal x1, skip\n"
        "skip:\n"
        "add x0, x0, x0\n",
        "0x004000EF",
        "jal+label"
    );

    printf("\ntest_assembler: %d test(s) failed\n", fail);
    return fail ? 1 : 0;
}
