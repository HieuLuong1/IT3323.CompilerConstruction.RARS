.data

.text
.globl main
main:
    li a7, 10
    ecall
F:
    addi sp, sp, -32
    sw ra, 12(sp)
    sw s0, 16(sp)
    mv s0, sp
    sw t6, 8(s0)
    sw a0, 0(s0)
    mv t0, s0
    addi t0, t0, 4
    lw a0, 0(t0)
    lw ra, 12(s0)
    lw t0, 16(s0)
    addi sp, sp, 32
    mv s0, t0
    ret
