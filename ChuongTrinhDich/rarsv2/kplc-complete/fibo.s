.data
N: .space 4

.text
.globl main
main:
    li t0, 5
    mv a0, t0
    li t6, 0
    jal ra, FIBO
    mv t0, a0
    mv a0, t0
    li a7, 1
    ecall
    li a7, 10
    ecall
FIBO:
    addi sp, sp, -32
    sw ra, 12(sp)
    sw s0, 16(sp)
    mv s0, sp
    sw t6, 8(s0)
    sw a0, 0(s0)
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    li t1, 0
    bne t0, t1, L1
    mv t0, s0
    addi t0, t0, 4
    li t1, 0
    sw t1, 0(t0)
L1:
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    li t1, 1
    bne t0, t1, L3
    mv t0, s0
    addi t0, t0, 4
    li t1, 1
    sw t1, 0(t0)
L3:
    mv t0, s0
    addi t0, t0, 0
    lw t0, 0(t0)
    li t1, 1
    ble t0, t1, L5
    mv t0, s0
    addi t0, t0, 4
    mv t1, s0
    addi t1, t1, 0
    lw t1, 0(t1)
    li t2, 1
    sub t1, t1, t2
    mv a0, t1
    addi sp, sp, -4
    sw t0, 0(sp)
    li t6, 0
    jal ra, FIBO
    mv t1, a0
    lw t0, 0(sp)
    addi sp, sp, 4
    mv t2, s0
    addi t2, t2, 0
    lw t2, 0(t2)
    li t3, 2
    sub t2, t2, t3
    mv a0, t2
    addi sp, sp, -4
    sw t0, 0(sp)
    addi sp, sp, -4
    sw t1, 0(sp)
    li t6, 0
    jal ra, FIBO
    mv t2, a0
    lw t1, 0(sp)
    addi sp, sp, 4
    lw t0, 0(sp)
    addi sp, sp, 4
    add t1, t1, t2
    sw t1, 0(t0)
L5:
    mv t0, s0
    addi t0, t0, 4
    lw a0, 0(t0)
    lw ra, 12(s0)
    lw t0, 16(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
