section .text

global check_column
global check_row
global check_box

; int check_row(int **array, int size, int rowNr)
; rdi = int **array
; rsi = int size
; rdx = int rowNr
check_row:
	push rbp
	mov rbp, rsp
	push rbx
	push r12
	push r13
	push r14
	push r15

	; salvez numarul liniei pentru ca folosesc rdx la mul
	mov r13, rdx
	; golire rdx pt. mul
	xor rdx, rdx
	; initializare contor
	xor rcx, rcx
	; initializare suma
	xor r12d, r12d
	; initializare produs
	mov rax, 1

	; iau din rdi randul cautat
	mov r8, [rdi + r13 * 8]

parcurgere_rand:
	; iau elementul curent
	mov ebx, dword[r8 + 4 * rcx]
	add r12d, ebx
	mul rbx
	inc rcx
	cmp rcx, rsi
	jl parcurgere_rand

	; mut produsul in alt registru ca sa pot folosi rax pt. mul
	mov r15, rax

	; calculez dim*(dim+1)/2
	mov rax, rsi
	inc rax
	mul rsi
	; impartire la 2
	shr rax, 1
	; compar suma de pe rand cu dim*(dim+1)/2
	cmp r12, rax
	jne invalid_rand

	; daca suma a verificat relatia, trebuie ca si produs=dim! sa se verifice
	mov rax, 1
	; initializez produsul si contorul pentru factorial cu 1 
	mov rbx, 1
factorial_rand:
	mul rbx
	inc rbx
	cmp rbx, rsi
	jle factorial_rand

	cmp rax, r15 
	jne invalid_rand

	; randul este valid, deci pun 1 in rax 
	mov rax, 1
	jmp stop_rand

invalid_rand:
	; randul nu e valid
	xor rax, rax

stop_rand:

	pop r15
	pop r14
	pop r13
	pop r12
	pop rbx
	pop rbp
	ret 


; int check_column(int **array, int size, int columnNr)
; rdi = int **array
; rsi = int size
; rdx = int columnNr
check_column:
	push rbp
	mov rbp, rsp
	push rbx
	push r12
	push r13
	push r14
	push r15

	; salvez numarul coloanei pentru ca folosesc rdx la mul
	mov r13, rdx
	; golire rdx pt. mul
	xor rdx, rdx
	; initializare contor
	xor rcx, rcx
	; initializare suma
	xor r12d, r12d
	; initializare produs
	mov rax, 1

parcurgere_pe_randuri:
	; iau din rdi randul curent
	mov r8, [rdi + rcx * 8]
	; iau elementul de pe coloana cautata
	mov ebx, dword[r8 + 4 * r13]
	add r12d, ebx
	mul rbx
	inc rcx
	cmp rcx, rsi
	jl parcurgere_pe_randuri

	; mut produsul in alt registru ca sa pot folosi rax pt. mul
	mov r15, rax

	; calculez dim*(dim+1)/2
	mov rax, rsi
	inc rax
	mul rsi
	; impartire la 2
	shr rax, 1
	; compar suma de pe coloana cu dim*(dim+1)/2
	cmp r12, rax
	jne invalid_col

	; daca suma a verificat relatia, trebuie ca si produs=dim! sa se verifice
	mov rax, 1
	; initializez produsul si contorul pentru factorial cu 1
	mov rbx, 1
factorial_col:
	mul rbx
	inc rbx
	cmp rbx, rsi
	jle factorial_col

	cmp rax, r15 
	jne invalid_col

	; coloana este valida, deci pun 1 in rax 
	mov rax, 1
	jmp stop_col

invalid_col:
	; coloana nu e valida
	xor rax, rax

stop_col:

	pop r15
	pop r14
	pop r13
	pop r12
	pop rbx
	pop rbp
	ret


; int check_box(int **array, int size, int boxNr)
; rdi = int **array
; rsi = int size
; rdx = int boxNr
check_box:
	push rbp
	mov rbp, rsp
	push rbx
	push r12
	push r13
	push r14
	push r15

	; aflu radical din rsi ca sa stiu dimensiunea patratelului de verificat
	; rsi poate fi 4, 9 sau 16
dim_4:
	; compar dim cu 4
	cmp rsi, 4
	jne dim_9
	; salvez radical din dim
	mov r9, 2
	jmp algoritm

dim_9:
	; compar dim cu 9
	cmp rsi, 9
	jne dim_16
	; salvez radical din dim
	mov r9, 3
	jmp algoritm

dim_16:
	; salvez radical din dim
	mov r9, 4

algoritm:
	; iau randul de inceput al casutei
	; dupa formula: (nr_casuta / dim_casuta) * dim_casuta
	mov rax, rdx
	xor rdx, rdx
	div r9
	;iau restul pentru coloana
	mov r11, rdx
	mul r9
	mov r10, rax

	; iau coloana de inceput al casutei
	; dupa formula: (nr_casuta % dim_casuta) * dim_casuta
	mov rax, r9
	mul r11
	mov r11, rax

	; golire rdx pt. mul
	xor rdx, rdx
	; initializare contor linii
	xor rcx, rcx
	; initializare suma
	xor r12d, r12d
	; initializare produs
	mov rax, 1

parcurgere_randuri:
	; adun inceputul casutei cu contorul
	mov r13, r10
	add r13, rcx
	; iau din rdi randul curent: [rdi + (r10 + rcx) * 8]
	mov r8, [rdi + r13 * 8]

	; initializare contor coloane
	xor r14, r14
parcurgere_coloane:
	; adun inceputul casutei cu contorul
	mov r13, r11
	add r13, r14
	; iau elementul de pe coloana: [r8 + (r11 + r14) * 4]
	mov ebx, dword[r8 + 4 * r13]
	add r12d, ebx
	mul rbx
	inc r14
	; verific daca am ajuns la finalul unui rand din cutie
	cmp r14, r9
	jl parcurgere_coloane

	; trec la urmatorul rand
	inc rcx
	cmp rcx, r9
	jl parcurgere_randuri

	; mut produsul in alt registru ca sa pot folosi rax pt. mul
	mov r15, rax

	; calculez dim*(dim+1)/2
	mov rax, rsi
	inc rax
	mul rsi
	; impartire la 2
	shr rax, 1
	; compar suma din casuta cu dim*(dim+1)/2
	cmp r12, rax
	jne invalid_casuta

	; daca suma a verificat relatia, trebuie ca si produs=dim! sa se verifice
	mov rax, 1
	; initializez produsul si contorul pentru factorial cu 1
	mov rbx, 1
factorial_casuta:
	mul rbx
	inc rbx
	cmp rbx, rsi
	jle factorial_casuta

	cmp rax, r15 
	jne invalid_casuta

	; casuta este valida, deci pun 1 in rax 
	mov rax, 1
	jmp stop_casuta

invalid_casuta:
	; casuta nu e valida
	xor rax, rax

stop_casuta:

	pop r15
	pop r14
	pop r13
	pop r12
	pop rbx
	pop rbp
	ret
