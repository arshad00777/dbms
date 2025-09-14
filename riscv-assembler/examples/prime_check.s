# Prime check: input n in a0, returns 1 in a0 if prime, else 0
start:
    addi t0, x0, 2
    blt  a0, t0, not_prime   # n < 2
    addi t1, x0, 2           # divisor
    addi t2, a0, 0           # limit = n
loop:
    mul  t3, t1, t1
    bge  t3, t2, is_prime    # if d*d >= n
    addi t4, x0, 0
    remu t4, a0, t1          # remainder
    beq  t4, x0, not_prime
    addi t1, t1, 1
    jal  x0, loop
is_prime:
    addi a0, x0, 1
    jal  x0, done
not_prime:
    addi a0, x0, 0
done:
    nop

