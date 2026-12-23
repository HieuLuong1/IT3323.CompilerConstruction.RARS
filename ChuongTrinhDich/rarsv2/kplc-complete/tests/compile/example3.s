.data
I: .space 4
N: .space 4
P: .space 4
Q: .space 4
C: .space 4

.text
.globl main
main:
    la t0, N
    li t1, 1
    sw t1, 0(t0)
    li t1, 4
L3:
    lw t2, 0(t0)
    bgt t2, t1, L4
    la t3, I
    li t4, 1
    sw t4, 0(t3)
    li t4, 4
L5:
    lw t5, 0(t3)
    bgt t5, t4, L6
    li t6, 32
    mv a0, t6
    li a7, 11
    ecall
    lw t5, 0(t3)
    addi t5, t5, 1
    sw t5, 0(t3)
    j L5
L6:
    la t3, C
    addi sp, sp, -4
    sw t3, 0(sp)
    li a7, 12
    ecall
    mv t3, a0
    addi sp, sp, -4
    sw t3, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    la t3, C
    lw t3, 0(t3)
    mv a0, t3
    li a7, 11
    ecall
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L3
L4:
    la t0, P
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 1
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    la t0, Q
    addi sp, sp, -4
    sw t0, 0(sp)
    li t0, 2
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    la t0, N
    li t1, 2
    sw t1, 0(t0)
    li t1, 4
L7:
    lw t2, 0(t0)
    bgt t2, t1, L8
    la t3, I
    addi sp, sp, -4
    sw t3, 0(sp)
    li t3, 0
    addi sp, sp, -4
    sw t3, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    la t3, N
    lw t3, 0(t3)
    la t4, P
    lw t4, 0(t4)
    la t5, Q
    lw t5, 0(t5)
    mv a0, t3
    mv a1, t4
    mv a2, t5
    addi sp, sp, -4
    sw t0, 0(sp)
    addi sp, sp, -4
    sw t1, 0(sp)
    addi sp, sp, -4
    sw t2, 0(sp)
    li t6, 0
    jal ra, HANOI
    lw t2, 0(sp)
    addi sp, sp, 4
    lw t1, 0(sp)
    addi sp, sp, 4
    lw t0, 0(sp)
    addi sp, sp, 4
    li a0, 10
    li a7, 11
    ecall
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L7
L8:
    li a7, 10
    ecall
HANOI:
    addi sp, sp, -32
    sw ra, 20(sp)
    sw s0, 24(sp)
    mv s0, sp
    sw t6, 16(s0)
    sw a0, 0(s0)
    sw a1, 4(s0)
    sw a2, 8(s0)
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    li t1, 0
    beq t0, t1, L1
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    li t1, 1
    sub t0, t0, t1
    mv t1, s0
    addi t1, t1, 4
    lw t1, 0(t1)
    li t2, 6
    mv t3, s0
    addi t3, t3, 4
    lw t3, 0(t3)
    sub t2, t2, t3
    mv t3, s0
    addi t3, t3, 8
    lw t3, 0(t3)
    sub t2, t2, t3
    mv a0, t0
    mv a1, t1
    mv a2, t2
    li t6, 0
    jal ra, HANOI
    la t0, I
    addi sp, sp, -4
    sw t0, 0(sp)
    la t0, I
    lw t0, 0(t0)
    li t1, 1
    add t0, t0, t1
    addi sp, sp, -4
    sw t0, 0(sp)
    lw t1, 0(sp)
    lw t0, 4(sp)
    sw t1, 0(t0)
    addi sp, sp, 8
    li a0, 10
    li a7, 11
    ecall
    la t0, I
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    mv t0, s0
    addi t0, t0, 4
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    mv t0, s0
    addi t0, t0, 8
    lw t0, 0(t0)
    mv a0, t0
    li a7, 1
    ecall
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    li t1, 1
    sub t0, t0, t1
    li t1, 6
    mv t2, s0
    addi t2, t2, 4
    lw t2, 0(t2)
    sub t1, t1, t2
    mv t2, s0
    addi t2, t2, 8
    lw t2, 0(t2)
    sub t1, t1, t2
    mv t2, s0
    addi t2, t2, 8
    lw t2, 0(t2)
    mv a0, t0
    mv a1, t1
    mv a2, t2
    li t6, 0
    jal ra, HANOI
L1:
    lw ra, 20(s0)
    lw t0, 24(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
