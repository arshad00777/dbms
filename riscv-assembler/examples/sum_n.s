# Sum of N numbers: expects N in a0, base address in a1 (array of 32-bit), returns sum in a0
start:
    addi s0, x0, 0       # sum = 0
    addi s1, x0, 0       # i = 0
loop:
    beq  s1, a0, done
    lw   t0, 0(a1)
    add  s0, s0, t0
    addi a1, a1, 4
    addi s1, s1, 1
    jal  x0, loop
done:
    addi a0, s0, 0
    nop

