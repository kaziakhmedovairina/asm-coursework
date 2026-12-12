
bits 64
default rel
%ifdef SELF_TEST
%define TESTING 1
%endif

global _start
global input
global res_base
global res_mod
global res_word
global res_word_simple
global ok
global mismatches
global seed
global done
global solve_base
global solve_mod
global solve_word_simple
global solve_mod_word

section .data
input           dd 0xFFFF0000
res_base        dd 0
res_mod         dd 0
res_word        dw 0
res_word_simple dw 0
ok              dd 0
mismatches      dd 0
seed            dd 0x12345678
done            dd 0

section .text

; Обычная подпрограмма для разворота 32 бит.
; Вход: EDI — исходное число.
; Выход: EAX — результат.
solve_base:
    xor eax, eax
    mov ecx, 32

.base_loop:
    shr edi, 1
    rcl eax, 1
    loop .base_loop
    ret

; Макрос для разворота заданного количества бит.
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

; Создаём две версии макроса:
; 32 бита (dword) и 16 бит (word).
DEFINE_REVERSE solve_mod, 32
DEFINE_REVERSE solve_mod_word, 16

; Обычная подпрограмма для разворота 16 бит.
solve_word_simple:
    xor eax, eax
    mov ecx, 16

.word_loop:
    shr edi, 1
    rcl eax, 1
    loop .word_loop
    ret

%ifdef TESTING
; Независимая проверка разворота 32 бит.
; Используется последовательная перестановка пар бит,
; четверок, полубайтов и байтов.
; Вход: EDI.
; Выход: EAX.
reference_reverse:
    mov eax, edi

    ; Меняем местами соседние биты.
    mov edx, eax
    shr eax, 1
    and eax, 0x55555555
    and edx, 0x55555555
    shl edx, 1
    or eax, edx

    ; Меняем местами пары бит.
    mov edx, eax
    shr eax, 2
    and eax, 0x33333333
    and edx, 0x33333333
    shl edx, 2
    or eax, edx

    ; Меняем местами группы по 4 бита.
    mov edx, eax
    shr eax, 4
    and eax, 0x0F0F0F0F
    and edx, 0x0F0F0F0F
    shl edx, 4
    or eax, edx

    ; Меняем местами байты.
    mov edx, eax
    shr eax, 8
    and eax, 0x00FF00FF
    and edx, 0x00FF00FF
    shl edx, 8
    or eax, edx

    ; Меняем местами две половины числа.
    rol eax, 16
    ret


; Проверка одного 32-битного числа.
; Вход: EDI — проверяемое число.
test_one:
    push r12
    push r13

    mov r12d, edi
    mov [input], edi

    ; Результат базовой подпрограммы.
    call solve_base
    mov r13d, eax
    mov [res_base], eax

    ; Результат макроса.
    mov edi, r12d
    call solve_mod
    mov [res_mod], eax

    cmp eax, r13d
    jne .bad

    ; Результат независимого алгоритма.
    mov edi, r12d
    call reference_reverse

    cmp eax, r13d
    jne .bad

    jmp .test_done

.bad:
    inc dword [mismatches]
    mov dword [ok], 0

.test_done:
    pop r13
    pop r12
    ret
%endif
%ifdef TESTING
_start:
    mov dword [ok], 1
    mov dword [mismatches], 0
    mov dword [done], 0

    ; Проверяем 16-битный вариант.
    mov edi, 0x1234
    call solve_word_simple
    mov [res_word_simple], ax

    mov edi, 0x1234
    call solve_mod_word
    mov [res_word], ax

    mov ax, [res_word_simple]
    cmp ax, [res_word]
    je .word_ok

    inc dword [mismatches]
    mov dword [ok], 0

.word_ok:

    ; Граничные значения.
    xor edi, edi
    call test_one

    mov edi, 1
    call test_one

    mov edi, 0xFFFFFFFF
    call test_one

    mov edi, 0xAAAAAAAA
    call test_one

    mov edi, 0x55555555
    call test_one

    ; Все 32 степени двойки.
    mov r14d, 1
    mov r15d, 32

.power_loop:
    mov edi, r14d
    call test_one

    shl r14d, 1
    dec r15d
    jnz .power_loop

    ; Генерация 1 000 000 псевдослучайных чисел.
    ; Используется генератор xorshift32.
    mov r14d, [seed]
    mov r15d, 1000000

.random_loop:
    mov eax, r14d

    mov edx, eax
    shl edx, 13
    xor eax, edx

    mov edx, eax
    shr edx, 17
    xor eax, edx

    mov edx, eax
    shl edx, 5
    xor eax, edx

    mov r14d, eax
    mov edi, eax

    call test_one

    dec r15d
    jnz .random_loop

    ; Все тесты завершены.
    mov dword [done], 1

    ; Завершение программы.
    mov edi, 0
    cmp dword [ok], 1
    je .exit

    mov edi, 1

.exit:
    mov eax, 60
    syscall
%else

_start:
    mov edi, [input]
    call solve_base
    mov [res_base], eax

    mov edi, [input]
    call solve_mod
    mov [res_mod], eax

    mov eax, 60
    xor edi, edi
    syscall

%endif
