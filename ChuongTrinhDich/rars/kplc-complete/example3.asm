.data
I:  .word 0
J:  .word 0

.text
.globl main

main:
    # I := 1
    li t0, 1
    la t1, I
    sw t0, 0(t1)

outer_for:
    # Kiểm tra I <= 3
    la t1, I
    lw t0, 0(t1)
    li t2, 3
    bgt t0, t2, outer_end

    # J := 1
    li t0, 1
    la t1, J
    sw t0, 0(t1)

inner_for:
    # Kiểm tra J <= 2
    la t1, J
    lw t0, 0(t1)
    li t2, 2
    bgt t0, t2, inner_end

    # CALL WRITEI(I)
    la t1, I
    lw a0, 0(t1)
    li a7, 1
    ecall

    # CALL WRITEI(J)
    la t1, J
    lw a0, 0(t1)
    li a7, 1
    ecall

    # CALL WRITELN
    li a0, 10
    li a7, 11
    ecall

    # J := J + 1
    la t1, J
    lw t0, 0(t1)
    addi t0, t0, 1
    sw t0, 0(t1)

    j inner_for

inner_end:
    # I := I + 1
    la t1, I
    lw t0, 0(t1)
    addi t0, t0, 1
    sw t0, 0(t1)

    j outer_for

outer_end:
    # Exit
    li a7, 10
    ecall