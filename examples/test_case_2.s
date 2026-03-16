# Test Case 2 — Comprehensive 50+ line RV32I exercise
# Covers: R-type, I-type, loads, stores, all branch types, jal, jalr, lui, auipc

        # ---- Initialisation ----
        addi  x1,  x0,  10       # x1 = 10
        addi  x2,  x0,  20       # x2 = 20
        addi  x3,  x0, -5        # x3 = -5
        addi  x4,  x0,  0        # x4 = 0  (loop counter)
        addi  x5,  x0,  5        # x5 = 5  (loop limit)
        lui   x6,  1             # x6 = 0x1000 upper
        addi  x6,  x6,  0        # keep x6 = 4096
        addi  x7,  x0,  0xFF     # x7 = 255

        # ---- R-type arithmetic ----
        add   x8,  x1,  x2       # x8 = 30
        sub   x9,  x2,  x1       # x9 = 10
        and   x10, x1,  x7       # x10 = 10 & 0xFF = 10
        or    x11, x1,  x2       # x11 = 30
        xor   x12, x1,  x2       # x12 = 30
        sll   x13, x1,  x5       # x13 = 10 << 5 = 320
        srl   x14, x13, x5       # x14 = 320 >> 5 = 10
        sra   x15, x13, x5       # x15 = 320 >> 5 = 10 (arithmetic)
        slt   x16, x3,  x1       # x16 = 1 (-5 < 10)
        sltu  x17, x1,  x2       # x17 = 1 (10 < 20 unsigned)

        # ---- I-type immediate arithmetic ----
        addi  x18, x1,  7        # x18 = 17
        andi  x19, x1,  0xF      # x19 = 10 & 15 = 10
        ori   x20, x1,  0xF0     # x20 = 10 | 240 = 250
        xori  x21, x1,  0xFF     # x21 = 10 ^ 255 = 245
        slti  x22, x3,  0        # x22 = 1 (-5 < 0)
        sltiu x23, x1,  20       # x23 = 1 (10 < 20)
        slli  x24, x1,  2        # x24 = 40
        srli  x25, x24, 1        # x25 = 20
        srai  x26, x24, 1        # x26 = 20

        # ---- Store to fake stack (x0 as base) ----
        sw    x8,  0(x0)         # mem[0] = 30
        sh    x1,  4(x0)         # mem[4] = 10 (halfword)
        sb    x7,  6(x0)         # mem[6] = 255 (byte)

        # ---- Loads ----
        lw    x27, 0(x0)         # x27 = 30
        lh    x28, 4(x0)         # x28 = 10
        lb    x29, 6(x0)         # x29 = -1 (sign-extended 0xFF)
        lhu   x30, 4(x0)         # x30 = 10 (zero-extended)
        lbu   x31, 6(x0)         # x31 = 255 (zero-extended)

        # ---- Counting loop with all branch types ----
cloop:
        beq   x4, x5, cdone      # if counter == limit, exit
        addi  x4, x4, 1          # counter++
        bne   x4, x5, cskip      # if counter != limit, skip next
        addi  x8, x8, 100        # bonus when near end
cskip:
        blt   x4, x5, cloop      # loop while counter < limit
cdone:

        # ---- Unsigned branch test ----
        bltu  x1, x2, upass      # 10 < 20 unsigned → taken
        addi  x0, x0, 0          # (not reached)
upass:
        bgeu  x2, x1, gpass      # 20 >= 10 → taken
        addi  x0, x0, 0
gpass:
        bge   x2, x1, gepass     # 20 >= 10 signed → taken
        addi  x0, x0, 0
gepass:

        # ---- jal / jalr ----
        jal   x1,  subr          # call subroutine
        addi  x0,  x0, 0         # (return landing)
        add   x0,  x0, x0        # final NOPs
        add   x0,  x0, x0
        add   x0,  x0, x0
        add   x0,  x0, x0

subr:
        addi  x10, x0, 42        # return value
        jalr  x0,  0(x1)         # ret
