.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L14
j L2
L2:
addi sp, sp, -20
mv s0, sp
mv t0, s0
lw t0, 24(t0)
mv t1, s0
addi t1, t1, 4
sw t0, 0(t1)
mv t0, s0
lw t0, 28(t0)
mv t1, s0
addi t1, t1, 12
sw t0, 0(t1)
mv t0, s0
lw t0, 32(t0)
mv t1, s0
addi t1, t1, 16
sw t0, 0(t1)
lw a0, 0(s0)
addi sp, s0, 20
ret
L14:
addi sp, sp, -16
mv s0, sp
li a7, 10
ecall
