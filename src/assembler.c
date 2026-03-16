#include "assembler.h"
#include "parser.h"
#include "instr_table.h"
#include "registers.h"
#include "symbols.h"
#include "encode.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LINES 4096
#define LINE_BUF  256

/* ------------------------------------------------------------------ */
/* Helper: parse an immediate that is either a decimal/hex literal     */
/* or a label name (resolved via symbol table, relative to pc).        */
/* mode: 'A' = absolute address, 'R' = pc-relative offset             */
/* ------------------------------------------------------------------ */
static int parse_imm(const char *tok, int pc, char mode, int *out)
{
    /* Try numeric: decimal or hex (0x...) */
    char *end;
    long v = strtol(tok, &end, 0);
    if (*end == '\0') {
        *out = (int)v;
        return 0;
    }
    /* Try label */
    int addr = symbols_find(tok);
    if (addr < 0) {
        fprintf(stderr, "Error: undefined label '%s'\n", tok);
        return -1;
    }
    *out = (mode == 'R') ? (addr - pc) : addr;
    return 0;
}

/* ------------------------------------------------------------------ */
/* Encode one parsed instruction at address `pc`.                      */
/* Returns the 32-bit encoding, or 0xFFFFFFFF on error.               */
/* ------------------------------------------------------------------ */
static uint32_t encode_instruction(const ParsedLine *pl, int pc)
{
    const InstrSpec *spec = instr_lookup(pl->mnemonic);
    if (!spec) {
        fprintf(stderr, "Error: unknown mnemonic '%s'\n", pl->mnemonic);
        return 0xFFFFFFFF;
    }

    int rd, rs1, rs2, imm;

    switch (spec->format) {

    /* ---- R-type: rd, rs1, rs2 ---- */
    case FMT_R:
        if (pl->num_operands < 3) goto err_ops;
        rd  = parse_register(pl->operands[0]);
        rs1 = parse_register(pl->operands[1]);
        rs2 = parse_register(pl->operands[2]);
        if (rd < 0 || rs1 < 0 || rs2 < 0) goto err_reg;
        return encode_r(spec->opcode, spec->funct3, spec->funct7,
                        (unsigned)rd, (unsigned)rs1, (unsigned)rs2);

    /* ---- I-type: rd, rs1, imm  (also loads: rd, imm, rs1) ---- */
    case FMT_I: {
        if (pl->num_operands < 3) goto err_ops;
        rd  = parse_register(pl->operands[0]);
        if (rd < 0) goto err_reg;

        /* Loads: lw rd, offset(rs1) → parser gives [rd, offset, rs1] */
        /* Arithmetic: addi rd, rs1, imm → parser gives [rd, rs1, imm] */
        int is_load = (spec->opcode == 0x03);  /* load opcode */
        int is_jalr = (spec->opcode == 0x67);

        if (is_load || is_jalr) {
            /* operands: [rd, imm, rs1]  -- offset(base) already split */
            rs1 = parse_register(pl->operands[2]);
            if (rs1 < 0) goto err_reg;
            if (parse_imm(pl->operands[1], pc, 'A', &imm) < 0) return 0xFFFFFFFF;
        } else {
            rs1 = parse_register(pl->operands[1]);
            if (rs1 < 0) goto err_reg;
            if (parse_imm(pl->operands[2], pc, 'A', &imm) < 0) return 0xFFFFFFFF;
        }

        /* For shift immediates pack funct7 into upper bits */
        unsigned funct3 = spec->funct3;
        if (spec->funct7 != 0) {
            /* srai / srai: imm holds shamt (5 bits), funct7 goes in [11:5] */
            imm = (int)(((unsigned)spec->funct7 << 5) | ((unsigned)imm & 0x1F));
        }
        return encode_i(spec->opcode, funct3,
                        (unsigned)rd, (unsigned)rs1, imm);
    }

    /* ---- S-type: rs2, imm(rs1) → parser: [rs2, imm, rs1] ---- */
    case FMT_S:
        if (pl->num_operands < 3) goto err_ops;
        rs2 = parse_register(pl->operands[0]);
        rs1 = parse_register(pl->operands[2]);
        if (rs1 < 0 || rs2 < 0) goto err_reg;
        if (parse_imm(pl->operands[1], pc, 'A', &imm) < 0) return 0xFFFFFFFF;
        return encode_s(spec->opcode, spec->funct3,
                        (unsigned)rs1, (unsigned)rs2, imm);

    /* ---- B-type: rs1, rs2, label ---- */
    case FMT_B:
        if (pl->num_operands < 3) goto err_ops;
        rs1 = parse_register(pl->operands[0]);
        rs2 = parse_register(pl->operands[1]);
        if (rs1 < 0 || rs2 < 0) goto err_reg;
        if (parse_imm(pl->operands[2], pc, 'R', &imm) < 0) return 0xFFFFFFFF;
        return encode_b(spec->opcode, spec->funct3,
                        (unsigned)rs1, (unsigned)rs2, imm);

    /* ---- U-type: rd, imm ---- */
    case FMT_U:
        if (pl->num_operands < 2) goto err_ops;
        rd = parse_register(pl->operands[0]);
        if (rd < 0) goto err_reg;
        if (parse_imm(pl->operands[1], pc, 'A', &imm) < 0) return 0xFFFFFFFF;
        return encode_u(spec->opcode, (unsigned)rd, imm);

    /* ---- J-type: rd, label ---- */
    case FMT_J:
        if (pl->num_operands < 2) goto err_ops;
        rd = parse_register(pl->operands[0]);
        if (rd < 0) goto err_reg;
        if (parse_imm(pl->operands[1], pc, 'R', &imm) < 0) return 0xFFFFFFFF;
        return encode_j(spec->opcode, (unsigned)rd, imm);

    default:
        fprintf(stderr, "Error: unsupported format for '%s'\n", pl->mnemonic);
        return 0xFFFFFFFF;
    }

err_ops:
    fprintf(stderr, "Error: wrong number of operands for '%s'\n", pl->mnemonic);
    return 0xFFFFFFFF;
err_reg:
    fprintf(stderr, "Error: invalid register in '%s'\n", pl->mnemonic);
    return 0xFFFFFFFF;
}

/* ================================================================== */
/* assemble_file                                                        */
/* ================================================================== */
int assemble_file(const char *input_path, const char *output_path)
{
    FILE *fin = fopen(input_path, "r");
    if (!fin) {
        perror(input_path);
        return 1;
    }

    /* Read all lines into memory */
    static char lines[MAX_LINES][LINE_BUF];
    int nlines = 0;

    while (nlines < MAX_LINES && fgets(lines[nlines], LINE_BUF, fin))
        nlines++;
    fclose(fin);

    /* ---- PASS 1: build symbol table ---- */
    symbols_init();
    int pc = 0;

    for (int i = 0; i < nlines; i++) {
        ParsedLine pl;
        if (parse_line(lines[i], &pl) < 0) {
            fprintf(stderr, "Parse error on line %d\n", i + 1);
            return 1;
        }
        /* Record label at current PC */
        if (pl.label[0] != '\0') {
            if (symbols_add(pl.label, pc) < 0) return 1;
        }
        /* Advance PC only for lines that have an instruction */
        if (pl.mnemonic[0] != '\0') pc += 4;
    }

    /* ---- PASS 2: encode instructions ---- */
    FILE *fout = stdout;
    if (output_path) {
        fout = fopen(output_path, "w");
        if (!fout) { perror(output_path); return 1; }
    }

    pc = 0;
    int errors = 0;

    for (int i = 0; i < nlines; i++) {
        ParsedLine pl;
        parse_line(lines[i], &pl);

        if (pl.mnemonic[0] == '\0') continue;  /* blank / label-only */

        uint32_t instr = encode_instruction(&pl, pc);
        if (instr == 0xFFFFFFFF) {
            fprintf(stderr, "  (line %d: %s)\n", i + 1, lines[i]);
            errors++;
        } else {
            fprintf(fout, "0x%08X\n", instr);
        }
        pc += 4;
    }

    if (output_path) fclose(fout);
    return errors ? 1 : 0;
}
