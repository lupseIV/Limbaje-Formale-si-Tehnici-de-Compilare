bits 32
global main
extern printf, scanf, exit

section .data
    fmt_in  db "%d", 0
    fmt_out db "%d", 10, 0

section .bss
    var_a resd 1
    var_b resd 1
    var_suma resd 1
    var_prod resd 1

section .text
main:
    ; cin >> a
    push dword var_a
    push dword fmt_in
    call scanf
    add esp, 8

    ; cin >> b
    push dword var_b
    push dword fmt_in
    call scanf
    add esp, 8

    ; suma = expr
    push dword [var_a]
    push dword [var_b]
    pop ebx
    pop eax
    add eax, ebx
    push eax
    pop eax
    mov [var_suma], eax

    ; prod = expr
    push dword [var_a]
    push dword [var_b]
    pop ebx
    pop eax
    imul eax, ebx
    push eax
    pop eax
    mov [var_prod], eax

    ; cout << suma
    push dword [var_suma]
    push dword fmt_out
    call printf
    add esp, 8

    ; cout << prod
    push dword [var_prod]
    push dword fmt_out
    call printf
    add esp, 8

    ; return 0
    push dword 0
    call exit
