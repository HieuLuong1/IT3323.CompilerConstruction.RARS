.data
N: .space 4

.text
.globl main
main:
    la t0, N
    li t1, 1
    sw t1, 0(t0)
    li t1, 7
L1:
    lw t2, 0(t0)
    bgt t2, t1, L2
    li a0, 10
    li a7, 11
    ecall
    la t3, N
    lw t3, 0(t3)
    mv a0, t3
    li a7, 1
    ecall
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L1
L2:
    li a7, 10
    ecall
