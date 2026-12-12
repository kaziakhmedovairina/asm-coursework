.intel_syntax noprefix
.text

.macro DEFINE_INTERLEAVE name, width
.globl \name
.type \name, @function
\name:
    test rcx, rcx
    jz .Ldone_\name

.Lloop_\name:
.if \width == 1
    movzx r9d, BYTE PTR [rdi]
    mov BYTE PTR [rdx], r9b
    movzx r9d, BYTE PTR [rsi]
    mov BYTE PTR [rdx + 1], r9b
.elseif \width == 2
    movzx r9d, WORD PTR [rdi]
    mov WORD PTR [rdx], r9w
    movzx r9d, WORD PTR [rsi]
    mov WORD PTR [rdx + 2], r9w
.elseif \width == 4
    mov r9d, DWORD PTR [rdi]
    mov DWORD PTR [rdx], r9d
    mov r9d, DWORD PTR [rsi]
    mov DWORD PTR [rdx + 4], r9d
.elseif \width == 8
    mov r9, QWORD PTR [rdi]
    mov QWORD PTR [rdx], r9
    mov r9, QWORD PTR [rsi]
    mov QWORD PTR [rdx + 8], r9
.endif

    add rdi, \width
    add rsi, \width
    add rdx, (2 * \width)
    dec rcx
    jnz .Lloop_\name

.Ldone_\name:
    ret
.size \name, .-\name
.endm

DEFINE_INTERLEAVE interleave_size_1, 1
DEFINE_INTERLEAVE interleave_size_2, 2
DEFINE_INTERLEAVE interleave_size_4, 4
DEFINE_INTERLEAVE interleave_size_8, 8

.globl interleave_generic
.type interleave_generic, @function
interleave_generic:
    test rcx, rcx
    jz .Lgeneric_done
    test r8, r8
    jz .Lgeneric_done

.Lgeneric_outer:
    xor eax, eax
    lea r10, [rdx + r8]

.Lgeneric_inner:
    mov r9b, BYTE PTR [rdi + rax]
    mov BYTE PTR [rdx + rax], r9b

    mov r9b, BYTE PTR [rsi + rax]
    mov BYTE PTR [r10 + rax], r9b

    inc rax
    cmp rax, r8
    jb .Lgeneric_inner

    add rdi, r8
    add rsi, r8
    add rdx, r8
    add rdx, r8

    dec rcx
    jnz .Lgeneric_outer

.Lgeneric_done:
    ret
.size interleave_generic, .-interleave_generic

.section .note.GNU-stack,"",@progbits
