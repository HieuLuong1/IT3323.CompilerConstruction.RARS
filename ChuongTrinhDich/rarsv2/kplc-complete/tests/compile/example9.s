.data
N: .space 4
S: .space 4
T: .space 4

.text
.globl main
main:
    la t0, T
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
    lw t0, 0(t0)
    mv a0, t0
    li t6, 0
    jal ra, FSUM
    mv t0, a0
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    li a7, 10
    ecall
PSUM1:
    addi sp, sp, -32
    sw ra, 20(sp)
    sw s0, 24(sp)
    mv s0, sp
    sw t6, 16(s0)
    sw a0, 0(s0)
    mv t0, s0
    addi t0, t0, 8
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    mv t0, s0
    addi t0, t0, 4
    li t1, 1
    sw t1, 0(t0)
    mv t1, s0
    addi t1, t1, 0
    lw t1, 0(t1)
L1:
    lw t2, 0(t0)
    bgt t2, t1, L2
    mv t3, s0
    addi t3, t3, 8
    addi sp, sp, -4
    sw t3, 0(sp)
    mv t3, s0
    addi t3, t3, 8
    lw t3, 0(t3)
    mv t4, s0
    addi t4, t4, 4
    lw t4, 0(t4)
    add t3, t3, t4
    addi sp, sp, -4
    sw t3, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L1
L2:
    mv t0, s0
    addi t0, t0, 8
    lw t0, 0(t0)
    la t1, T
    lw t1, 0(t1)
    add t0, t0, t1
    mv a0, t0
    li a7, 1
    ecall
    li a0, 10
    li a7, 11
    ecall
    mv t0, s0
    lw t0, 16(t0)
    addi t0, t0, 8
    addi sp, sp, -4
    sw t0, 0(sp)
    mv t0, s0
    addi t0, t0, 8
    lw t0, 0(t0)
    la t1, T
    lw t1, 0(t1)
    add t0, t0, t1
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    lw ra, 20(s0)
    lw t0, 24(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
PSUM2:
    addi sp, sp, -32
    sw ra, 20(sp)
    sw s0, 24(sp)
    mv s0, sp
    sw t6, 16(s0)
    sw a0, 0(s0)
    sw a1, 4(s0)
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    mv a0, t0
    mv t6, s0
    lw t6, 16(t6)
    jal ra, PSUM1
    mv t0, s0
    addi t0, t0, 4
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    mv t0, s0
    addi t0, t0, 8
    li t1, 1
    sw t1, 0(t0)
    mv t1, s0
    addi t1, t1, 0
    lw t1, 0(t1)
L3:
    lw t2, 0(t0)
    bgt t2, t1, L4
    mv t3, s0
    addi t3, t3, 4
    lw t3, 0(t3)
    addi sp, sp, -4
    sw t3, 0(sp)
    mv t3, s0
    addi t3, t3, 4
    lw t3, 0(t3)
    lw t3, 0(t3)
    mv t4, s0
    addi t4, t4, 8
    lw t4, 0(t4)
    add t3, t3, t4
    addi sp, sp, -4
    sw t3, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L3
L4:
    mv t0, s0
    addi t0, t0, 4
    lw t0, 0(t0)
    addi sp, sp, -4
    sw t0, 0(sp)
    mv t0, s0
    addi t0, t0, 4
    lw t0, 0(t0)
    lw t0, 0(t0)
    la t1, T
    lw t1, 0(t1)
    add t0, t0, t1
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    lw ra, 20(s0)
    lw t0, 24(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
FSUM:
    addi sp, sp, -32
    sw ra, 16(sp)
    sw s0, 20(sp)
    mv s0, sp
    sw t6, 12(s0)
    sw a0, 0(s0)
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    mv t1, s0
    addi t1, t1, 4
    mv a0, t0
    mv a1, t1
    mv t6, s0
    jal ra, PSUM2
    mv t0, s0
    addi t0, t0, 8
    lw a0, 0(t0)
    lw ra, 16(s0)
    lw t0, 20(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
