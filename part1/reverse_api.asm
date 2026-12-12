bits 64
default rel

global solve_base
global solve_mod

section .text

solve_base:
    xor eax, eax
    mov ecx, 32
.base_loop:
    shr edi, 1
    rcl eax, 1
    loop .base_loop
    ret

%macro DEFINE_REVERSE 2
%1:
    xor eax, eax
    mov ecx, %2
%%reverse_loop:
    shr edi, 1
    rcl eax, 1
    loop %%reverse_loop
    ret
%endmacro

DEFINE_REVERSE solve_mod, 32

section .note.GNU-stack noalloc noexec nowrite progbits
