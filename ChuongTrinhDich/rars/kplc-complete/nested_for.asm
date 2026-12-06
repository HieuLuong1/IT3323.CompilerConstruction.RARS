.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L1
L1:
addi sp, sp, -24
mv s0, sp
mv t0, s0
addi t0, t0, 16
li t1, 1
sw t1, 0(t0)
addi sp, sp, -4
sw t0, 0(sp)
li t0, 3
addi sp, sp, -4
sw t0, 0(sp)
L11:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L67
mv t0, s0
addi t0, t0, 20
li t1, 1
sw t1, 0(t0)
addi sp, sp, -4
sw t0, 0(sp)
li t0, 2
addi sp, sp, -4
sw t0, 0(sp)
L28:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L57
mv t0, s0
lw t0, 16(t0)
addi sp, sp, -4
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
li a7, 1
ecall
mv t0, s0
lw t0, 20(t0)
addi sp, sp, -4
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
li a7, 1
ecall
li a0, 10
li a7, 11
ecall
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L28
L57:
addi sp, sp, 8
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L11
L67:
addi sp, sp, 8
li a7, 10
ecall
