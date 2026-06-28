section .note.GNU-stack

extern malloc

section .text

global check_langford
global generate_langford_sequences

check_langford:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 - r15
	push r12
	push r13
	push r14
	push r15

	; salvez parametrii pentru a putea utiliza registri la apeluri de functii
	; adresa secventei
	mov r12, rdi
	; lungimea secventei
	mov r13d, esi

	; contor
	xor r10, r10
	; folosesc rax sa marchez bitul daca am folosit acea pozitie
	xor rax, rax
	; folosesc r8 sa marchez bitul daca am folosit acel element
	; pentru cazuri extreme (folosire repetata a unei cifre)
	xor r8, r8

	; parcurg secventa si verific daca e valida
parcurgere:
	; verific daca am parcurs toata secventa
	cmp r10, r13
	jge corect

	; iau cifra curent
	mov r15d, dword[r12 + r10 * 4]

	; daca bitul de pe pozitia curenta e setat, 
	; inseamna ca a fost perechea cuiva, trec mai departe
	; pun contorul in rcx ca sa-l folosesc la shl
	mov rcx, r10
	; formez masca
	mov r11, 1
	; shiftez la stanga cu cl pozitii
	shl r11, cl
	; aplic masca peste rax si daca e nenula, 
	; inseamna ca am vizitat deja elememtul
	and r11, rax
	jnz incrementare

	; verific daca numarul e pozitiv si >=1
	cmp r15, 1
	jl gresit

	; daca bitul de pe pozitia bitului al n lea este setat,
	; am mai avut dupa prima pereche, acea cifra inseamna ca e gresit
	; n = cifra reprezentata zecimal de r15, cea curenta
	mov rcx, r15
	; formez masca
	mov r11, 1
	; shiftez la stanga cu cl pozitii
	shl r11, cl
	; aplic masca peste r8 si daca e nenula, 
	; inseamna ca am folosit deja cifra
	and r11, r8
	jnz gresit

	; calculez pozitia la care ar trebui sa se afle perechea lui k
	; asa incat sa aiba k elemente intre ele
	; poz pereche = poz + k + 1
	mov rdx, r15
	; aun contorul
	add rdx, r10
	; incrementez
	inc rdx

	; verific daca pozitia a ramas inauntrul vectorului
	cmp rdx, r13
	jge gresit

	; iau numarul de la pozitia pereche
	mov r14d, dword[r12 + rdx * 4]

	; compar cele 2 numere
	cmp r15, r14
	; daca sunt diferite, secventa nu e corecta
	jne gresit

	; daca au fost egale, marchez a 2-a aparitie cu 0 ca sa nu repet
	; salvez noua pozitie in cl ca sa folosesc la shl
	mov rcx, rdx
	; formez masca
	mov r11, 1
	; shiftez cu rdx pozitii
	shl r11, cl
	or rax, r11

	; de asemenea, marchez in r8 cifra folosita
	mov rcx, r15
	; formez masca
	mov r11, 1
	; shiftez cu r15 pozitii
	shl r11, cl
	or r8, r11

incrementare:
	; incrementare contor si continuare parcurgere
	inc r10
	jmp parcurgere

gresit:
	; secventa nu e valida
	; returnez 0
	mov rax, 0 
	jmp final

corect:
	; secventa e valida
	; returnez 1
	mov rax, 1

final:
	; final de cod

	; restaurez registrii urcati pe stiva
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret

generate_langford_sequences:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; salvez registrii r12 - r15 si rbx
	push r12
	push r13
	push r14
	push r15
	push rbx
	; tin stiva aliniata la 16
	sub rsp, 8

	; salvez lungimea din rdi
	mov r12, rdi
	; salvez adresa din rsi
	mov r13, rsi

	; pentru ca o secventa langford sa existe este necesar ca ordinul acesteia
	; modulo 4 sa aiba restul 0 sau 3
	mov rax, r12
	; fac impartirea cu rest la 4
	mov r14, 4
	xor rdx, rdx
	div r14
	; iau restul din rdx si verific daca este 0
	cmp rdx, 0
	je valid
	; verific daca este 3
	cmp rdx, 3
	je valid

	; altfel, este imposibil, asadar opresc programul si intorc NULL
	jmp invalid

valid:
	; n=3
	cmp r12, 3
	je cazul_3
	; n=4
	cmp r12, 4
	je cazul_4
	jmp invalid

cazul_3:
	; scriu numarul de secvente, care este 2, la adresa din r13
	mov dword [r13], 2

	; aloc vectorul de pointeri la solutii -> 2 pointeri * 8 octeti
	mov rdi, 16
	call malloc 

	; iau rezultatul din rax si-l salvez in r14
	mov r14, rax

	; aloc vectorul solutia curenta -> ordinul 3=>lungimea 6 * 4 octeti
	mov rdi, 24
	call malloc

	; iau rezultatul din rax si-l salvez in r15
	mov r15, rax

	; pun vectorul solutie la prima adresa din vectorul de solutii
	mov qword [r14 + 0], r15

	; formez prima solutie
	mov rbx, 0x030102010302
	; initializare contor octeti
	xor rcx, rcx
sol1_3:
	; verific daca am ajuns la finalul secventei
	cmp rcx, 6
	jge sol2_3

	; iau ultimul octet din solutie
	movzx rdx, bl
	; il pun in vectorul solutie
	mov dword [r15 + rcx * 4], edx

	; shifez la dreapta ca sa iau urmatorul octet
	shr rbx, 8
	inc rcx
	jmp sol1_3

sol2_3:
	; aloc vectorul solutia curenta -> ordinul 3 => lungimea 6 * 4 octeti
	mov rdi, 24
	call malloc
	; iau rezultatul din rax si-l salvez in r15
	mov r15, rax
	; pun vectorul solutie la a doua adresa din vectorul de solutii
	mov qword [r14 + 8], r15

	; formez a doua solutie
	mov rbx, 0x020301020103
	; initializare contor octeti
	xor rcx, rcx
formare_sol2_3:
	; verific daca am ajuns la finalul secventei
	cmp rcx, 6
	jge gata

	; iau ultimul octet din solutie
	movzx rdx, bl
	; il pun in vectorul solutie
	mov dword [r15 + rcx * 4], edx

	; shifez la dreapta ca sa iau urmatorul octet
	shr rbx, 8
	inc rcx
	jmp formare_sol2_3

cazul_4:
	; scriu numarul de secvente, care este 2, la adresa din r13
	mov dword [r13], 2

	; aloc vectorul de pointeri la solutii -> 2 pointeri * 8 octeti
	mov rdi, 16
	call malloc 

	; iau rezultatul din rax si-l salvez in r14
	mov r14, rax

	; aloc vectorul solutia curenta -> ordinul 4=>lungimea 8 * 4 octeti
	mov rdi, 32
	call malloc

	; iau rezultatul din rax si-l salvez in r15
	mov r15, rax

	; pun vectorul solutie la prima adresa din vectorul de solutii
	mov qword [r14 + 0], r15

	; formez prima solutie
	mov rbx, 0x0401030102040302
	; initializare contor octeti
	xor rcx, rcx
sol1_4:
	; verific daca am ajuns la finalul secventei
	cmp rcx, 8
	jge sol2_4

	; iau ultimul octet din solutie
	movzx rdx, bl
	; il pun in vectorul solutie
	mov dword [r15 + rcx * 4], edx

	; shifez la dreapta ca sa iau urmatorul octet
	shr rbx, 8
	inc rcx
	jmp sol1_4

sol2_4:
	; aloc vectorul solutia curenta -> ordinul 4 => lungimea 8 * 4 octeti
	mov rdi, 32
	call malloc
	; iau rezultatul din rax si-l salvez in r15
	mov r15, rax
	; pun vectorul solutie la a doua adresa din vectorul de solutii
	mov qword [r14 + 8], r15

	; formez a doua solutie
	mov rbx, 0x0203040201030104
	; initializare contor octeti
	xor rcx, rcx
formare_sol2_4:
	; verific daca am ajuns la finalul secventei
	cmp rcx, 8
	jge gata

	; iau ultimul octet din solutie
	movzx rdx, bl
	; il pun in vectorul solutie
	mov dword [r15 + rcx * 4], edx

	; shifez la dreapta ca sa iau urmatorul octet
	shr rbx, 8
	inc rcx
	jmp formare_sol2_4

invalid:
	; returnez NULL in rax
	xor rax, rax
	; il setez pe n la 0, deoarece nu exista secvente care pot fi generate
	mov dword[r13], 0
	jmp final2

gata:
	; pun adresa vectorului de pointeri in rax pentru return
	mov rax, r14

final2:
	; restaurez registrii urcati pe stiva
	add rsp, 8
	pop rbx
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret
