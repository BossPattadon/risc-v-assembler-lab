#ifndef ENCODE_H
#define ENCODE_H

#include <stdint.h>

/* Encode R-type instruction */
uint32_t encode_r(unsigned opcode, unsigned funct3, unsigned funct7,
                  unsigned rd, unsigned rs1, unsigned rs2);

/* Encode I-type instruction */
uint32_t encode_i(unsigned opcode, unsigned funct3,
                  unsigned rd, unsigned rs1, int imm);

/* Encode S-type instruction (stores) */
uint32_t encode_s(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm);

/* Encode B-type instruction (branches) */
uint32_t encode_b(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm);

/* Encode U-type instruction (lui, auipc) */
uint32_t encode_u(unsigned opcode, unsigned rd, int imm);

/* Encode J-type instruction (jal) */
uint32_t encode_j(unsigned opcode, unsigned rd, int imm);

#endif /* ENCODE_H */
