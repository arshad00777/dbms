# Factorial: input n in a0, returns fact(n) in a0
start:
    addi s0, x0, 1    # result = 1
    addi s1, x0, 1    # i = 1
loop:
    beq  s1, a0, done
    addi s1, s1, 1
    mul  s0, s0, s1
    jal  x0, loop
done:
    addi a0, s0, 0
    nop

