.intel_syntax noprefix
.text

.globl call_external
.type call_external, @function
call_external:
    sub rsp, 8
    call external_function@PLT
    add rsp, 8
    ret
.size call_external, .-call_external

.globl read_external
.type read_external, @function
read_external:
    mov rax, QWORD PTR external_value@GOTPCREL[rip]
    mov eax, DWORD PTR [rax]
    ret
.size read_external, .-read_external

.section .note.GNU-stack,"",@progbits

.text
.globl read_absolute
.type read_absolute, @function
read_absolute:
    movabs rax, OFFSET FLAT:external_value
    mov eax, DWORD PTR [rax]
    ret
.size read_absolute, .-read_absolute
