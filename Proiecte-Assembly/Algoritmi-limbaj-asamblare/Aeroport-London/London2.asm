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

global filter_flights

; void filter_flights(struct flight* origFlights, struct flight* finalFlights
;						 int* nrFlights, int min_bag_weight)
; rdi = struct flight *origFlights
; rsi = struct flight *finalFlights
; rdx = int *nrFlights
; rcx = int min_bag_weight
filter_flights:
	push rbp
	mov rbp, rsp
	push rbx
	push r12
	push r13
	push r14
	push r15

	; salvez adresa din rdx pt. rezultatul final
	lea r15, [rdx]
	; initializare contor pentru vectorul initial de zboruri
	xor r8, r8
	; initializare contor pentru vectorul final de zboruri
	xor r9, r9
	; curat rax si rdx pt div si mul
	xor rax, rax
	xor rdx, rdx

parcurgere_vector_initial:
	; iau adresa zborului curent: [rdi + r8 * sizeof(struc flight)]
	mov rax, r8
	; dimensiunea structurii
	mov r14, 42
	mul r14
	lea rbx, [rdi + rax]
	; compar greutatea bagajelor din zborul curent cu cea minima
	movzx r12, word[rbx + 38]
	cmp r12d, ecx
	jb zbor_invalid

	;---COPIERE ZBOR IN NOUL VECTOR---;
	; iau adresa din noul vector unde sa pun zborul
	mov rax, r9
	; dimensiunea structurii
	mov r14, 42
	mul r14
	lea rdx, [rsi + rax]
	; copiez octet cu octet la adresa din rdx
	; initializare contor mutare
	xor r10, r10
copiere_date:
	; mut cate un octet din cei 42 ai structurii
	mov r11b, byte[rbx + r10]
	mov byte[rdx + r10], r11b
	inc r10
	; dimensiunea structurii
	cmp r10, 42
	jl copiere_date

	;incrementare contor vector final
	inc r9

zbor_invalid:
	; incrementare contor vector initial
	inc r8
	mov r13d, dword[r15]
	cmp r8, r13
	jl parcurgere_vector_initial

	; in r9 am numarul de zboruri valide. le copiez la adresa din rdx
	mov dword[r15], r9d

	pop r15
	pop r14
	pop r13
	pop r12
	pop rbx
	pop rbp
	ret

	leave
	ret