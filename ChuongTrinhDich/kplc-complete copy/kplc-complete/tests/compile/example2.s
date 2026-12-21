.data
N: .space 4

.text
.globl main
main:
    la t0, N
    li t1, 1
    sw t1, 0(t0)
    li t1, 7
L3:
    lw t2, 0(t0)
    bgt t2, t1, L4
    li a0, 10
    li a7, 11
    ecall
    la t3, N
    lw t3, 0(t3)
    mv a0, t3
    addi sp, sp, -4
    sw t0, 0(sp)
    addi sp, sp, -4
    sw t1, 0(sp)
    addi sp, sp, -4
    sw t2, 0(sp)
    jal ra, F
    mv t3, a0
    lw t2, 0(sp)
    addi sp, sp, 4
    lw t1, 0(sp)
    addi sp, sp, 4
    lw t0, 0(sp)
    addi sp, sp, 4
    mv a0, t3
    li a7, 1
    ecall
    lw t2, 0(t0)
    addi t2, t2, 1
    sw t2, 0(t0)
    j L3
L4:
    li a7, 10
    ecall
F:
    addi sp, sp, -16
    sw ra, 8(sp)
    sw s0, 12(sp)
    mv s0, sp
    sw a0, 0(s0)
    addi t0, s0, 0
    lw t0, 0(t0)
    li t1, 0
    bne t0, t1, L1
    addi t0, s0, 4
    li t1, 1
    sw t1, 0(t0)
    j L2
L1:
    addi t0, s0, 4
    addi t1, s0, 0
    lw t1, 0(t1)
    addi t2, s0, 0
    lw t2, 0(t2)
    li t3, 1
    sub t2, t2, t3
    mv a0, t2
    addi sp, sp, -4
    sw t0, 0(sp)
    addi sp, sp, -4
    sw t1, 0(sp)
    jal ra, F
    mv t2, a0
    lw t1, 0(sp)
    addi sp, sp, 4
    lw t0, 0(sp)
    addi sp, sp, 4
    mul t1, t1, t2
    sw t1, 0(t0)
L2:
    addi t0, s0, 4
    lw a0, 0(t0)
    lw ra, 8(s0)
    lw t0, 12(s0)
    addi sp, sp, 16
    mv s0, t0
    ret
