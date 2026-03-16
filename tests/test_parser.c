#include <stdio.h>
#include <string.h>
#include "parser.h"

static int pass = 0, fail = 0;

static void check_str(const char *got, const char *want, const char *label)
{
    if (strcmp(got, want) == 0) { pass++; }
    else { printf("FAIL %s: got '%s', want '%s'\n", label, got, want); fail++; }
}
static void check_int(int got, int want, const char *label)
{
    if (got == want) { pass++; }
    else { printf("FAIL %s: got %d, want %d\n", label, got, want); fail++; }
}

int main(void)
{
    ParsedLine pl;

    /* --- blank line --- */
    parse_line("", &pl);
    check_str(pl.label, "", "blank.label");
    check_str(pl.mnemonic, "", "blank.mnemonic");
    check_int(pl.num_operands, 0, "blank.nops");

    /* --- comment only --- */
    parse_line("# this is a comment", &pl);
    check_str(pl.mnemonic, "", "comment.mnemonic");

    /* --- label-only line --- */
    parse_line("loop:", &pl);
    check_str(pl.label, "loop", "lonly.label");
    check_str(pl.mnemonic, "", "lonly.mnemonic");

    /* --- R-type: add x1, x2, x3 --- */
    parse_line("add x1, x2, x3", &pl);
    check_str(pl.label, "", "add.label");
    check_str(pl.mnemonic, "add", "add.mnemonic");
    check_int(pl.num_operands, 3, "add.nops");
    check_str(pl.operands[0], "x1", "add.op0");
    check_str(pl.operands[1], "x2", "add.op1");
    check_str(pl.operands[2], "x3", "add.op2");

    /* --- label + instruction --- */
    parse_line("loop: add x1, x2, x3", &pl);
    check_str(pl.label, "loop", "ladd.label");
    check_str(pl.mnemonic, "add", "ladd.mnemonic");

    /* --- I-type: addi x1, x0, 42 --- */
    parse_line("addi x1, x0, 42", &pl);
    check_str(pl.mnemonic, "addi", "addi.mnemonic");
    check_int(pl.num_operands, 3, "addi.nops");
    check_str(pl.operands[2], "42", "addi.op2");

    /* --- load: lw x5, 8(x6) --- */
    parse_line("lw x5, 8(x6)", &pl);
    check_str(pl.mnemonic, "lw", "lw.mnemonic");
    check_int(pl.num_operands, 3, "lw.nops");
    check_str(pl.operands[0], "x5", "lw.rd");
    check_str(pl.operands[1], "8",  "lw.imm");
    check_str(pl.operands[2], "x6", "lw.base");

    /* --- store: sw x5, -4(x2) --- */
    parse_line("sw x5, -4(x2)", &pl);
    check_str(pl.mnemonic, "sw", "sw.mnemonic");
    check_str(pl.operands[1], "-4", "sw.imm");
    check_str(pl.operands[2], "x2", "sw.base");

    /* --- branch: beq x1, x2, done --- */
    parse_line("beq x1, x2, done", &pl);
    check_str(pl.mnemonic, "beq", "beq.mnemonic");
    check_int(pl.num_operands, 3, "beq.nops");
    check_str(pl.operands[2], "done", "beq.label");

    /* --- jal: jal x1, target --- */
    parse_line("jal x1, target", &pl);
    check_str(pl.mnemonic, "jal", "jal.mnemonic");
    check_int(pl.num_operands, 2, "jal.nops");

    printf("test_parser: %d passed, %d failed\n", pass, fail);
    return fail ? 1 : 0;
}
