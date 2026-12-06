.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L44
L1:
j L2
L2:
addi sp, sp, -28
mv s0, sp
lw t0, 36(s0)
addi t1, s0, 16
sw t0, 0(t1)
lw t0, 16(s0)
li t1, 0
sub t2, t0, t1
seqz t2, t2
beqz t2, L21
addi t0, s0, 0
addi t1, s0, 20
sw t0, 0(t1)
li t0, 1
addi t1, s0, 24
sw t0, 0(t1)
lw t0, 20(s0)
lw t1, 24(s0)
sw t1, 0(t0)
j L43
L21:
addi t0, s0, 0
addi t1, s0, 20
sw t0, 0(t1)
lw t0, 16(s0)
addi sp, sp, -4
sw t0, 0(sp)
addi sp, sp, -4
lw t2, 16(s0)
li s1, 1
sub t2, t2, s1
addi sp, sp, -4
sw t2, 0(sp)
addi sp, sp, -8
sw ra, 0(sp)
sw s0, 4(sp)
jal ra, L1
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 8
mv t1, a0
addi sp, sp, 8
lw t0, 0(sp)
addi sp, sp, 4
mul t0, t0, t1
addi t1, s0, 24
sw t0, 0(t1)
lw t0, 20(s0)
lw t1, 24(s0)
sw t1, 0(t0)
L43:
lw a0, 0(s0)
addi sp, s0, 28
ret
L44:
addi sp, sp, -20
mv s0, sp
addi t0, s0, 16
addi sp, sp, -8
addi t1, s0, -8
sw t0, 0(t1)
li t0, 1
lw t1, -8(s0)
sw t0, 0(t1)
li t0, 7
addi t1, s0, -4
sw t0, 0(t1)
L56:
lw t0, -8(s0)
lw t1, 0(t0)
lw t2, -4(s0)
slt s1, t2, t1
xori s1, s1, 1
beqz s1, L79
li a0, 10
li a7, 11
ecall
addi sp, sp, -4
lw t1, 16(s0)
addi sp, sp, -4
sw t1, 0(sp)
addi sp, sp, -8
sw ra, 0(sp)
sw s0, 4(sp)
jal ra, L1
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 8
mv t0, a0
addi sp, sp, 8
addi sp, sp, -4
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
li a7, 1
ecall
lw t0, -8(s0)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L56
L79:
addi sp, sp, 8
li a7, 10
ecall
