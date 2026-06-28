section .note.GNU-stack

extern putc
extern stdout

section .text

global my_printf

my_printf:
	push rbp
	mov rbp, rsp
	xor rax, rax

	; ca sa fie cat mai simpla parcurgerea parametrilor care trebuie printati,
	; ii voi urca pe stiva in ordine inversa si astfel voi avea toti parametrii
	; intr o zona aproape continua
	; ii pot lua pe rand, cu un contor, de la rbp-40 (primul parametru - rsi)
	; pana la rbp-8 (al 5-lea - r9) si apoi, dupa rbp si rbp+8 (rip),
	; voi avea restul de parametri, daca exista (rbp+16, rbp+24,...)
	push r9
	push r8
	push rcx
	push rdx
	push rsi

	; salvez pe stiva registrele r12-r15 si rbx,
	; care nu trebuie modificate in functie
	push r12
	push r13
	push r14
	push r15
	push rbx

	; salvez adresa sirului pentru a putea folosi rdi la putc
	mov r12, rdi

	; initializare contor caractere din sir
	xor r13, r13

	; initializare offset parametrii de pe stiva cu -40,
	; unde se afla primul parametru pe care l-am urcat (rbp-40)
	mov r14, -40

parcurgere:
	; iau caracterul curent din sir 
	movzx r11, byte[r12 + r13]

	; verific daca am ajuns la finalul sirului
	test r11, r11
	jz gata

	; verific daca caracterul curent este '%' - ASCII 37,
	; caz in care iau descriptorul de printare de dupa
	cmp r11, 37
	je descriptor

	; altfel, daca nu e descriptor de printare, afisez direct caracterul
	mov rdi, r11
	; pun in rsi, stdout
	mov rsi, qword[stdout]
	call putc

incrementare_cnt:
	; incrementez contorul de caractere din sir si continui parcurgerea
	inc r13
	jmp parcurgere

descriptor:
	; incrementare contor caractere ca sa trec dupa '%'
	inc r13
	; iau litera de dupa '%' si verific daca este 's', 'c' sau 'l'
	movzx r11, byte[r12 + r13]

	; extrag parametrul curent de pe stiva de la offsetul din r14
	mov r15, qword[rbp + r14]

	; incrementez offsetul pentru parametri
	add r14, 8

	; verific daca am ajuns la rbp+0, ca sa sar peste rbp si rip
	cmp r14, 0
	jne parametru
	; daca am ajuns la rbp, sar peste rbp si rip -> 16 octeti
	add r14, 16

parametru:
	; daca e 'c' - ASCII 99
	cmp r11, 99
	je caracter

	; daca e 'l' - ASCII 108
	cmp r11, 108
	je uint

	; daca e 's' - ASCII 115
	; initializez contor caractere din string-ul de printat
	xor rbx, rbx
	; verific de siguranta, desi e ultima varianta posibila
	cmp r11, 115
	je sir

caracter:
	; printez caracterul de la offset-ul din r14
	; pun in rdi parametrul
	mov rdi, r15
	; pun in rsi, stdout
	mov rsi, qword[stdout]
	call putc
	; continui parcurgerea
	jmp incrementare_cnt

uint:
	; cresc contorul de caractere din sir ca sa sar peste 'u' din %lu
	inc r13

	; verific daca am primit ca parametru chiar 0
	cmp r15, 0
	jne nenul

	; pun in rdi '0' -> 48 ASCII si apelez putc
	mov rdi, 48
	; pun in rsi, stdout
	mov rsi, qword[stdout]
	call putc
	jmp incrementare_cnt

nenul:
	; initializez contorul de cifre ale numarului
	xor rbx, rbx
	; pun in rax valoarea din r15
	mov rax, r15
parcurgere_uint:
	; verific daca am terminat numarul (nu a mai ramas nimic in rax)
	cmp rax, 0
	je afisare_uint

	; impart numarul la 10 ca sa iau ultima cifra (restul)
	mov r8, 10
	xor rdx, rdx
	div r8

	; iau restul din rdx si adun '0' -> 48 ca sa obtin codul ASCII
	add rdx, 48

	; urc pe stiva cifrele pentru a le afisa in ordinea corecta
	; deoarece fac parcurgerea de la finalul numarului spre inceput
	push rdx 
	; pastrez stiva aliniata la 16
	sub rsp, 8

	; incrementez contorul de cifre
	inc rbx
	jmp parcurgere_uint

afisare_uint:
	; verific daca mai am cifre de afisat
	cmp rbx, 0
	je incrementare_cnt
	; tin stiva aliniata la 16
	add rsp, 8
	; pun in rdi cifra de pe stiva si afisez
	pop rdi
	; pun in rsi, stdout
	mov rsi, qword[stdout]
	call putc

	; decrementare contor de cifre
	dec rbx
	jmp afisare_uint

sir:
	; printez string-ul transmis prin parametrul curent din r15
	; pun litera curenta in rdi
	movzx rdi, byte[r15 + rbx]

	; verific daca am ajuns la final de string
	cmp rdi, 0
	je incrementare_cnt

	; pun in rsi, stdout
	mov rsi, qword[stdout]
	; apelez putc
	call putc

	; incrementare contor si continuare afisare
	inc rbx
	jmp sir

gata:
	; final de cod

	; scot de pe stiva registrele salvate
	pop rbx
	pop r15
	pop r14
	pop r13
	pop r12

	leave
	ret
