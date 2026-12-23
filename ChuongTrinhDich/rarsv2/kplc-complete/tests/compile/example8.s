.data
N: .space 4
M: .space 4
P: .space 4
A: .space 4000
I: .space 4
J: .space 4
K: .space 4
S: .space 4

.text
.globl main
main:
    la t0, M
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
    la t0, P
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
    la t0, I
    li t1, 0
    sw t1, 0(t0)
    la t1, M
    lw t1, 0(t1)
    li t2, 1
    sub t1, t1, t2
L1:
    lw t2, 0(t0)
    bgt t2, t1, L2
    la t3, J
    li t4, 0
    sw t4, 0(t3)
    la t4, N
    lw t4, 0(t4)
    li t5, 1
    sub t4, t4, t5
L3:
    lw t5, 0(t3)
    bgt t5, t4, L4
    la t6, K
    li s1, 0
    sw s1, 0(t6)
    la s1, P
    lw s1, 0(s1)
    li s2, 1
    sub s1, s1, s2
L5:
    lw s2, 0(t6)
    bgt s2, s1, L6
    la s3, A
    la s4, I
    lw s4, 0(s4)
    li s5, 400
    mul s4, s4, s5
    add s3, s3, s4
    la s4, J
    lw s4, 0(s4)
    li s5, 40
    mul s4, s4, s5
    add s3, s3, s4
    la s4, K
    lw s4, 0(s4)
    li s5, 4
    mul s4, s4, s5
    add s3, s3, s4
    addi sp, sp, -4
    sw s3, 0(sp)
    li a7, 5
    ecall
    mv s3, a0
    addi sp, sp, -4
    sw s3, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    lw s2, 0(t6)
    addi s2, s2, 1
    sw s2, 0(t6)
    j L5
L6:
    lw t5, 0(t3)
    addi t5, t5, 1
    sw t5, 0(t3)
    j L3
L4:
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L1
L2:
    la t0, S
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 0
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    la t0, I
    li t1, 0
    sw t1, 0(t0)
    la t1, M
    lw t1, 0(t1)
    li t2, 1
    sub t1, t1, t2
L7:
    lw t2, 0(t0)
    bgt t2, t1, L8
    la t3, J
    li t4, 0
    sw t4, 0(t3)
    la t4, N
    lw t4, 0(t4)
    li t5, 1
    sub t4, t4, t5
L9:
    lw t5, 0(t3)
    bgt t5, t4, L10
    la t6, K
    li s1, 0
    sw s1, 0(t6)
    la s1, P
    lw s1, 0(s1)
    li s2, 1
    sub s1, s1, s2
L11:
    lw s2, 0(t6)
    bgt s2, s1, L12
    la s3, S
    addi sp, sp, -4
    sw s3, 0(sp)
    la s3, S
    lw s3, 0(s3)
    la s4, A
    la s5, I
    lw s5, 0(s5)
    li s6, 400
    mul s5, s5, s6
    add s4, s4, s5
    la s5, J
    lw s5, 0(s5)
    li s6, 40
    mul s5, s5, s6
    add s4, s4, s5
    la s5, K
    lw s5, 0(s5)
    li s6, 4
    mul s5, s5, s6
    add s4, s4, s5
    lw s4, 0(s4)
    add s3, s3, s4
    addi sp, sp, -4
    sw s3, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    lw s2, 0(t6)
    addi s2, s2, 1
    sw s2, 0(t6)
    j L11
L12:
    lw t5, 0(t3)
    addi t5, t5, 1
    sw t5, 0(t3)
    j L9
L10:
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L7
L8:
    la t0, S
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    li a7, 10
    ecall
