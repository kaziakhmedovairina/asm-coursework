.intel_syntax noprefix
.text

.globl internal_caller
.type internal_caller, @function
internal_caller:
    sub rsp, 8
    call internal_helper@PLT
    add rsp, 8
    ret
.size internal_caller, .-internal_caller

.globl internal_helper
.hidden internal_helper
.type internal_helper, @function
internal_helper:
    mov eax, 42
    ret
.size internal_helper, .-internal_helper

.section .note.GNU-stack,"",@progbits
