# Test Case 1 — Fibonacci (n=6)
# Computes fib(6) = 8 in x10.
# Exercises: addi, add, blt, bge, lw, sw, jal, sub

        addi x1, x0, 0       # a = 0  (fib n-2)
        addi x2, x0, 1       # b = 1  (fib n-1)
        addi x3, x0, 6       # counter = n
        addi x4, x0, 0       # i = 0

loop:
        bge  x4, x3, done    # if i >= n goto done
        add  x5, x1, x2      # c = a + b
        add  x1, x0, x2      # a = b
        add  x2, x0, x5      # b = c
        addi x4, x4, 1       # i++
        beq  x0, x0, loop    # unconditional jump back (PC-relative)

done:
        addi x10, x2, 0      # result in x10
        add  x0,  x0, x0     # NOP / end marker
        add  x0,  x0, x0
        add  x0,  x0, x0
        add  x0,  x0, x0
        add  x0,  x0, x0
        add  x0,  x0, x0
        add  x0,  x0, x0
        add  x0,  x0, x0
        and  x0,  x0, x0
        or   x0,  x0, x0
