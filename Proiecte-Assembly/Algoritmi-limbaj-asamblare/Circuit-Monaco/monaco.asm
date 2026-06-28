section .text

global fix_lap_times


fix_lap_times:
    push rbp
    mov rbp, rsp
    push rbx
    push r12
    push r13
    push r14
    push r15

    ; initializare contor general si contor pt. erori 
    xor r12, r12
    xor r15, r15

    ; pun in r10, rdx(nr. de elemente)-1, ultimul indice valid
    ; pentru a nu modifica rdx
    mov r10, rdx
    dec r10

; parcurgere vector de timpi si vector de erori
parcurgere:
    ; verificare daca am ajuns la final
    cmp r12, rdx
    je stop

    mov bl, byte[rsi + r12]
    test bl, bl
    jnz eroare

    ; element fara eroare
    mov r14d, dword[rdi + 4 * r12]
    ; mut elementul in vectorul rezultat
    mov [rcx + 4 * r12], r14d

    ; incrementare contor
    inc r12

    jmp parcurgere


; daca avem o eroare
eroare:
    ; incrementare contor de erori
    inc r15

    ; test daca e primul
    cmp r12, 0
    je eroare_primul

    ; test daca e ultimul (rdx-1)
    cmp r12, r10
    je eroare_ultimul

    ; daca nu a sarit, inseamna ca e element de la mijloc
    mov r13d, dword[rdi + 4 * r12 - 4]
    ; adun valorile stanga si dreapta
    add r13d, dword[rdi + 4 * r12 + 4]

    ; impartire la 2
    shr r13, 1
    ; pun media in vectorul rezultat
    mov dword[rcx + 4 * r12], r13d

    ; incrementare contor
    inc r12
    jmp parcurgere


; primul element 
eroare_primul:
    ; iau al 2 lea element
    mov r14d, dword[rdi + 4]
    ; in pun in vectorul rezultat
    mov dword[rcx + 4 * r12], r14d

    ; incrementare contor
    inc r12

    jmp parcurgere


; ultimul element
eroare_ultimul:
    ; iau penultimul element
    mov r14d, [rdi + 4 * r12 - 4]
    ; il pun in vectorul rezultat
    mov dword[rcx + 4 * r12], r14d

    ; incrementare contor
    inc r12


; am terminat vectorul dupa ultimul element
; pun la adresa din r8 numarul de erori
stop:
    mov [r8], r15d

    pop r15
    pop r14
    pop r13
    pop r12
    pop rbx
    pop rbp
    ret