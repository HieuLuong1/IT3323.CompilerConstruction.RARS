.data
V1: .space 4
V2: .space 400

.text
.globl main
main:
    li t0, 10
    mv a0, t0
    jal ra, P
    li a7, 10
    ecall
F:
    addi sp, sp, -32
    sw ra, 12(sp)
    sw s0, 16(sp)
    mv s0, sp
    sw a0, 0(s0)
    sw a1, 4(s0)
    addi t0, s0, 8
    li t1, 10
    sw t1, 0(t0)
    addi t0, s0, 8
    lw a0, 0(t0)
    lw ra, 12(s0)
    lw t0, 16(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
P:
    addi sp, sp, -64
    sw ra, 52(sp)
    sw s0, 56(sp)
    mv s0, sp
    sw a0, 0(s0)
    addi t0, s0, 44
    li t1, 97
    sw t1, 0(t0)
    addi t0, s0, 0
    li t1, 10
    addi t2, s0, 44
    mv a0, t1
    mv a1, t2
    addi sp, sp, -4
    sw t0, 0(sp)
    jal ra, F
    mv t1, a0
    lw t0, 0(sp)
    addi sp, sp, 4
    sw t1, 0(t0)
    lw ra, 52(s0)
    lw t0, 56(s0)
    addi sp, sp, 64
    mv s0, t0
    ret
