; =====================================================================
;  Задание 5. Хеш-функция варианта  uint32_t hash_v(const uint8_t* p, size_t n)
;  ФИО: Галочкина Елизавета   Группа: 1-МД-7  Вариант: 2
;  Алгоритм своего варианта возьмите из таблицы в методических указаниях.
; =====================================================================
%include "abi.inc"

section .text
global hash_v

hash_v:
    mov     r10, ARG1
    mov     r11, ARG2
    xor     eax, eax

.loop:
    test    r11, r11
    jz      .done

    movzx   edx, byte [r10]

    mov     r9d, eax
    mov     r8d, eax

    shl     eax, 6
    shl     r8d, 16

    add     eax, r8d
    sub     eax, r9d
    add     eax, edx

    inc     r10
    dec     r11
    jmp     .loop

.done:
    ret
