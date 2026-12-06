.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L181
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
lw t0, 12(t0)
addi t0, t0, 56
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
addi t1, t1, 28
sw t0, 0(t1)
mv t0, s0
lw t0, 24(t0)
mv t1, s0
lw t1, 28(t1)
sw t1, 0(t0)
mv t0, s0
addi t0, t0, 16
li t1, 0
sw t1, 0(t0)
addi sp, sp, -4
sw t0, 0(sp)
mv t0, s0
lw t0, 12(t0)
lw t0, 56(t0)
li t1, 1
sub t0, t0, t1
addi sp, sp, -4
sw t0, 0(sp)
L29:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L60
mv t0, s0
lw t0, 12(t0)
addi t0, t0, 16
mv t1, s0
lw t1, 16(t1)
li t2, 4
mul t1, t1, t2
add t0, t0, t1
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
addi t1, t1, 28
sw t0, 0(t1)
mv t0, s0
lw t0, 24(t0)
mv t1, s0
lw t1, 28(t1)
sw t1, 0(t0)
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L29
L60:
addi sp, sp, 8
addi sp, s0, 32
ret
L62:
j L63
L63:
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
addi t0, t0, 16
li t1, 0
sw t1, 0(t0)
addi sp, sp, -4
sw t0, 0(sp)
mv t0, s0
lw t0, 12(t0)
lw t0, 56(t0)
li t1, 1
sub t0, t0, t1
addi sp, sp, -4
sw t0, 0(sp)
L81:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L110
mv t0, s0
lw t0, 12(t0)
addi t0, t0, 16
mv t1, s0
lw t1, 16(t1)
li t2, 4
mul t1, t1, t2
add t0, t0, t1
lw t0, 0(t0)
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
j L81
L110:
addi sp, sp, 8
addi sp, s0, 20
ret
L112:
j L113
L113:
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
addi t0, t0, 20
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
li t0, 0
mv t1, s0
addi t1, t1, 28
sw t0, 0(t1)
mv t0, s0
lw t0, 24(t0)
mv t1, s0
lw t1, 28(t1)
sw t1, 0(t0)
mv t0, s0
addi t0, t0, 16
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
li t0, 0
mv t1, s0
addi t1, t1, 28
sw t0, 0(t1)
mv t0, s0
lw t0, 24(t0)
mv t1, s0
lw t1, 28(t1)
sw t1, 0(t0)
L139:
mv t0, s0
lw t0, 16(t0)
mv t1, s0
lw t1, 12(t1)
lw t1, 56(t1)
slt t2, t0, t1
beqz t2, L171
mv t0, s0
addi t0, t0, 20
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
mv t0, s0
lw t0, 20(t0)
mv t1, s0
lw t1, 12(t1)
addi t1, t1, 16
mv t2, s0
lw t2, 16(t2)
li s1, 4
mul t2, t2, s1
add t1, t1, t2
lw t1, 0(t1)
add t0, t0, t1
mv t1, s0
addi t1, t1, 28
sw t0, 0(t1)
mv t0, s0
lw t0, 24(t0)
mv t1, s0
lw t1, 28(t1)
sw t1, 0(t0)
mv t0, s0
addi t0, t0, 16
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
mv t0, s0
lw t0, 16(t0)
li t1, 1
add t0, t0, t1
mv t1, s0
addi t1, t1, 28
sw t0, 0(t1)
mv t0, s0
lw t0, 24(t0)
mv t1, s0
lw t1, 28(t1)
sw t1, 0(t0)
j L139
L171:
mv t0, s0
addi t0, t0, 0
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
mv t0, s0
lw t0, 20(t0)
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
L181:
addi sp, sp, -72
mv s0, sp
mv t0, s0
addi t0, t0, 60
mv t1, s0
addi t1, t1, 64
sw t0, 0(t1)
li t0, 121
mv t1, s0
addi t1, t1, 68
sw t0, 0(t1)
mv t0, s0
lw t0, 64(t0)
mv t1, s0
lw t1, 68(t1)
sw t1, 0(t0)
L192:
mv t0, s0
lw t0, 60(t0)
li t1, 121
sub t2, t0, t1
seqz t2, t2
beqz t2, L218
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
sw a1, 8(sp)
jal ra, L1
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
addi sp, sp, 0
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
sw a1, 8(sp)
jal ra, L62
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
addi sp, sp, 0
addi sp, sp, -4
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
sw a1, 8(sp)
jal ra, L112
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
mv t0, a0
addi sp, sp, 4
addi sp, sp, -4
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
li a7, 1
ecall
mv t0, s0
addi t0, t0, 60
mv t1, s0
addi t1, t1, 64
sw t0, 0(t1)
li a7, 12
ecall
mv t0, a0
mv t1, s0
addi t1, t1, 68
sw t0, 0(t1)
mv t0, s0
lw t0, 64(t0)
mv t1, s0
lw t1, 68(t1)
sw t1, 0(t0)
j L192
L218:
li a7, 10
ecall
