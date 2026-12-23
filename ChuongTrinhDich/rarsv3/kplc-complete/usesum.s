.data
X: .space 4

.text
.globl main
main:
    la t0, X
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 1
    li t1, 2
    add t0, t0, t1
    li t1, 3
    add t0, t0, t1
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    la t0, X
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
