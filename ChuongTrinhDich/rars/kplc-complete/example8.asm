.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L1
L1:
li t6, -4052
add sp, sp, t6
mv s0, sp
mv t0, s0
li t6, 20
add t0, t0, t6
mv t1, s0
li t6, 4044
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 4048
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 4044
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4048
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 16
add t0, t0, t6
mv t1, s0
li t6, 4044
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 4048
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 4044
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4048
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 24
add t0, t0, t6
mv t1, s0
li t6, 4044
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 4048
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 4044
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4048
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 4028
add t0, t0, t6
li t1, 0
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
sub t0, t0, t1
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L40:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L137
mv t0, s0
li t6, 4032
add t0, t0, t6
li t1, 0
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 16
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
sub t0, t0, t1
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L59:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L127
mv t0, s0
li t6, 4036
add t0, t0, t6
li t1, 0
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 24
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
sub t0, t0, t1
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L78:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L117
mv t0, s0
li t6, 28
add t0, t0, t6
mv t1, s0
li t6, 4028
add t6, t1, t6
lw t1, 0(t6)
li t2, 400
mul t1, t1, t2
add t0, t0, t1
mv t1, s0
li t6, 4032
add t6, t1, t6
lw t1, 0(t6)
li t2, 40
mul t1, t1, t2
add t0, t0, t1
mv t1, s0
li t6, 4036
add t6, t1, t6
lw t1, 0(t6)
li t2, 4
mul t1, t1, t2
add t0, t0, t1
mv t1, s0
li t6, 4044
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 4048
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 4044
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4048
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
j L78
L117:
li t6, 8
add sp, sp, t6
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L59
L127:
li t6, 8
add sp, sp, t6
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L40
L137:
li t6, 8
add sp, sp, t6
mv t0, s0
li t6, 4040
add t0, t0, t6
mv t1, s0
li t6, 4044
add t1, t1, t6
sw t0, 0(t1)
li t0, 0
mv t1, s0
li t6, 4048
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 4044
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4048
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 4028
add t0, t0, t6
li t1, 0
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 20
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
sub t0, t0, t1
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L157:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L257
mv t0, s0
li t6, 4032
add t0, t0, t6
li t1, 0
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 16
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
sub t0, t0, t1
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L176:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L247
mv t0, s0
li t6, 4036
add t0, t0, t6
li t1, 0
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 24
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
sub t0, t0, t1
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L195:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L237
mv t0, s0
li t6, 4040
add t0, t0, t6
mv t1, s0
li t6, 4044
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 4040
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 28
add t1, t1, t6
mv t2, s0
li t6, 4028
add t6, t2, t6
lw t2, 0(t6)
li s1, 400
mul t2, t2, s1
add t1, t1, t2
mv t2, s0
li t6, 4032
add t6, t2, t6
lw t2, 0(t6)
li s1, 40
mul t2, t2, s1
add t1, t1, t2
mv t2, s0
li t6, 4036
add t6, t2, t6
lw t2, 0(t6)
li s1, 4
mul t2, t2, s1
add t1, t1, t2
lw t1, 0(t1)
add t0, t0, t1
mv t1, s0
li t6, 4048
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 4044
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 4048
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
j L195
L237:
li t6, 8
add sp, sp, t6
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L176
L247:
li t6, 8
add sp, sp, t6
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
li t2, 1
add t1, t1, t2
sw t1, 0(t0)
j L157
L257:
li t6, 8
add sp, sp, t6
mv t0, s0
li t6, 4040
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
li a7, 10
ecall
