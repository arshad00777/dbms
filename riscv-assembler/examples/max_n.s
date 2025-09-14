# Max of N numbers: expects N in a0, base address in a1 (array of 32-bit), returns max in a0
start:
    beq  a0, x0, done     # if N==0, return 0
    lw   s0, 0(a1)        # max = arr[0]
    addi a1, a1, 4
    addi s1, x0, 1        # i = 1
loop:
    beq  s1, a0, done
    lw   t0, 0(a1)
    blt  t0, s0, skip
    addi s0, t0, 0
skip:
    addi a1, a1, 4
    addi s1, s1, 1
    jal  x0, loop
done:
    addi a0, s0, 0
    nop

