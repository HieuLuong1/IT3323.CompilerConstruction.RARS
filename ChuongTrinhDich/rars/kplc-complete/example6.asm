.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L66
L1:
j L2
L2:
addi sp, sp, -32
mv s0, sp
mv t0, s0
lw t0, 36(t0)
mv t1, s0
addi t1, t1, 4
sw t0, 0(t1)
mv t0, s0
lw t0, 40(t0)
mv t1, s0
addi t1, t1, 12
sw t0, 0(t1)
mv t0, s0
lw t0, 48(t0)
mv t1, s0
addi t1, t1, 16
sw t0, 0(t1)
mv t0, s0
lw t0, 44(t0)
mv t1, s0
addi t1, t1, 20
sw t0, 0(t1)
mv t0, s0
addi t0, t0, 0
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
li t0, 10
mv t1, s0
addi t1, t1, 28
sw t0, 0(t1)
mv t0, s0
lw t0, 24(t0)
mv t1, s0
lw t1, 28(t1)
sw t1, 0(t0)
lw a0, 0(s0)
addi sp, s0, 32
ret
L26:
j L27
L27:
addi sp, sp, -72
mv s0, sp
mv t0, s0
lw t0, 76(t0)
mv t1, s0
addi t1, t1, 4
sw t0, 0(t1)
mv t0, s0
lw t0, 80(t0)
mv t1, s0
addi t1, t1, 12
sw t0, 0(t1)
mv t0, s0
lw t0, 84(t0)
mv t1, s0
addi t1, t1, 16
sw t0, 0(t1)
mv t0, s0
addi t0, t0, 60
mv t1, s0
addi t1, t1, 64
sw t0, 0(t1)
li t0, 97
mv t1, s0
addi t1, t1, 68
sw t0, 0(t1)
mv t0, s0
lw t0, 64(t0)
mv t1, s0
lw t1, 68(t1)
sw t1, 0(t0)
mv t0, s0
addi t0, t0, 16
mv t1, s0
addi t1, t1, 64
sw t0, 0(t1)
addi sp, sp, -4
li t1, 10
addi sp, sp, -4
sw t1, 0(sp)
mv t1, s0
addi t1, t1, 60
addi sp, sp, -4
sw t1, 0(sp)
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
lw a1, 12(a1)
sw a1, 8(sp)
jal ra, L1
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
mv t0, a0
addi sp, sp, 12
mv t1, s0
addi t1, t1, 68
sw t0, 0(t1)
mv t0, s0
lw t0, 64(t0)
mv t1, s0
lw t1, 68(t1)
sw t1, 0(t0)
addi sp, s0, 72
ret
L66:
addi sp, sp, -420
mv s0, sp
li t0, 10
addi sp, sp, -4
sw t0, 0(sp)
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
sw a1, 8(sp)
jal ra, L26
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
addi sp, sp, 4
li a7, 10
ecall
