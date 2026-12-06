.text
.globl _start
_start:
    li sp, 0x7fffeffc
    mv s0, sp
j L1
L1:
addi sp, sp, -16
mv s0, sp
li a7, 10
ecall
