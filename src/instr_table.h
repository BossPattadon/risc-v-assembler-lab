#ifndef INSTR_TABLE_H
#define INSTR_TABLE_H

typedef enum {
    FMT_R,
    FMT_I,
    FMT_S,
    FMT_B,
    FMT_U,
    FMT_J
} InstrFormat;

typedef struct {
    const char  *mnemonic;
    InstrFormat  format;
    unsigned int opcode;
    unsigned int funct3;
    unsigned int funct7; /* used only for R-type and shift immediates */
} InstrSpec;

/* Look up a mnemonic. Returns pointer to static entry, or NULL if not found. */
const InstrSpec *instr_lookup(const char *mnemonic);

#endif /* INSTR_TABLE_H */
