section .note.GNU-stack

; functiile din libc pt. alocare si eliberare de memorie
; plus afisare
extern malloc
extern realloc
extern free
extern printf

section .data
	; declar variabile pentru mesajele
	; pe care le folosesc la printf
	err1 db "Error: len <= %d", 10, 0
	; mesaj pentru pop
	err2 db "The vector is empty", 10, 0
	; prima parte din mesajul pentru print
	start_print db "v -> {(", 0
	; element
	elem_print db "[%d]", 0
	; gol
	gol_print db "[]", 0
	; ultima parte
	final_print db "), %d, %d}", 10, 0 ; '\n', '\0'

section .text

global new_vector
global set_element
global get_element
global push_element
global pop_element
global print_vector
global free_vector

;	struct vector {
;		int *arr;
;		int len;
;		int cap;
;	}

;-----------------------------------------------------------------------------;
new_vector:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 si r13, care sunt garantati ca nu se modifica 
	; dupa apelarea unei functii, pastrand alinierea stivei
	push r12
	push r13

	; in rdi - primul parametru - primesc numarul de elemente
	; cu care sa initializez vectorul din structura 
	; salvez valoarea in r12 ca sa pot aloca intai structura
	mov r12, rdi

	; pun in rdi 16, dimensiunea structurii vector
	mov rdi, 16

	; apelez malloc din libc pentru a aloca memorie pt. structura
	call malloc

	; in rax primesc adresa de la care incepe vectorul
	; salvez adresa structurii in r13
	mov r13, rax

	; setez dimensiunea vectorului la 0 - offset 8 in cadrul structurii
	mov dword[rax + 8], 0

	; setez capacitatea vectorului la vechiul rdi -
	; offset 12 in cadrul structurii
	mov dword[rax + 12], r12d

	; aloc memorie pentru arr din structura cu nr. de octeti din vechiul rdi
	; nr. de octeti = nr. elemente * sizeof(int)
	mov rax, r12
	; inmultesc cu 4
	shl rax, 2

	; apelez maloc cu numarul de octeti de alocat pt. arr
	mov rdi, rax
	call malloc

	; in rax am adresa lui arr, pe care o mut la offset 0 in structura
	mov qword[r13], rax 

	; pun adreasa structurii inapoi in rax, ca sa fie intoarsa de functie
	mov rax, r13

	; restaurez registrii urcati pe stiva
	pop r13
	pop r12

	leave
	ret

;-----------------------------------------------------------------------------;
set_element:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 - r15, care sunt garantati ca nu se modifica 
	; dupa apelarea unei functii, pastrand alinierea stivei
	push r12
	push r13
	push r14
	push r15

	; salvez parametrii pentru a putea utiliza registri la apeluri de functii
	; adresa structurii
	mov r12, rdi
	; valoarea de pus
	mov r13d, esi
	; pozitia
	mov r14d, edx

	; verific daca parametrii respecta regulile
	; iau dimensiunea lui arr, de la offset 8
	mov r15d, dword[r12 + 8]

	; verific daca pozitia primita < dimensiunea actuala structura
	cmp r14, r15
	jge eroare1

	; daca pozitia e valida, iau adresa lui arr
	mov r15, qword[r12]

	; setez elemntul de pe pozitia poz la valoarea dorita
	mov dword[r15 + r14 * 4], r13d

	; pun in rax pozitia 
	mov rax, r14
	jmp setat

eroare1:
	; afisez la stdout mesajul de eroare "Error: len <= pozitia_primita"
	lea rdi, [err1]
	; al 2-lea parametru este pozitia primita
	mov rsi, r14

	; curat rax inainte de printf
	xor rax, rax
	call printf

	; pun codul de eroare in rax ca sa fie valoarea intoarsa de functie
	mov rax, -1

setat: 
	; final de cod

	; restaurez registrii urcati pe stiva
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret

;-----------------------------------------------------------------------------;
get_element:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 - r15, care sunt garantati ca nu se modifica 
	; dupa apelarea unei functii, pastrand alinierea stivei
	push r12
	push r13
	push r14
	push r15

	; salvez parametrii pentru a putea utiliza registri la apeluri de functii
	; adresa structurii
	mov r12, rdi
	; pozitia
	mov r13d, esi

	; verific daca pozitia respecta regula
	; iau dimensiunea lui arr, de la offset 8
	mov r14d, dword[r12 + 8]

	; verific daca pozitia primita < dimensiunea actuala structura
	cmp r13, r14
	jge eroare2

	; daca pozitia e valida, iau adresa lui arr
	mov r15, qword[r12]

	; iau elemntul de pe pozitia poz la valoarea dorita si-l pun in rax
	mov eax, dword[r15 + r13 * 4]
	jmp luat

eroare2:
	; afisez la stdout mesajul de eroare "Error: len <= pozitia_primita"
	lea rdi, [err1]
	; al 2-lea parametru este pozitia primita
	mov rsi, r13

	; curat rax inainte de printf
	xor rax, rax
	call printf

	; pun codul de eroare in rax ca sa fie valoarea intoarsa de functie
	mov rax, -1

luat: 
	; final de cod

	; restaurez registrii urcati pe stiva
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret

;-----------------------------------------------------------------------------;
push_element:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 - r15, care sunt garantati ca nu se modifica 
	; dupa apelarea unei functii, pastrand alinierea stivei
	push r12
	push r13
	push r14
	push r15

	; salvez parametrii pentru a putea utiliza registri la apeluri de functii
	; adresa structurii
	mov r12, rdi
	; elementul
	mov r13d, esi

	; iau dimensiunea lui arr
	mov r14d, dword[r12 + 8]

	; iau capacitatea lui arr
	mov r15d, dword[r12 + 12]

	; compar dimensiunea si capacitatea
	cmp r14, r15
	jge realocare

adaugare:
	; iau adresa lui arr
	mov r15, qword[r12]

	; adaug elementul pe pozitia dim 
	mov dword[r15 + r14 * 4], r13d

	; cresc dimensiunea
	inc dword[r12 + 8]
	jmp adaugat

realocare:
	; pun in rsi dimensiunea
	mov rsi, r14
	; daca capacitatea a fost depasita, o dublez
	shl rsi, 1
	; pun in structura noua capacitate
	mov dword[r12 + 12], esi

	; inmultesc capacitatea cu 4, ca sa trimit 2 * cap * sizeof(int)
	shl rsi, 2

	; pun in rdi adresa lui arr si apelez realloc
	mov rdi, qword[r12]
	call realloc

	; pun adresa intoarsa de realloc in structura
	mov qword[r12], rax

	jmp adaugare

adaugat:
	; pun in rax pozitia unde a fost pus elementul 
	mov rax, r14 

	; restaurez registrii urcati pe stiva
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret

;-----------------------------------------------------------------------------;
pop_element:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 - r15, care sunt garantati ca nu se modifica 
	; dupa apelarea unei functii, pastrand alinierea stivei
	push r12
	push r13
	push r14
	push r15

	; salvez parametrul pentru a putea utiliza registri la apeluri de functii
	; adresa structurii
	mov r12, rdi

	; iau adresa lui arr
	mov r13, qword[r12]

	; iau dimensiunea
	mov r14d, dword[r12 + 8]
	; verific daca am elemente in arr
	cmp r14, 0
	je eroare3

	; iau elementul de pe ultima pozitie 
	mov r15d, dword[r13 + r14 * 4 - 4]

	; sterg elementul de pe ultima pozitie, scad dimensiunea
	mov dword[r13 + r14 * 4 - 4], 0
	dec r14
	; pun noul dim in structura
	mov dword[r12 + 8], r14d

	; inmultesc dimensiunea cu 2
	shl r14, 1
	; verific daca dimensiunea a ajuns la jumatatea capacitatii
	cmp r14d, dword[r12 + 12]
	jg sters

	; de asemenea, capacitatea nu poate fi mai mica de 1, 
	; chiar daca vectorul e gol, asadar verific
	cmp dword[r12 + 12], 1
	je sters

	; injumatatesc capacitatea, deoarece dim <= cap/2
	mov r14d, dword[r12 + 12]
	; impart la 2
	shr r14, 1
	; pun capacitatea injumatatita in structura
	mov dword[r12 + 12], r14d

	; pun in rdi adresa lui arr
	mov rdi, r13
	; inmultitesc noua capacitate cu sizeof(int)
	shl r14, 2
	; pun in rsi nr. de octeti si apelez realloc
	mov rsi, r14
	call realloc

	; pun adresa din rax
	mov qword[r12], rax
	jmp sters

eroare3:
	; afisez la stdout mesajul de eroare "The vector is empty"
	lea rdi, [err2]
	xor rax, rax
	call printf
	; returnes -1
	mov rax, -1
	jmp final

sters:
	; final de cod
	mov rax, r15

final:

	; restaurez registrii urcati pe stiva
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret

;-----------------------------------------------------------------------------;
print_vector:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 - r15, care sunt garantati ca nu se modifica 
	; dupa apelarea unei functii, pastrand alinierea stivei
	push r12
	push r13
	push r14
	push r15

	; salvez parametrul pentru a putea utiliza registri la apeluri de functii
	; adresa structurii
	mov r12, rdi

	; iau adresa lui arr
	mov r13, qword[r12]

	; afisez prima parte din sirul de formatare
	lea rdi, [start_print]
	xor rax, rax
	call printf

	; contor
	xor r14, r14
afisare_elem_si_gol:
	; verific daca am ajuns la capacitate
	cmp r14d, dword[r12 + 12]
	jge print_final

	; verific daca am ajuns la dimensiune
	cmp r14d, dword[r12 + 8]
	jge print_gol

print_elem:
	; afisez elementele din vector
	; pun in rdi formatul [%d]
	lea rdi, [elem_print]
	; pun in rsi elementul curent
	mov esi, dword[r13 + r14 * 4]
	xor rax, rax
	call printf
	jmp incrementare

print_gol:
	; afisez [] pana la capacitate
	; pun in rdi formatul []
	lea rdi, [gol_print]
	xor rax, rax
	call printf

incrementare:
	; incrementare contor
	inc r14
	jmp afisare_elem_si_gol

print_final:
	; afisez ultima parte a sirului de formatare
	lea rdi, [final_print]
	; parametru 2 - dim
	mov esi, dword[r12 + 8]
	; parametru 3 - cap
	mov edx, dword[r12 + 12]
	xor rax, rax
	call printf

	; restaurez registrii urcati pe stiva
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret

;-----------------------------------------------------------------------------;
free_vector:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 si r13, care sunt garantati ca nu se modifica 
	; dupa apelarea unei functii, pastrand alinierea stivei
	push r12
	push r13

	; salvez parametrul pentru a putea utiliza registri la apeluri de functii
	mov r12, rdi

	; iau adresa structurii
	mov r13, [r12]

	; verific daca adresa e deja NULL
	cmp r13, 0
	je gata

	; iau adresa lui arr si il eliberez 
	mov rdi, qword[r13]
	call free

	; eliberez adresa structurii
	mov rdi, r13
	call free 

	; setez adresa structurii la NULL
	mov qword[r12], 0

gata:
	;final de cod

	; restaurez registrii urcati pe stiva
	pop r13
	pop r12

	leave
	ret
