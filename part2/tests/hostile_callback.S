.intel_syntax noprefix

.section .text

.global hostile_callback
.type hostile_callback, @function

hostile_callback:
    mov rax, QWORD PTR [rsi]

    cmp rdi, rax
    jb .callback_failed

    mov rcx, rdi
    sub rcx, rax
    cmp rcx, 4096
    ja .callback_failed

    mov QWORD PTR [rsi], rdi
    inc QWORD PTR [rsi + 8]
    jmp .callback_clobber

.callback_failed:
    mov QWORD PTR [rsi + 16], 1
    mov QWORD PTR [rsi], rdi
    inc QWORD PTR [rsi + 8]

.callback_clobber:
    movabs rax, 0x1122334455667788
    movabs rcx, 0x2233445566778899
    movabs rdx, 0x33445566778899aa
    movabs rdi, 0x445566778899aabb
    movabs rsi, 0x5566778899aabbcc
    movabs r8,  0x66778899aabbccdd
    movabs r9,  0x778899aabbccddee
    movabs r10, 0x123456789abcdef0
    movabs r11, 0x0fedcba987654321

    ret

.size hostile_callback, .-hostile_callback

.section .note.GNU-stack,"",@progbits
