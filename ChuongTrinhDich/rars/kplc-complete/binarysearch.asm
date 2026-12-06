.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L1
L1:
li t6, -452
add sp, sp, t6
mv s0, sp
mv t0, s0
li t6, 416
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 440
add t0, t0, t6
li t1, 1
sw t1, 0(t0)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
mv t0, s0
li t6, 416
add t6, t0, t6
lw t0, 0(t6)
li t6, -4
add sp, sp, t6
sw t0, 0(sp)
L20:
mv t1, sp
li t2, 4
add t1, t1, t2
lw t0, 0(t1)
lw t1, 0(t0)
mv t2, sp
lw s1, 0(t2)
slt t2, s1, t1
xori t2, t2, 1
beqz t2, L51
mv t0, s0
li t6, 16
add t0, t0, t6
mv t1, s0
li t6, 440
add t6, t1, t6
lw t1, 0(t6)
li t2, 4
mul t1, t1, t2
add t0, t0, t1
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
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
j L20
L51:
li t6, 8
add sp, sp, t6
mv t0, s0
li t6, 420
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
li a7, 5
ecall
mv t0, a0
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 424
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
li t0, 1
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 428
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 416
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 436
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
li t0, 0
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
L88:
mv t0, s0
li t6, 424
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 428
add t6, t1, t6
lw t1, 0(t6)
slt t2, t1, t0
xori t2, t2, 1
beqz t2, L168
mv t0, s0
li t6, 432
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 424
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 428
add t6, t1, t6
lw t1, 0(t6)
add t0, t0, t1
li t1, 2
div t0, t0, t1
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 16
add t0, t0, t6
mv t1, s0
li t6, 432
add t6, t1, t6
lw t1, 0(t6)
li t2, 4
mul t1, t1, t2
add t0, t0, t1
lw t0, 0(t0)
mv t1, s0
li t6, 420
add t6, t1, t6
lw t1, 0(t6)
sub t2, t0, t1
seqz t2, t2
beqz t2, L135
mv t0, s0
li t6, 436
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 432
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
mv t0, s0
li t6, 424
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 428
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
add t0, t0, t1
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
j L167
L135:
mv t0, s0
li t6, 16
add t0, t0, t6
mv t1, s0
li t6, 432
add t6, t1, t6
lw t1, 0(t6)
li t2, 4
mul t1, t1, t2
add t0, t0, t1
lw t0, 0(t0)
mv t1, s0
li t6, 420
add t6, t1, t6
lw t1, 0(t6)
slt t2, t0, t1
beqz t2, L156
mv t0, s0
li t6, 424
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 432
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
add t0, t0, t1
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
j L167
L156:
mv t0, s0
li t6, 428
add t0, t0, t6
mv t1, s0
li t6, 444
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 432
add t6, t0, t6
lw t0, 0(t6)
li t1, 1
sub t0, t0, t1
mv t1, s0
li t6, 448
add t1, t1, t6
sw t0, 0(t1)
mv t0, s0
li t6, 444
add t6, t0, t6
lw t0, 0(t6)
mv t1, s0
li t6, 448
add t6, t1, t6
lw t1, 0(t6)
sw t1, 0(t0)
L167:
j L88
L168:
mv t0, s0
li t6, 436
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
