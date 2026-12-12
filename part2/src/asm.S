.intel_syntax noprefix

.equ LAB_TAG,       10
.equ LAB_OK,        0
.equ LAB_EOVERFLOW, 2
.equ LAB_EBADARG,   3

.equ OFFSET_TAG,    0
.equ OFFSET_N,      8
.equ OFFSET_A,      16
.equ OFFSET_B,      24
.equ OFFSET_C,      32
.equ OFFSET_OUT_A,  40
.equ OFFSET_OUT_B,  48

.equ CHUNK_PAIRS,   2048
.equ MAX_N,         0x1fffffffffffffff

.section .text

.global lab_interleave_asm
.type lab_interleave_asm, @function

/*
 * LabResult lab_interleave_asm(
 *     const LabArgs *args,
 *     ProgressCallback callback,
 *     void *ctx
 * )
 *
 * A[i], B[i] -> C[2*i], C[2*i+1]
 *
 * System V AMD64:
 * RDI = args
 * RSI = callback
 * RDX = ctx
 *
 * LabResult returned in RAX (status), RDX (processed).
 */

lab_interleave_asm:

    push rbx
    push r12
    push r13
    push r14
    push r15

    mov rbx, rdi
    mov r12, rsi
    mov r13, rdx

    test rbx, rbx
    jz .interleave_badarg

    cmp DWORD PTR [rbx + OFFSET_TAG], LAB_TAG
    jne .interleave_badarg

    mov r14, QWORD PTR [rbx + OFFSET_N]

    mov rax, MAX_N
    cmp r14, rax
    ja .interleave_overflow

    test r14, r14
    jz .interleave_empty

    cmp QWORD PTR [rbx + OFFSET_A], 0
    je .interleave_badarg

    cmp QWORD PTR [rbx + OFFSET_B], 0
    je .interleave_badarg

    cmp QWORD PTR [rbx + OFFSET_C], 0
    je .interleave_badarg

    xor r15, r15

.interleave_loop:

    cmp r15, r14
    jae .interleave_done

    mov rax, QWORD PTR [rbx + OFFSET_A]
    mov rcx, QWORD PTR [rbx + OFFSET_B]
    mov rdx, QWORD PTR [rbx + OFFSET_C]

    mov esi, DWORD PTR [rax + r15*4]
    mov DWORD PTR [rdx + r15*8], esi

    mov esi, DWORD PTR [rcx + r15*4]
    mov DWORD PTR [rdx + r15*8 + 4], esi

    inc r15

    test r12, r12
    jz .interleave_loop

    mov rax, r15
    and rax, CHUNK_PAIRS - 1
    test rax, rax
    jz .interleave_callback

    cmp r15, r14
    jne .interleave_loop

.interleave_callback:

    mov rdi, r15
    shl rdi, 1
    mov rsi, r13
    call r12

    jmp .interleave_loop

.interleave_empty:

    test r12, r12
    jz .interleave_success

    xor edi, edi
    mov rsi, r13
    call r12

    jmp .interleave_success

.interleave_done:

.interleave_success:

    mov eax, LAB_OK
    lea rdx, [r14 + r14]
    jmp .interleave_return

.interleave_badarg:

    mov eax, LAB_EBADARG
    xor edx, edx
    jmp .interleave_return

.interleave_overflow:

    mov eax, LAB_EOVERFLOW
    xor edx, edx

.interleave_return:

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx

    ret

.size lab_interleave_asm, .-lab_interleave_asm


.global lab_split_asm
.type lab_split_asm, @function

/*
 * LabResult lab_split_asm(
 *     const LabArgs *args,
 *     ProgressCallback callback,
 *     void *ctx
 * )
 *
 * C[2*i], C[2*i+1] -> A[i], B[i]
 */

lab_split_asm:

    push rbx
    push r12
    push r13
    push r14
    push r15

    mov rbx, rdi
    mov r12, rsi
    mov r13, rdx

    test rbx, rbx
    jz .split_badarg

    cmp DWORD PTR [rbx + OFFSET_TAG], LAB_TAG
    jne .split_badarg

    mov r14, QWORD PTR [rbx + OFFSET_N]

    mov rax, MAX_N
    cmp r14, rax
    ja .split_overflow

    test r14, r14
    jz .split_empty

    cmp QWORD PTR [rbx + OFFSET_C], 0
    je .split_badarg

    cmp QWORD PTR [rbx + OFFSET_OUT_A], 0
    je .split_badarg

    cmp QWORD PTR [rbx + OFFSET_OUT_B], 0
    je .split_badarg

    xor r15, r15

.split_loop:

    cmp r15, r14
    jae .split_done

    mov rax, QWORD PTR [rbx + OFFSET_C]
    mov rcx, QWORD PTR [rbx + OFFSET_OUT_A]
    mov rdx, QWORD PTR [rbx + OFFSET_OUT_B]

    mov esi, DWORD PTR [rax + r15*8]
    mov DWORD PTR [rcx + r15*4], esi

    mov esi, DWORD PTR [rax + r15*8 + 4]
    mov DWORD PTR [rdx + r15*4], esi

    inc r15

    test r12, r12
    jz .split_loop

    mov rax, r15
    and rax, CHUNK_PAIRS - 1
    test rax, rax
    jz .split_callback

    cmp r15, r14
    jne .split_loop

.split_callback:

    mov rdi, r15
    shl rdi, 1
    mov rsi, r13
    call r12

    jmp .split_loop

.split_empty:

    test r12, r12
    jz .split_success

    xor edi, edi
    mov rsi, r13
    call r12

    jmp .split_success

.split_done:

.split_success:

    mov eax, LAB_OK
    lea rdx, [r14 + r14]
    jmp .split_return

.split_badarg:

    mov eax, LAB_EBADARG
    xor edx, edx
    jmp .split_return

.split_overflow:

    mov eax, LAB_EOVERFLOW
    xor edx, edx

.split_return:

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx

    ret

.size lab_split_asm, .-lab_split_asm


.section .note.GNU-stack,"",@progbits
