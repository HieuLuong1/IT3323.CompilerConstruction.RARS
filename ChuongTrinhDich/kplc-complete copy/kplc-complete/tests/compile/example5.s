.data

.text
.globl main
main:
    li a7, 10
    ecall
F:
    addi sp, sp, -16
    sw ra, 8(sp)
    sw s0, 12(sp)
    mv s0, sp
    sw a0, 0(s0)
    addi t0, s0, 4
    lw a0, 0(t0)
    lw ra, 8(s0)
    lw t0, 12(s0)
    addi sp, sp, 16
    mv s0, t0
    ret
