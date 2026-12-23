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
    li t1, 10
    sw t1, 0(t0)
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
    li t0, 97
    sw t0, 44(s0)
    mv t0, s0
    addi t0, t0, 0
    li t1, 10
    mv t2, s0
    addi t2, t2, 44
    mv a0, t1
    mv a1, t2
    addi sp, sp, -4
    sw t0, 0(sp)
    li t6, 0
    jal ra, F
    mv t1, a0
    lw t0, 0(sp)
    addi sp, sp, 4
    sw t1, 0(t0)
    lw ra, 56(s0)
    lw t0, 60(s0)
    addi sp, sp, 64
    mv s0, t0
    ret
