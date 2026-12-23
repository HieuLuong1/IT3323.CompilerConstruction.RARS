.data
V1: .space 4
V2: .space 400

.text
.globl main
main:
    li t0, 10
    mv a0, t0
    li t6, 0
    jal ra, P
    li a7, 10
    ecall
F:
    addi sp, sp, -32
    sw ra, 16(sp)
    sw s0, 20(sp)
    mv s0, sp
    sw t6, 12(s0)
    sw a0, 0(s0)
    sw a1, 4(s0)
    mv t0, s0
    addi t0, t0, 8
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 10
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    mv t0, s0
    addi t0, t0, 8
    lw a0, 0(t0)
    lw ra, 16(s0)
    lw t0, 20(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
P:
    addi sp, sp, -64
    sw ra, 56(sp)
    sw s0, 60(sp)
    mv s0, sp
    sw t6, 52(s0)
    sw a0, 0(s0)
    mv t0, s0
    addi t0, t0, 44
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 97
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    mv t0, s0
    addi t0, t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 10
    mv t1, s0
    addi t1, t1, 44
    mv a0, t0
    mv a1, t1
    li t6, 0
    jal ra, F
    mv t0, a0
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    lw ra, 56(s0)
    lw t0, 60(s0)
    addi sp, sp, 64
    mv s0, t0
    ret
