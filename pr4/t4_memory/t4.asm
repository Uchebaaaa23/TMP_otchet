; =====================================================================
;  Задание 4. Память, массивы, строки
;  ФИО: Галочкина Елизавета   Группа: 1-МД-7  Вариант: 2
; =====================================================================
%include "abi.inc"

section .rodata
hex_digits  db  "0123456789abcdef"

section .text
global arr_sum, my_strlen, xor_buf, to_hex

; int64_t arr_sum(const int32_t* a, size_t n)  (ПРИМЕР, уже написана)
arr_sum:
    xor     eax, eax            ; сумма
    xor     r10d, r10d          ; i = 0
.loop:
    cmp     r10, ARG2
    jae     .done               ; i >= n
    movsxd  r11, dword [ARG1 + r10*4]   ; a[i] со знаком -> 64 бита
    add     rax, r11
    inc     r10
    jmp     .loop
.done:
    ret

; size_t my_strlen(const char* s)
my_strlen:
    mov     r10, ARG1
    xor     eax, eax

.loop:
    cmp     byte [r10], 0
    je      .done

    inc     r10
    inc     rax
    jmp     .loop

.done:
    ret

; void xor_buf(uint8_t* buf, size_t n, uint8_t key)  - buf[i] ^= key
xor_buf:
    mov     r10, ARG1
    mov     r11, ARG2
    mov     r8, ARG3

.loop:
    test    r11, r11
    jz      .done

    xor     byte [r10], r8b
    inc     r10
    dec     r11
    jmp     .loop

.done:
    ret

; void to_hex(const uint8_t* src, size_t n, char* dst)
;   записать в dst 2*n шестнадцатеричных цифр (строчные буквы) и завершающий 0
to_hex:
    mov     r9, ARG3
    lea     rdx, [rel hex_digits]
    mov     r10, ARG1
    mov     r11, ARG2

.loop:
    test    r11, r11
    jz      .done

    movzx   eax, byte [r10]

    mov     r8d, eax
    shr     r8d, 4
    mov     cl, [rdx + r8]
    mov     [r9], cl

    and     eax, 0x0F
    mov     cl, [rdx + rax]
    mov     [r9 + 1], cl

    inc     r10
    add     r9, 2
    dec     r11
    jmp     .loop

.done:
    mov     byte [r9], 0
    ret