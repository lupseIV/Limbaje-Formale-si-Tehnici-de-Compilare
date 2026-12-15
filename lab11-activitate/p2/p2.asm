bits 32
global main
extern printf, scanf, exit

section .data
    fmt_in  db "%d", 0
    fmt_out db "%d", 10, 0

section .bss
    var_x resd 1
    var_e resd 1

section .text
main:
    ; cin >> x
    push dword var_x
    push dword fmt_in
    call scanf
    add esp, 8

    ; e = expr
    push dword [var_x]
    push dword 2
    pop ebx
    pop eax
    add eax, ebx
    push eax
    push dword [var_x]
    push dword 3
    pop ebx
    pop eax
    sub eax, ebx
    push eax
    pop ebx
    pop eax
    imul eax, ebx
    push eax
    push dword 4
    push dword [var_x]
    pop ebx
    pop eax
    imul eax, ebx
    push eax
    pop ebx
    pop eax
    sub eax, ebx
    push eax
    push dword 10
    pop ebx
    pop eax
    add eax, ebx
    push eax
    pop eax
    mov [var_e], eax

    ; cout << e
    push dword [var_e]
    push dword fmt_out
    call printf
    add esp, 8

    ; return 0
    push dword 0
    call exit
