.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L182
L1:
j L162
L2:
j L3
L3:
li t6, -36
add sp, sp, t6
mv s0, sp
mv t0, s0
li t6, 40
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 44
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 12
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 48
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 16
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 24
add t0, t0, t6
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
li t0, 0
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 20
add t0, t0, t6
li t1, 1
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 16
add t6, t0, t6
lw t0, 0(t6)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L31:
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
li t6, 24
add t0, t0, t6
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 24
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 20
add t6, t1, t6
lw t1, 0(t6)
add t0, t0, t1
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L31
L60:
li t6, 8
add sp, sp, t6
mv t0, s0
li t6, 24
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
lw t1, 12(t1)
lw t1, 12(t1)
li t6, 24
add t6, t1, t6
lw t1, 0(t6)
add t0, t0, t1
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
mv t0, s0
lw t0, 12(t0)
li t6, 0
add t0, t0, t6
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 24
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
lw t1, 12(t1)
lw t1, 12(t1)
li t6, 24
add t6, t1, t6
lw t1, 0(t6)
add t0, t0, t1
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
li t6, 36
add sp, s0, t6
ret
L81:
j L82
L82:
li t6, -36
add sp, sp, t6
mv s0, sp
mv t0, s0
li t6, 40
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 44
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 12
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 52
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 16
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 48
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 20
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 16
add t6, t0, t6
lw t0, 0(t6)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
lw a1, 12(a1)
sw a1, 8(sp)
jal ra, L2
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
li t6, 4
add sp, sp, t6
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
li t0, 0
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 24
add t0, t0, t6
li t1, 1
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 16
add t6, t0, t6
lw t0, 0(t6)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L118:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L148
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
lw t0, 0(t0)
mv t1, s0
li t6, 24
add t6, t1, t6
lw t1, 0(t6)
add t0, t0, t1
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L118
L148:
li t6, 8
add sp, sp, t6
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
lw t0, 0(t0)
mv t1, s0
lw t1, 12(t1)
lw t1, 12(t1)
li t6, 24
add t6, t1, t6
lw t1, 0(t6)
add t0, t0, t1
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
li t6, 36
add sp, s0, t6
ret
L162:
li t6, -24
add sp, sp, t6
mv s0, sp
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 32
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 12
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 36
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 16
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 16
add t6, t0, t6
lw t0, 0(t6)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 20
add t0, t0, t6
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
sw a1, 8(sp)
jal ra, L81
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
li t6, 8
add sp, sp, t6
lw a0, 0(s0)
li t6, 24
add sp, s0, t6
ret
L182:
li t6, -36
add sp, sp, t6
mv s0, sp
mv t0, s0
li t6, 24
add t0, t0, t6
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 16
add t0, t0, t6
mv t1, s0
li t6, 28
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 32
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 28
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 32
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
mv t1, s0
li t6, 16
add t6, t1, t6
lw t1, 0(t6)
li t6, -4
add sp, sp, t6
sw t1, 0(sp)
addi sp, sp, -12
sw ra, 0(sp)
sw s0, 4(sp)
mv a1, s0
sw a1, 8(sp)
jal ra, L1
lw s0, 4(sp)
lw ra, 0(sp)
addi sp, sp, 12
mv t0, a0
li t6, 8
add sp, sp, t6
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
