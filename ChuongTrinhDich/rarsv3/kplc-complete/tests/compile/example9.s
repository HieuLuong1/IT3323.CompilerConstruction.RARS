.data
N: .space 4
S: .space 4
T: .space 4

.text
.globl main
main:
    li a7, 5
    ecall
    mv t0, a0
    la t1, T
    sw t0, 0(t1)
    li a7, 5
    ecall
    mv t0, a0
    la t1, N
    sw t0, 0(t1)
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
    li t0, 0
    sw t0, 8(s0)
    mv t0, s0
    addi t0, t0, 4
    li t1, 1
    sw t1, 0(t0)
    lw t1, 0(s0)
L1:
    lw t2, 0(t0)
    bgt t2, t1, L2
    lw t3, 8(s0)
    lw t4, 4(s0)
    add t3, t3, t4
    sw t3, 8(s0)
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L1
L2:
    lw t0, 8(s0)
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
    lw t1, 8(s0)
    la t2, T
    lw t2, 0(t2)
    add t1, t1, t2
    sw t1, 0(t0)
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
    lw t0, 0(s0)
    mv a0, t0
    mv t6, s0
    lw t6, 16(t6)
    jal ra, PSUM1
    mv t0, s0
    addi t0, t0, 4
    lw t0, 0(t0)
    li t1, 0
    sw t1, 0(t0)
    mv t0, s0
    addi t0, t0, 8
    li t1, 1
    sw t1, 0(t0)
    lw t1, 0(s0)
L3:
    lw t2, 0(t0)
    bgt t2, t1, L4
    mv t3, s0
    addi t3, t3, 4
    lw t3, 0(t3)
    lw t4, 4(s0)
    lw t4, 0(t4)
    lw t5, 8(s0)
    add t4, t4, t5
    sw t4, 0(t3)
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L3
L4:
    mv t0, s0
    addi t0, t0, 4
    lw t0, 0(t0)
    lw t1, 4(s0)
    lw t1, 0(t1)
    la t2, T
    lw t2, 0(t2)
    add t1, t1, t2
    sw t1, 0(t0)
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
    lw t0, 0(s0)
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
