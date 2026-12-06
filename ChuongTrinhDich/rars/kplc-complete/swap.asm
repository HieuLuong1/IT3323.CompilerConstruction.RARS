.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L1
L1:
li t6, -40
add sp, sp, t6
mv s0, sp
mv t0, s0
li t6, 16
add t0, t0, t6
mv t1, s0
li t6, 24
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 20
add t0, t0, t6
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
li t0, 1
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
li t0, 2
mv t1, s0
li t6, 36
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 24
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 36
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 16
add t0, t0, t6
mv t1, s0
li t6, 24
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 20
add t0, t0, t6
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 16
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 36
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 24
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 36
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 16
add t6, t0, t6
lw t0, 0(t6)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
li a7, 1
ecall
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
li a7, 10
ecall
