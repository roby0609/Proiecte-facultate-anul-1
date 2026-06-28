section .note.GNU-stack

; iau functiile de citire, afisare si 
; transformare din sir de caractere in numar pe 64 biti
extern scanf
extern printf
extern atoll

section .bss
	; buffer pentru citire
	buff resb 64

section .data
	; sir de formatare pentru scanf
	sir_citire db "%s", 0
	; sir de formatare pentru printf
	sir_afisare db "%ld", 10, 0

section .text

global reverse_polish_notation

reverse_polish_notation:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 - r15, care sunt garantati ca nu se modifica 
	; dupa apelarea unei functii, pastrand alinierea stivei
	push r12
	push r13
	push r14
	push r15

citire:
	; pun in rdi sirul de formatare pentru scanf
	lea rdi, [sir_citire]
	; pun in rsi bufferul
	lea rsi, [buff]
	; apelez scanf
	call scanf

	; in rax gasesc ce intoarce scanf, adica numarul de elemente citite
	; daca a ajuns la final, va intoarce EOF=-1
	cmp eax, -1
	je final

	; pun in rax primul octet din buff, adica cel mai putin semnificativ
	mov al, byte[buff]

	; verific daca caracterul citit este operator
	; cod ascii ori
	cmp al, 42
	je inmultire
	; cod ascii plus
	cmp al, 43
	je adunare
	; cod ascii minus 
	cmp al, 45
	je scadere
	; cod ascii impartire
	cmp al, 47
	je impartire

	; pun in rdi ce a intors scanf
	lea rdi, [buff]
	; transform sirul citit in long int
	call atoll

	; urc operandul pe stiva, pastrand stiva aliniata
	sub rsp, 16
	mov qword[rsp], rax
	jmp citire

adunare:
	; scot ultimele 2 elemente de pe stiva si golurile dintre ele
	; create de aliniere
	pop r13
	pop r14
	pop r12
	pop r15
	; adun
	add r12, r13

	; urc rezultatul pe stiva, pastrand stiva aliniata
	sub rsp, 16
	; pun rezultatul
	mov qword[rsp], r12
	jmp citire

scadere:
	; scot ultimele 2 elemente de pe stiva si golurile dintre ele
	; create de aliniere
	pop r13
	pop r14
	pop r12
	pop r15
	; scad
	sub r12, r13

	; urc rezultatul pe stiva, pastrand stiva aliniata
	sub rsp, 16
	; pun rezultatul
	mov qword[rsp], r12
	jmp citire

inmultire:
	; scot ultimele 2 elemente de pe stiva si golurile dintre ele
	; create de aliniere
	pop r13
	pop r14
	pop rax
	pop r15
	; inmultesc
	xor rdx, rdx
	mul r13

	; urc rezultatul pe stiva, pastrand stiva aliniata
	sub rsp, 16
	; pun rezultatul
	mov qword[rsp], rax
	jmp citire

impartire:
	; scot ultimele 2 elemente de pe stiva si golurile dintre ele
	; create de aliniere
	pop r13
	pop r14
	pop rax
	pop r15
	; impart
	xor rdx, rdx
	div r13

	; urc rezultatul pe stiva, pastrand stiva aliniata
	sub rsp, 16
	; pun rezultatul
	mov qword[rsp], rax
	jmp citire

final:
	; pun in rdi sirul de formatare pentru printf
	lea rdi, [sir_afisare]

	; scot rezultatul de pe stiva si golul de dupa
	pop r12
	pop r14

	; pun in rsi rezultatul si afisez
	mov rsi, r12
	xor rax, rax
	call printf

	; restaurez registrii urcati pe stiva
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret
