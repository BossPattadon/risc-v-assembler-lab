#include <stdio.h>
#include "instr_table.h"

static int pass = 0, fail = 0;

static void chk(const char *mnem, InstrFormat fmt,
                unsigned opc, unsigned fn3, unsigned fn7)
{
    const InstrSpec *s = instr_lookup(mnem);
    if (!s) {
        printf("FAIL: '%s' not found in table\n", mnem);
        fail++; return;
    }
    int ok = (s->format == fmt && s->opcode == opc &&
              s->funct3 == fn3 && s->funct7 == fn7);
    if (ok) { pass++; }
    else {
        printf("FAIL: '%s' fmt=%d opc=0x%02X f3=0x%X f7=0x%02X "
               "got fmt=%d opc=0x%02X f3=0x%X f7=0x%02X\n",
               mnem, fmt, opc, fn3, fn7,
               s->format, s->opcode, s->funct3, s->funct7);
        fail++;
    }
}

int main(void)
{
    /* R-type */
    chk("add",  FMT_R, 0x33, 0x0, 0x00);
    chk("sub",  FMT_R, 0x33, 0x0, 0x20);
    chk("sll",  FMT_R, 0x33, 0x1, 0x00);
    chk("srl",  FMT_R, 0x33, 0x5, 0x00);
    chk("sra",  FMT_R, 0x33, 0x5, 0x20);
    chk("and",  FMT_R, 0x33, 0x7, 0x00);
    chk("or",   FMT_R, 0x33, 0x6, 0x00);
    chk("xor",  FMT_R, 0x33, 0x4, 0x00);
    chk("slt",  FMT_R, 0x33, 0x2, 0x00);
    chk("sltu", FMT_R, 0x33, 0x3, 0x00);

    /* I-type arithmetic */
    chk("addi",  FMT_I, 0x13, 0x0, 0x00);
    chk("andi",  FMT_I, 0x13, 0x7, 0x00);
    chk("ori",   FMT_I, 0x13, 0x6, 0x00);
    chk("xori",  FMT_I, 0x13, 0x4, 0x00);
    chk("slti",  FMT_I, 0x13, 0x2, 0x00);
    chk("sltiu", FMT_I, 0x13, 0x3, 0x00);
    chk("slli",  FMT_I, 0x13, 0x1, 0x00);
    chk("srli",  FMT_I, 0x13, 0x5, 0x00);
    chk("srai",  FMT_I, 0x13, 0x5, 0x20);

    /* Loads */
    chk("lb",  FMT_I, 0x03, 0x0, 0x00);
    chk("lh",  FMT_I, 0x03, 0x1, 0x00);
    chk("lw",  FMT_I, 0x03, 0x2, 0x00);
    chk("lbu", FMT_I, 0x03, 0x4, 0x00);
    chk("lhu", FMT_I, 0x03, 0x5, 0x00);

    /* Stores */
    chk("sb", FMT_S, 0x23, 0x0, 0x00);
    chk("sh", FMT_S, 0x23, 0x1, 0x00);
    chk("sw", FMT_S, 0x23, 0x2, 0x00);

    /* Branches */
    chk("beq",  FMT_B, 0x63, 0x0, 0x00);
    chk("bne",  FMT_B, 0x63, 0x1, 0x00);
    chk("blt",  FMT_B, 0x63, 0x4, 0x00);
    chk("bge",  FMT_B, 0x63, 0x5, 0x00);
    chk("bltu", FMT_B, 0x63, 0x6, 0x00);
    chk("bgeu", FMT_B, 0x63, 0x7, 0x00);

    /* jalr / jal */
    chk("jalr", FMT_I, 0x67, 0x0, 0x00);
    chk("jal",  FMT_J, 0x6F, 0x0, 0x00);

    /* U-type */
    chk("lui",   FMT_U, 0x37, 0x0, 0x00);
    chk("auipc", FMT_U, 0x17, 0x0, 0x00);

    /* Not found */
    if (instr_lookup("nop_fake") == NULL) pass++;
    else { printf("FAIL: 'nop_fake' should not be found\n"); fail++; }

    printf("test_instr_table: %d passed, %d failed\n", pass, fail);
    return fail ? 1 : 0;
}
