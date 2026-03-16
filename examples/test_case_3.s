# Test Case 3 — 120+ line RV32I stress test
# Includes: insertion sort, array operations, subroutine calls,
#           all branch types, all load/store widths, all arithmetic ops.

        # ---- Setup ----
        addi  x1,  x0,  0         # x1  = base address (0)
        addi  x2,  x0,  8         # x2  = array length
        addi  x3,  x0,  0         # x3  = general 0
        addi  x4,  x0,  1         # x4  = constant 1
        addi  x5,  x0, -1         # x5  = -1
        lui   x6,  0              # x6  = 0 (upper immediate)
        addi  x7,  x0,  0xFF      # x7  = 255

        # ---- Initialise array at addresses 0..31 (8 words) ----
        addi  x10, x0,  5
        sw    x10, 0(x1)
        addi  x10, x0,  3
        sw    x10, 4(x1)
        addi  x10, x0,  8
        sw    x10, 8(x1)
        addi  x10, x0,  1
        sw    x10, 12(x1)
        addi  x10, x0,  9
        sw    x10, 16(x1)
        addi  x10, x0,  2
        sw    x10, 20(x1)
        addi  x10, x0,  7
        sw    x10, 24(x1)
        addi  x10, x0,  4
        sw    x10, 28(x1)

        # ---- Insertion Sort ----
        # i = 1
        addi  x20, x0,  1         # i = 1

isort_outer:
        bge   x20, x2, isort_done # if i >= n, done

        # key = arr[i]
        slli  x21, x20, 2         # byte offset = i * 4
        add   x22, x1,  x21       # addr of arr[i]
        lw    x23, 0(x22)         # key = arr[i]

        # j = i - 1
        addi  x24, x20, -1        # j = i-1

isort_inner:
        blt   x24, x3, isort_insert # if j < 0, insert

        # load arr[j]
        slli  x25, x24, 2
        add   x26, x1,  x25
        lw    x27, 0(x26)         # arr[j]

        blt   x27, x23, isort_insert # if arr[j] <= key, insert

        # arr[j+1] = arr[j]
        addi  x28, x26, 4
        sw    x27, 0(x28)

        addi  x24, x24, -1        # j--
        beq   x0,  x0, isort_inner

isort_insert:
        # arr[j+1] = key
        addi  x29, x24, 1         # j+1
        slli  x30, x29, 2
        add   x31, x1,  x30
        sw    x23, 0(x31)

        addi  x20, x20, 1         # i++
        beq   x0,  x0, isort_outer

isort_done:

        # ---- Verify sorted: compare each adjacent pair ----
        addi  x20, x0,  0         # index = 0
        addi  x21, x0,  7         # limit = n-1

verify_loop:
        bge   x20, x21, verify_ok
        slli  x22, x20, 2
        add   x22, x1,  x22
        lw    x23, 0(x22)         # arr[i]
        lw    x24, 4(x22)         # arr[i+1]
        blt   x24, x23, verify_fail
        addi  x20, x20, 1
        beq   x0,  x0, verify_loop

verify_ok:
        addi  x10, x0,  1         # return 1 (success)
        beq   x0,  x0, end

verify_fail:
        addi  x10, x0,  0         # return 0 (failure)

end:
        # ---- R-type coverage ----
        add   x11, x10, x4
        sub   x12, x11, x4
        and   x13, x10, x7
        or    x14, x10, x7
        xor   x15, x14, x7
        slt   x16, x5,  x4        # -1 < 1 = true
        sltu  x17, x3,  x4        # 0 < 1 = true
        sll   x18, x4,  x4        # 1 << 1 = 2
        srl   x19, x18, x4        # 2 >> 1 = 1
        sra   x20, x5,  x4        # -1 >> 1 = -1 (arithmetic)

        # ---- I-type coverage ----
        addi  x11, x10, 10
        andi  x11, x11, 0x0F
        ori   x11, x11, 0xF0
        xori  x11, x11, 0xFF
        slti  x12, x5,  0          # -1 < 0
        sltiu x12, x3,  1          # 0 < 1
        slli  x13, x4,  3          # 1 << 3 = 8
        srli  x13, x13, 1          # 8 >> 1 = 4
        srai  x13, x13, 1          # 4 >> 1 = 2 (arithmetic)

        # ---- Load / store width coverage ----
        addi  x14, x0,  0x7F       # 127
        sb    x14, 32(x0)
        lb    x15, 32(x0)          # sign-extended = 127
        lbu   x16, 32(x0)          # zero-extended = 127

        addi  x14, x0,  0x7FFF    # 32767 (but truncated to 12-bit imm: actually 2047)
        sh    x14, 34(x0)
        lh    x15, 34(x0)
        lhu   x16, 34(x0)

        # ---- Subroutine call / return ----
        jal   x1, compute_max
        addi  x0, x0, 0            # landing after return

        # ---- Unsigned branches ----
        addi  x2, x0,  100
        addi  x3, x0,  200
        bltu  x2, x3, upass2
        addi  x0, x0,  0
upass2:
        bgeu  x3, x2, upass3
        addi  x0, x0,  0
upass3:
        bge   x3, x2, signed_ok
        addi  x0, x0,  0
signed_ok:
        blt   x2, x3, lt_ok
        addi  x0, x0,  0
lt_ok:
        bne   x2, x3, ne_ok
        addi  x0, x0,  0
ne_ok:
        # end of program
        add   x0, x0, x0
        add   x0, x0, x0
        add   x0, x0, x0

# ---- Subroutine: compute_max(arr, n) returns max in x10 ----
compute_max:
        lw    x10, 0(x1)           # max = arr[0]
        addi  x20, x0,  1         # i = 1
cm_loop:
        bge   x20, x2, cm_done
        slli  x21, x20, 2
        add   x22, x1, x21
        lw    x23, 0(x22)
        bge   x10, x23, cm_skip
        add   x10, x0,  x23        # max = arr[i]
cm_skip:
        addi  x20, x20, 1
        beq   x0,  x0, cm_loop
cm_done:
        jalr  x0, 0(x1)            # return (x1 = return addr from jal)
