.intel_syntax noprefix

.text

.macro DEFINE_ABI_CHECK name, target
.global \name
.type \name, @function

\name:
    push rbx
    push rbp
    push r12
    push r13
    push r14
    push r15

    sub rsp, 56

    mov QWORD PTR [rsp], rdi
    mov QWORD PTR [rsp + 8], rsi
    mov QWORD PTR [rsp + 16], rdx

    movabs rbx, 0x1122334455667788
    movabs rbp, 0x2233445566778899
    movabs r12, 0x33445566778899aa
    movabs r13, 0x445566778899aabb
    movabs r14, 0x5566778899aabbcc
    movabs r15, 0x66778899aabbccdd

    mov QWORD PTR [rsp + 40], rsp

    # Сохраняем исходное состояние FPU и SSE.
    fnstcw WORD PTR [rsp + 24]
    stmxcsr DWORD PTR [rsp + 28]

    # Устанавливаем тестовое управляющее слово x87.
    movzx eax, WORD PTR [rsp + 24]
    xor eax, 0x0c00
    mov WORD PTR [rsp + 26], ax
    fldcw WORD PTR [rsp + 26]

    # Изменяем режим округления MXCSR.
    mov eax, DWORD PTR [rsp + 28]
    xor eax, 0x6000
    mov DWORD PTR [rsp + 32], eax
    ldmxcsr DWORD PTR [rsp + 32]

    mov rdi, QWORD PTR [rsp]
    mov rsi, QWORD PTR [rsp + 8]
    mov rdx, QWORD PTR [rsp + 16]

    cld
    call \target

    xor eax, eax

    cmp rsp, QWORD PTR [rsp + 40]
    jne .Lfailed\@

    movabs rcx, 0x1122334455667788
    cmp rbx, rcx
    jne .Lfailed\@

    movabs rcx, 0x2233445566778899
    cmp rbp, rcx
    jne .Lfailed\@

    movabs rcx, 0x33445566778899aa
    cmp r12, rcx
    jne .Lfailed\@

    movabs rcx, 0x445566778899aabb
    cmp r13, rcx
    jne .Lfailed\@

    movabs rcx, 0x5566778899aabbcc
    cmp r14, rcx
    jne .Lfailed\@

    movabs rcx, 0x66778899aabbccdd
    cmp r15, rcx
    jne .Lfailed\@

    pushfq
    pop rcx
    test rcx, 0x400
    jnz .Lfailed\@

    # Проверяем сохранение управляющего слова x87.
    fnstcw WORD PTR [rsp + 34]
    movzx ecx, WORD PTR [rsp + 34]
    movzx edx, WORD PTR [rsp + 26]
    cmp ecx, edx
    jne .Lfailed\@

    # Проверяем управляющие биты MXCSR.
    stmxcsr DWORD PTR [rsp + 36]
    mov ecx, DWORD PTR [rsp + 36]
    xor ecx, DWORD PTR [rsp + 32]
    test ecx, 0x6000
    jnz .Lfailed\@

    jmp .Lrestore\@

.Lfailed\@:
    mov eax, 1
    cld

.Lrestore\@:
    # Восстанавливаем исходное состояние FPU и SSE.
    fldcw WORD PTR [rsp + 24]
    ldmxcsr DWORD PTR [rsp + 28]

    add rsp, 56

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbp
    pop rbx
    ret

.size \name, .-\name
.endm

DEFINE_ABI_CHECK abi_check_interleave, lab_interleave_asm
DEFINE_ABI_CHECK abi_check_split, lab_split_asm

.section .note.GNU-stack,"",@progbits
