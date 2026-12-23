.data
A: .space 4
B: .space 4

.text
.globl main
main:
    la t0, A
    addi sp, sp, -4
    sw t0, 0(sp)
    la t0, B
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 2
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 4(sp)
    lw t0, 12(sp)
    sw t1, 0(t0)
    lw t1, 0(sp)
    lw t0, 8(sp)
    sw t1, 0(t0)
    addi sp, sp, 16
    la t0, A
    addi sp, sp, -4
    sw t0, 0(sp)
    la t0, B
    addi sp, sp, -4
    sw t0, 0(sp)
    la t0, B
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
    la t0, A
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 4(sp)
    lw t0, 12(sp)
    sw t1, 0(t0)
    lw t1, 0(sp)
    lw t0, 8(sp)
    sw t1, 0(t0)
    addi sp, sp, 16
    la t0, A
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    la t0, B
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
