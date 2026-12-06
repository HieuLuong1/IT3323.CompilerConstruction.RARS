.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L90
L1:
j L2
L2:
addi sp, sp, -36
mv s0, sp
mv t0, s0
lw t0, 40(t0)
mv t1, s0
addi t1, t1, 4
sw t0, 0(t1)
mv t0, s0
lw t0, 44(t0)
mv t1, s0
addi t1, t1, 12
sw t0, 0(t1)
mv t0, s0
lw t0, 56(t0)
mv t1, s0
addi t1, t1, 16
sw t0, 0(t1)
mv t0, s0
lw t0, 52(t0)
mv t1, s0
addi t1, t1, 20
sw t0, 0(t1)
mv t0, s0
lw t0, 48(t0)
mv t1, s0
addi t1, t1, 24
sw t0, 0(t1)
mv t0, s0
lw t0, 16(t0)
li t1, 0
sub t2, t0, t1
snez t2, t2
beqz t2, L89
mv t0, s0
lw t0, 16(t0)
li t1, 1
sub t0, t0, t1
addi sp, sp, -4
sw t0, 0(sp)
mv t0, s0
lw t0, 20(t0)
addi sp, sp, -4
sw t0, 0(sp)
li t0, 6
mv t1, s0
lw t1, 20(t1)
sub t0, t0, t1
mv t1, s0
lw t1, 24(t1)
sub t0, t0, t1
addi sp, sp, -4
sw t0, 0(sp)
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
addi sp, sp, 12
mv t0, s0
lw t0, 12(t0)
addi t0, t0, 16
mv t1, s0
addi t1, t1, 28
sw t0, 0(t1)
mv t0, s0
lw t0, 12(t0)
lw t0, 16(t0)
li t1, 1
add t0, t0, t1
mv t1, s0
addi t1, t1, 32
sw t0, 0(t1)
mv t0, s0
lw t0, 28(t0)
mv t1, s0
lw t1, 32(t1)
sw t1, 0(t0)
li a0, 10
li a7, 11
ecall
mv t0, s0
lw t0, 12(t0)
lw t0, 16(t0)
addi sp, sp, -4
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
li a7, 1
ecall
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
mv t0, s0
lw t0, 24(t0)
addi sp, sp, -4
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
li a7, 1
ecall
mv t0, s0
lw t0, 16(t0)
li t1, 1
sub t0, t0, t1
addi sp, sp, -4
sw t0, 0(sp)
li t0, 6
mv t1, s0
lw t1, 20(t1)
sub t0, t0, t1
mv t1, s0
lw t1, 24(t1)
sub t0, t0, t1
addi sp, sp, -4
sw t0, 0(sp)
mv t0, s0
lw t0, 24(t0)
addi sp, sp, -4
sw t0, 0(sp)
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
addi sp, sp, 12
L89:
addi sp, s0, 36
ret
L90:
addi sp, sp, -44
mv s0, sp
mv t0, s0
addi t0, t0, 20
li t1, 1
sw t1, 0(t0)
addi sp, sp, -4
sw t0, 0(sp)
li t0, 4
addi sp, sp, -4
sw t0, 0(sp)
L100:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L164
mv t0, s0
addi t0, t0, 16
li t1, 1
sw t1, 0(t0)
addi sp, sp, -4
sw t0, 0(sp)
li t0, 4
addi sp, sp, -4
sw t0, 0(sp)
L117:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L140
li t0, 32
addi sp, sp, -4
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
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
j L117
L140:
addi sp, sp, 8
mv t0, s0
addi t0, t0, 32
mv t1, s0
addi t1, t1, 36
sw t0, 0(t1)
li a7, 12
ecall
mv t0, a0
mv t1, s0
addi t1, t1, 40
sw t0, 0(t1)
mv t0, s0
lw t0, 36(t0)
mv t1, s0
lw t1, 40(t1)
sw t1, 0(t0)
mv t0, s0
lw t0, 32(t0)
addi sp, sp, -4
sw t0, 0(sp)
lw t0, 0(sp)
addi sp, sp, 4
mv a0, t0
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
j L100
L164:
addi sp, sp, 8
mv t0, s0
addi t0, t0, 24
mv t1, s0
addi t1, t1, 36
sw t0, 0(t1)
li t0, 1
mv t1, s0
addi t1, t1, 40
sw t0, 0(t1)
mv t0, s0
lw t0, 36(t0)
mv t1, s0
lw t1, 40(t1)
sw t1, 0(t0)
mv t0, s0
addi t0, t0, 28
mv t1, s0
addi t1, t1, 36
sw t0, 0(t1)
li t0, 2
mv t1, s0
addi t1, t1, 40
sw t0, 0(t1)
mv t0, s0
lw t0, 36(t0)
mv t1, s0
lw t1, 40(t1)
sw t1, 0(t0)
mv t0, s0
addi t0, t0, 20
li t1, 2
sw t1, 0(t0)
addi sp, sp, -4
sw t0, 0(sp)
li t0, 4
addi sp, sp, -4
sw t0, 0(sp)
L191:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L230
mv t0, s0
addi t0, t0, 16
mv t1, s0
addi t1, t1, 36
sw t0, 0(t1)
li t0, 0
mv t1, s0
addi t1, t1, 40
sw t0, 0(t1)
mv t0, s0
lw t0, 36(t0)
mv t1, s0
lw t1, 40(t1)
sw t1, 0(t0)
mv t0, s0
lw t0, 20(t0)
addi sp, sp, -4
sw t0, 0(sp)
mv t0, s0
lw t0, 24(t0)
addi sp, sp, -4
sw t0, 0(sp)
mv t0, s0
lw t0, 28(t0)
addi sp, sp, -4
sw t0, 0(sp)
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
sw a1, 8(sp)
jal ra, L1
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
addi sp, sp, 12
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
j L191
L230:
addi sp, sp, 8
li a7, 10
ecall
