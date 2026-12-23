.data
A: .space 40
N: .space 4
CH: .space 4

.text
.globl main
main:
    li t0, 121
    la t1, CH
    sw t0, 0(t1)
L7:
    la t0, CH
    lw t0, 0(t0)
    li t1, 121
    bne t0, t1, L8
    li t6, 0
    jal ra, INPUT
    li t6, 0
    jal ra, OUTPUT
    li t6, 0
    jal ra, TOTAL
    mv t0, a0
    mv a0, t0
    li a7, 1
    ecall
    li a7, 12
    ecall
    mv t0, a0
    la t1, CH
    sw t0, 0(t1)
    j L7
L8:
    li a7, 10
    ecall
INPUT:
    addi sp, sp, -32
    sw ra, 16(sp)
    sw s0, 20(sp)
    mv s0, sp
    sw t6, 12(s0)
    la t0, N
    li a7, 5
    ecall
    mv t1, a0
    sw t1, 0(t0)
    mv t0, s0
    addi t0, t0, 0
    li t1, 0
    sw t1, 0(t0)
    la t1, N
    lw t1, 0(t1)
    li t2, 1
    sub t1, t1, t2
L1:
    lw t2, 0(t0)
    bgt t2, t1, L2
    la t3, A
    lw t4, 0(s0)
    li t5, 4
    mul t4, t4, t5
    add t3, t3, t4
    li a7, 5
    ecall
    mv t4, a0
    sw t4, 0(t3)
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L1
L2:
    lw ra, 16(s0)
    lw t0, 20(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
OUTPUT:
    addi sp, sp, -32
    sw ra, 12(sp)
    sw s0, 16(sp)
    mv s0, sp
    sw t6, 8(s0)
    mv t0, s0
    addi t0, t0, 0
    li t1, 0
    sw t1, 0(t0)
    la t1, N
    lw t1, 0(t1)
    li t2, 1
    sub t1, t1, t2
L3:
    lw t2, 0(t0)
    bgt t2, t1, L4
    la t3, A
    lw t4, 0(s0)
    li t5, 4
    mul t4, t4, t5
    add t3, t3, t4
    lw t3, 0(t3)
    mv a0, t3
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L3
L4:
    lw ra, 12(s0)
    lw t0, 16(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
TOTAL:
    addi sp, sp, -32
    sw ra, 16(sp)
    sw s0, 20(sp)
    mv s0, sp
    sw t6, 12(s0)
    li t0, 0
    sw t0, 4(s0)
    li t0, 0
    sw t0, 0(s0)
L5:
    lw t0, 0(s0)
    la t1, N
    lw t1, 0(t1)
    bge t0, t1, L6
    lw t0, 4(s0)
    la t1, A
    lw t2, 0(s0)
    li t3, 4
    mul t2, t2, t3
    add t1, t1, t2
    lw t1, 0(t1)
    add t0, t0, t1
    sw t0, 4(s0)
    lw t0, 0(s0)
    li t1, 1
    add t0, t0, t1
    sw t0, 0(s0)
    j L5
L6:
    mv t0, s0
    addi t0, t0, 8
    lw t1, 4(s0)
    sw t1, 0(t0)
    mv t0, s0
    addi t0, t0, 8
    lw a0, 0(t0)
    lw ra, 16(s0)
    lw t0, 20(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
