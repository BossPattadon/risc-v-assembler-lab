#include "encode.h"

/*
 * All RISC-V RV32I instruction encoding functions.
 * Bit layouts follow the official RISC-V specification / CS61C reference card.
 *
 *  31        25 24   20 19  15 14  12 11   7 6      0
 *  [ funct7  ] [ rs2 ] [ rs1 ] [fn3] [  rd ] [opcode]  R-type
 *  [    imm[11:0]    ] [ rs1 ] [fn3] [  rd ] [opcode]  I-type
 *  [imm[11:5]] [ rs2 ] [ rs1 ] [fn3] [imm[4:0]][opc]  S-type
 *  [i12|imm[10:5]][rs2][rs1][fn3][imm[4:1]|i11][opc]  B-type
 *  [          imm[31:12]         ] [  rd ] [opcode]   U-type
 *  [i20|imm[10:1]|i11|imm[19:12]] [  rd ] [opcode]   J-type
 */

uint32_t encode_r(unsigned opcode, unsigned funct3, unsigned funct7,
                  unsigned rd, unsigned rs1, unsigned rs2)
{
    return ((funct7 & 0x7F) << 25)
         | ((rs2    & 0x1F) << 20)
         | ((rs1    & 0x1F) << 15)
         | ((funct3 & 0x07) << 12)
         | ((rd     & 0x1F) <<  7)
         | (opcode  & 0x7F);
}

uint32_t encode_i(unsigned opcode, unsigned funct3,
                  unsigned rd, unsigned rs1, int imm)
{
    /* For shift immediates (slli/srli/srai) the caller is responsible for
       packing funct7 into the upper 7 bits of imm before calling here. */
    uint32_t imm12 = (uint32_t)(imm & 0xFFF);
    return (imm12         << 20)
         | ((rs1 & 0x1F)  << 15)
         | ((funct3 & 0x07)<< 12)
         | ((rd & 0x1F)   <<  7)
         | (opcode & 0x7F);
}

uint32_t encode_s(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm)
{
    uint32_t imm12 = (uint32_t)(imm & 0xFFF);
    uint32_t imm_11_5 = (imm12 >> 5) & 0x7F;
    uint32_t imm_4_0  =  imm12       & 0x1F;

    return (imm_11_5        << 25)
         | ((rs2  & 0x1F)   << 20)
         | ((rs1  & 0x1F)   << 15)
         | ((funct3 & 0x07) << 12)
         | (imm_4_0         <<  7)
         | (opcode & 0x7F);
}

uint32_t encode_b(unsigned opcode, unsigned funct3,
                  unsigned rs1, unsigned rs2, int imm)
{
    /* B-type immediate bits: imm[12|10:5] | rs2 | rs1 | funct3 | imm[4:1|11] | opcode */
    uint32_t u = (uint32_t)(imm & 0x1FFE);  /* keep bits [12:1] */
    uint32_t bit12  = ((uint32_t)imm >> 12) & 0x1;
    uint32_t bit11  = ((uint32_t)imm >> 11) & 0x1;
    uint32_t bit10_5 = (u >> 5) & 0x3F;
    uint32_t bit4_1  = (u >> 1) & 0x0F;

    return (bit12           << 31)
         | (bit10_5         << 25)
         | ((rs2  & 0x1F)   << 20)
         | ((rs1  & 0x1F)   << 15)
         | ((funct3 & 0x07) << 12)
         | (bit4_1          <<  8)
         | (bit11           <<  7)
         | (opcode & 0x7F);
}

uint32_t encode_u(unsigned opcode, unsigned rd, int imm)
{
    /* imm already holds the upper 20 bits value (not pre-shifted) */
    return (((uint32_t)imm & 0xFFFFF) << 12)
         | ((rd & 0x1F) << 7)
         | (opcode & 0x7F);
}

uint32_t encode_j(unsigned opcode, unsigned rd, int imm)
{
    /* J-type: imm[20|10:1|11|19:12] */
    uint32_t bit20    = ((uint32_t)imm >> 20) & 0x1;
    uint32_t bit19_12 = ((uint32_t)imm >> 12) & 0xFF;
    uint32_t bit11    = ((uint32_t)imm >> 11) & 0x1;
    uint32_t bit10_1  = ((uint32_t)imm >>  1) & 0x3FF;

    return (bit20    << 31)
         | (bit10_1  << 21)
         | (bit11    << 20)
         | (bit19_12 << 12)
         | ((rd & 0x1F) << 7)
         | (opcode & 0x7F);
}
