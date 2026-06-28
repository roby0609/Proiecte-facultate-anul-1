section .text

global solve_labyrinth

solve_labyrinth:
    push    rbp
    mov     rbp, rsp
    push    rbx
    push    r12
    push    r13
    push    r14
    push    r15

    mov     r12, rdi
    mov     r13, rsi
    mov     r14, rdx
    mov     r15, rcx
    mov     rbx, r8

    ; initializare contor linie
    xor rax, rax
    ; initializare contor coloane
    xor rcx, rcx

    ; iau valoarile lui m si n si le decrementez pentru verificare final
    ; ultima linie/coloana valida din matrice
    mov r9, r14
    dec r9
    mov r10, r15
    dec r10

parcurgere:
    ; verificare daca am ajuns la final
    cmp rax, r9
    je stop
    cmp rcx, r10
    je stop

    ; iau sirul de pe linia curenta 
    mov r11, qword[rbx + rax * 8]

    ; marchez casuta curenta cu '1' ca sa nu mai revin
    mov byte[r11 + rcx], '1'

    ; pentru dreapta si jos nu trebuie facute verificari daca ies din matrice
    ; ar fi iesit din bucla la conditiile initiale

    ; verificare casuta din dreapta
    mov dl, byte[r11 + rcx + 1]
    cmp dl, '0' 
    je mutare_dreapta

    ; verificare casuta jos
    ; iau linia urmatoare
    mov rdi, qword[rbx + rax * 8 + 8]
    mov dl, byte[rdi + rcx]
    cmp dl, '0'
    je mutare_jos

    ; verificare casuta din stanga
    ; verific daca sunt pe prima coloana
    cmp rcx, 0
    je sus

    ; daca nu sunt pe prima coloana, iau valoarea din stanga
    mov dl, byte[r11 + rcx - 1]
    cmp dl, '0'
    je mutare_stanga

sus:
    ; verificare casuta sus
    ; verific daca sunt pe prima linie
    cmp rax, 0
    je parcurgere
    ; iau linia anterioara
    mov rdi, qword[rbx + rax * 8 - 8]
    mov dl, byte[rdi + rcx]
    cmp dl, '0'
    je mutare_sus


mutare_dreapta:
    inc rcx 
    jmp parcurgere

mutare_jos:
    inc rax
    jmp parcurgere

mutare_stanga:
    dec rcx
    jmp parcurgere

mutare_sus:
    dec rax
    jmp parcurgere


stop:
    ; incarc indicii casutei de iesire
    mov [r12], eax
    mov [r13], ecx


    pop     r15
    pop     r14
    pop     r13
    pop     r12
    pop     rbx
    pop     rbp
    ret