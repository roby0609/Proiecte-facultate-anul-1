section .note.GNU-stack

extern printf

section .data
	; sir de formatare pentru heavy
	sir1 db "The number is heavy", 10, 0
	; sir de formatare pentru not heavy
	sir2 db "The number is not heavy", 10, 0
	; sir de formatare max
	sir3 db "%d", 10, 0

section .text

global ave
global switch_cases
global heavy
global flat_matrix

ave:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez rdx pentru a-l folosi la div
	mov r9, rdx

	; initializare contor
	xor r8, r8

parcurgere1:
	; iau litera curenta
	movzx rax, byte[rdi + r8]

	; verific daca am ajuns la final
	cmp al, 0
	je final1

	; aplic formula pe litera curenta din sursa
	; scad 65 - ascii(A)
	sub rax, 65
	; adun n - al 3 lea argument
	add rax, r9
	; impart la 31
	mov rcx, 31
	xor rdx, rdx
	; folosesc instructiunea cqo pentru a extinde semnul lui rax în rdx
	; pentru împărțirea numerelor negative, in cazul in care diferenta c - 'A'
	; este negativa, adica c este un caracter cu cod ASCII mai mic decat A
	cqo
	; impart cu semn
	idiv rcx
	; iau restul din rdx
	mov rax, rdx
	; adun 65 - ascii(A)
	add rax, 65	

	; pun rezultatul in destinatie
	mov byte[rsi + r8], al

	; incrementare contor si continuare parcurgere
	inc r8
	jmp parcurgere1

final1:
	; pun '\0' la finalul destinatiei
	mov byte[rsi + r8], 0

	leave
	ret

;-----------------------------------------------------------------------------;

switch_cases:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; initializare contor
	xor rcx, rcx

parcurgere2:
	; iau litera curenta
	mov al, byte[rdi + rcx]

	; verific daca am ajuns la final
	cmp al, 0
	je final2

	; verific daca am majuscula ascii - [65,90]
	cmp al, 90
	jle majuscula

	; verific daca am minuscula - [97,122]
	cmp al, 97
	jge minuscula

caracter:
	; daca nu e niciuna, copiez direct in rezultat
	mov byte[rsi + rcx], al
	jmp incrementare

minuscula:
	; verific daca e mai mica de 122 ca sa fie litera
	cmp al, 122
	jg caracter
	; scad 32 -> 'a' - 'A', ca sa fac majuscula
	sub rax, 32
	; pun rezultatul in destinatie
	mov byte[rsi + rcx], al
	jmp incrementare

majuscula:
	; verific daca e mai mare de 65 ca sa fie litera
	cmp al, 65
	jl caracter
	; adun 32 -> 'a' - 'A', ca sa fac minuscula
	add rax, 32
	; pun rezultatul in destinatie
	mov byte[rsi + rcx], al

incrementare:
	; incrementare contor si continuare parcurgere
	inc rcx
	jmp parcurgere2

final2:
	; pun '\0' la finalul destinatiei
	mov byte[rsi + rcx], 0

	leave
	ret

;-----------------------------------------------------------------------------;

heavy:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; verific daca primul bit din edi (cel mai semnificativ al numarului)
	; este setat, in rdi este un int, deci are 32 de biti
	; formez masca
	mov rax, 1
	; shiftez la stanga cu 31
	shl rax, 31

	; aplic masca cu si logic
	and eax, edi
	; daca rezultatul e nul, inseamna ca bitul nu a fost setat
	jz not_heavy

	; shiftez numarul la dreapta cu 16 ca sa scap de primii 2 octeti
	shr edi, 16
	; iau primul octet acum, adica al 3-lea din numarul initial
	movzx r8, dil
	; shiftez cu 8 biti la stanga ca sa fac loc celui de al 3 lea octet
	shl r8, 8
	; shiftez la dreapta cu 8 biti rdi
	shr edi, 8
	; iau primul octet, al 4-lea din numarul initial
	mov r8b, dil
	; compar numarul cu 255
	cmp r8w, 255
	; daca e mai mic sau egal, nu este heavy
	jbe not_heavy

	; afisez ca numarul e heavy
	lea rdi, [sir1]
	xor rax, rax
	call printf
	jmp final3

not_heavy:
	; afisez ca numarul nu e heavy
	lea rdi, [sir2]
	xor rax, rax
	call printf 

final3:
	; final de cod

	leave
	ret

;-----------------------------------------------------------------------------;

flat_matrix:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez pe stiva registrii r12-r15 si rbx
	push r12
	push r13
	push r14
	push r15
	push rbx
	; pastrez stiva aliniata
	sub rsp, 8

	; salvez parametrii ca sa pot folosi rdi si rsi la printf
	mov r12, rdi
	; salvez n
	mov r13, rsi

	; initializare contor coloane
	xor r14, r14
parcurgere_coloane:
	; verific daca am trecut de ultima coloana
	cmp r14, r13
	jge final4

	; initializare max pt. coloana curenta cu 0
	xor rbx, rbx
	; initializare contor elemente 
	xor r15, r15
parcurgere_elem_pe_col:
	; verific daca am terminat coloana
	cmp r15, r13
	jge afisare_max

	; salvez contorul pt. elemente
	mov rax, r15
	; inmultesc contorul pt. elemente cu n
	imul rax, r13
	; adun contorul pt. coloane
	add rax, r14
	; iau elementul curent de pe coloana r15 * n + r14
	; merg pe aceeasi coloana si schimb elementul (linia)
	mov r10d, dword[r12 + rax * 4]

	; compar elementul curent cu maximul
	cmp r10, rbx
	jg mai_mare

	; incrementez contorul de elemente si continui parcugerea
	inc r15
	jmp parcurgere_elem_pe_col

mai_mare:
	; noul maxim devine elementul curent
	mov rbx, r10
	; revin la parcurgerea coloanei
	inc r15
	jmp parcurgere_elem_pe_col

afisare_max:
	; afisez maximul
	lea rdi, [sir3]
	; pun maximul ca al 2 lea argument si apelez printf
	mov rsi, rbx
	xor rax, rax
	call printf
	; incrementare contor coloane
	inc r14
	jmp parcurgere_coloane

final4:
	; restaurez registrele de pe stiva, pastrand alinierea
	add rsp, 8
	pop rbx
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret
