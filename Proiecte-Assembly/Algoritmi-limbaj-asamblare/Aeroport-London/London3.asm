struc flight
	.destination: resb 32				; offset 0 
	.departingTime.day: resb 1			; offset 32	
	.departingTime.hour: resb 1			; offset 33	
	.departingTime.minutes: resb 1		; offset 34
	.arrivingTime.day: resb 1			; offset 35
	.arrivingTime.hour: resb 1			; offset 36
	.arrivingTime.minutes: resb 1		; offset 37
	.bag_weight: resw 1					; offset 38
	.delayMinutes: resb 1				; offset 40
	.delayHours: resb 1					; offset 41
endstruc


section .text

global sort_and_return

; int sort_and_return(struct flight* flights, int nrFlights, 
;                      struct flight* bestFlight, char destination[32])
; rdi = flights (pointer)
; rsi = nrFlights (value)
; rdx = bestFlight (pointer to pre-allocated struct)
; rcx = destination (pointer to 32-byte string)
sort_and_return:
	push rbp
	mov rbp, rsp
	push rbx
	push r12
	push r13
	push r14
	push r15

	; salvez adresa din rdx
	lea r10, [rdx]
	; parcurg vectorul o singura data si 
	; retin indicele la care se afla cel mai bun zbor
	mov r15, -1

	; initializare contor pt. parcurgere
	xor r8, r8	
parcurgere_vector:
	; iau adresa zborului curent: [rdi + r8 * sizeof(struc flight)]
	mov rax, r8
	; dimensiunea structurii
	mov r14, 42
	mul r14
	lea rbx, [rdi + rax]

	; initializare contor verificare destinatie
	xor r9, r9	
destinatie:
	; verific daca am ajuns la finalul sirului
	cmp byte[rcx + r9], 0
	je zbor_bun
	; compar octet cu octet destinatia zborului cu cea cautata
	mov al, byte[rcx + r9]
	cmp byte[rbx + r9], al
	; daca cel putin 1 litera e diferita, atunci zborul e invalid
	jne pas
	inc r9
	jmp destinatie

zbor_bun:
	; am gasit un zbor bun
	; verific daca e primul zbor
	cmp r15, -1
	jne comparare
	; daca e primul, doar salvez indicele la care se afla
	mov r15, r8
	jmp pas

comparare:
	; daca mai aveam un zbor, compar in ordinea (ziua->ora->minutul->greutatea)
	; iau adresa zborului de la indicele din r15
	mov rax, r15
	; dimensiunea structurii
	mov r14, 42
	mul r14
	lea r13, [rdi + rax]
	; iau ziua zborului curent
	mov al, byte[rbx + 35]
	; compar ziua 
	cmp al, byte[r13 + 35]
	; ziua curenta > ziua zborului de la r15 => zborul nou nu e mai bun
	ja pas
	; ziua curenta = ziua zborului de la r15 => urmatorul filtru
	je ora
	; ziua curenta < ziua zborului de la r15 => zborul nou e mai bun
	mov r15, r8 
	jmp pas

ora:
	; iau ora zborului curent
	mov al, byte[rbx + 36]
	; compar ora
	cmp al, byte[r13 + 36]
	; ora curenta > ora zborului de la r15 => zborul nou nu e mai bun
	ja pas
	; ora curenta = ora zborului de la r15 => urmatorul filtru
	je minut
	; ora curenta < ora zborului de la r15 => zborul nou e mai bun
	mov r15, r8 
	jmp pas

minut:
	; iau minutul zborului curent
	mov al, byte[rbx + 37]
	; compar minutul
	cmp al, byte[r13 + 37]
	; minutul curent > minutul zborului de la r15 => zborul nou nu e mai bun
	ja pas
	; minutul curent = minutul zborului de la r15 => urmatorul filtru
	je bagaj
	; minutul curent < minutul zborului de la r15 => zborul nou e mai bun
	mov r15, r8 
	jmp pas

bagaj:
	; iau bagajul zborului curent
	mov ax, word[rbx + 38]
	; compar bagajul
	cmp ax, word[r13 + 38]
	; bagajul curent <= bagajul zborului de la r15 ==> zborul nou nu e mai bun
	jae pas
	; bagajul curent > minutul zborului de la r15 > zborul nou e mai bun
	mov r15, r8 

pas:
	; verific daca am ajuns la finalul vectorului
	inc r8
	cmp r8, rsi
	jb parcurgere_vector

	; dupa ce am terminat de parcurs, verific daca am vreun zbor bun
	cmp r15, -1
	je invalid

	; copiez datele octet cu octet la adresa din rdx
	; calculez adresa de inceput a structurii bune
	mov rax, r15
	; dimensiunea structurii
	mov r14, 42
	mul r14
	lea r13, [rdi + rax]
	; contor pentru copiere
	xor r9, r9
copiere:
	mov al, byte[r13 + r9]
	mov byte[r10 + r9], al
	inc r9
	; dimensiunea structurii
	cmp r9, 42
	jb copiere
	jmp valid

invalid:
	; pun 0 in rax si las rdx null
	mov rax, 0
	xor r10, r10
	jmp final

valid:
	; pun 1 in rax
	mov rax, 1

final:

	pop r15
	pop r14
	pop r13
	pop r12
	pop rbx
	pop rbp
	ret