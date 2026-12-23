.data
N: .space 4

.text
.globl main
main:
    la t0, N
    addi sp, sp, -4
    sw t0, 0(sp)
    li a7, 5
    ecall
    mv t0, a0
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    la t0, N
    addi sp, sp, -4
    sw t0, 0(sp)
    la t0, N
    lw t0, 0(t0)
    li t1, 0
    blt t0, t1, L1
    la t0, N
    lw t0, 0(t0)
    j L2
L1:
    la t0, N
    lw t0, 0(t0)
    neg t0, t0
L2:
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    la t0, N
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    li a7, 10
    ecall
