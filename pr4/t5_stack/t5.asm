; =====================================================================
;  Задание 5. Стек, вызовы функций, взаимодействие с C++
;  ФИО: Галочкина Елизавета   Группа: 1-МД-7  Вариант: 2
; =====================================================================
%include "abi.inc"

extern hash_v                   ; функция варианта (t5_var.asm)
extern on_tamper                ; функция на C++ (main.cpp)

section .text
global fact_rec, apply_sum, check_integrity

; uint64_t fact_rec(uint64_t n)  - рекурсивный факториал (ПРИМЕР, уже написана)
fact_rec:
    push    rbp                 ; пролог: сохраняем RBP вызывающей функции
    mov     rbp, rsp            ; RBP - база кадра стека
    push    rbx                 ; RBX - callee-saved, сохраняем
    sub     rsp, 8 + SHADOW     ; выравнивание на 16 + теневая область

    mov     rbx, ARG1           ; n переживёт вызов в RBX
    mov     eax, 1
    cmp     rbx, 1
    jbe     .done               ; n <= 1 -> 1
    lea     ARG1, [rbx - 1]
    call    fact_rec            ; rax = (n-1)!
    imul    rax, rbx            ; rax = n * (n-1)!
.done:
    mov     rbx, [rbp - 8]      ; восстанавливаем RBX
    mov     rsp, rbp            ; эпилог
    pop     rbp
    ret

; int64_t apply_sum(const int32_t* a, size_t n, int64_t (*f)(int32_t))
;   сумма f(a[i]) по всем i; f - функция на C++
apply_sum:
    push rbp
    mov rbp, rsp
    push rbx
    push r12
    push r13
    push r14
    sub rsp, SHADOW


    mov rbx, ARG1
    mov r12, ARG2
    mov r13, ARG3
    xor r14, r14

.loop:
    test r12, r12
    jz .done

    mov ARG1d, [rbx]
    call r13

    add r14, rax
    add rbx, 4
    dec r12
    jmp .loop

.done:
    mov rax, r14


    pop r14
    add rsp, SHADOW
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret

; int check_integrity(const uint8_t* p, size_t n, uint32_t expected)
;   h = hash_v(p, n); если h == expected -> вернуть 1,
;   иначе вызвать on_tamper(h, expected) и вернуть 0
check_integrity:
    push rbp
    mov rbp, rsp
    push rbx
    push r12
    push r13
    sub rsp, 8 + SHADOW

    mov r12, ARG1
    mov r13, ARG2
    mov ebx, ARG3d

    mov ARG1, r12
    mov ARG2, r13
    call hash_v

    cmp eax, ebx
    je .valid

    mov ARG1d, eax
    mov ARG2d, ebx
    call on_tamper

    xor eax, eax
    jmp .done

.valid:
    mov eax, 1

.done:
    add rsp, 8 + SHADOW
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret
