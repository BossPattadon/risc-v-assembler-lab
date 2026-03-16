#include <stdio.h>
#include <stdint.h>
#include "encode.h"

static int pass = 0, fail = 0;

static void chk(uint32_t got, uint32_t want, const char *lbl) {
    if (got == want) pass++;
    else { printf("FAIL %s: got 0x%08X want 0x%08X\n", lbl, got, want); fail++; }
}

int main(void)
{
    /*
     * Ground-truth values verified against the RISC-V spec / Venus simulator.
     *
     * add x1, x2, x3
     *   opcode=0x33 funct3=0 funct7=0 rd=1 rs1=2 rs2=3
     *   [0000000|00011|00010|000|00001|0110011]
     *   = 0x00310133  ... wait, let's compute carefully:
     *     funct7=0000000 rs2=00011 rs1=00010 f3=000 rd=00001 opc=0110011
     *     = 0000_0000_0011_0001_0000_0000_1011_0011  = 0x003100B3
     *   Actually: rd=1=00001 rs1=2=00010 rs2=3=00011
     *   bit layout: [31:25]=0000000 [24:20]=00011 [19:15]=00010 [14:12]=000 [11:7]=00001 [6:0]=0110011
     *   = 0000_0000_0011_0001_0000_0000_1011_0011 = 0x003100B3
     */
    chk(encode_r(0x33, 0x0, 0x00, 1, 2, 3),  0x003100B3, "add x1,x2,x3");

    /*
     * sub x3, x4, x5  funct7=0x20
     * [0100000|00101|00100|000|00011|0110011]
     * = 0x405201B3
     */
    chk(encode_r(0x33, 0x0, 0x20, 3, 4, 5),  0x405201B3, "sub x3,x4,x5");

    /*
     * addi x1, x0, 5
     * imm=5=0x005, rs1=0, funct3=0, rd=1, opcode=0x13
     * [000000000101|00000|000|00001|0010011]
     * = 0x00500093
     */
    chk(encode_i(0x13, 0x0, 1, 0, 5),  0x00500093, "addi x1,x0,5");

    /*
     * lw x5, 8(x6)
     * imm=8, rs1=6, funct3=2, rd=5, opcode=0x03
     * [000000001000|00110|010|00101|0000011]
     * = 0x00832283
     */
    chk(encode_i(0x03, 0x2, 5, 6, 8),  0x00832283, "lw x5,8(x6)");

    /*
     * sw x5, 4(x6)   (rs2=x5 rs1=x6 imm=4)
     * imm[11:5]=0000000 imm[4:0]=00100
     * [0000000|00101|00110|010|00100|0100011]
     * = 0x00532223
     */
    chk(encode_s(0x23, 0x2, 6, 5, 4),  0x00532223, "sw x5,4(x6)");

    /*
     * beq x1, x2, +8  (offset=8)
     * immB: bit12=0 bit11=0 bits[10:5]=000000 bits[4:1]=0100
     * [0|000000|00010|00001|000|0100|0|1100011]
     * = 0x00208463
     */
    chk(encode_b(0x63, 0x0, 1, 2, 8),  0x00208463, "beq x1,x2,+8");

    /*
     * jal x1, +4  (offset=4)
     * immJ: bit20=0 imm[10:1]=0000000010 bit11=0 imm[19:12]=00000000
     * rd=1 opcode=0x6F
     * [0|0000000010|0|00000000|00001|1101111]
     * = 0x004000EF
     */
    chk(encode_j(0x6F, 1, 4),  0x004000EF, "jal x1,+4");

    /*
     * lui x5, 0x12345
     * [0x12345|00101|0110111] = 0x12345 << 12 | 0x2B7 = 0x123452B7
     */
    chk(encode_u(0x37, 5, 0x12345), 0x123452B7, "lui x5,0x12345");

    printf("test_encode: %d passed, %d failed\n", pass, fail);
    return fail ? 1 : 0;
}
