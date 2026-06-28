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
global apply_delay

; void apply_delay(struct flight* flights, int nrFlights)
; rdi = struct flight *flightss
; rsi = int nrFlights
apply_delay:
	push rbp
	mov rbp, rsp
	push rbx
	push r12
	push r13
	push r14
	push r15

	; initializare contor pt. vectorul de structuri
	xor rcx, rcx
	; curatare rdx si rax pt. div si mul
	xor rdx, rdx
	xor rax, rax

parcurgere_zboruri:
	; iau adresa zborului curent: [rdi + rcx * sizeof(struc flight)]
	mov rax, rcx
	; dimensiunea structurii
	mov r9, 42
	mul r9
	lea rbx, [rdi + rax]

	;------MINUTE------;
	; iau minutul plecarii
	mov dl, byte[rbx + 40]
	; adun minutele de intarziere la minutul plecarii
	add byte[rbx + 34], dl
	; curat surplusul de la plecare
	xor r10, r10
	; compar noua valoare cu 60 si daca este >= resetez 
	cmp byte[rbx + 34], 60
	jb adaugare_intarziere_minut_sosire

resetare_minut_plecare:
	; pun 60 in r9 pentru impartire
	mov r9, 60
	; pun in rax minutul plecarii 
	movzx rax, byte[rbx + 34]
	xor rdx, rdx
	div r9
	; pun restul impartirii minutelor la 60, ca sa raman in intervalul [0,59)
	mov byte[rbx + 34], dl
	; retin daca a ramas o ora in plus (catul impartirii minutelor la 60)
	mov r10, rax


adaugare_intarziere_minut_sosire:
	; reiau valuarea de intarziere a minutelor, a fost suprascrisa la div
	mov dl, byte[rbx + 40]
	; adun minutele de intarziere la minutul sosirii
	add byte[rbx + 37], dl
	; curat surplusul de la sosire
	xor r11, r11
	; compar noua valoare cu 60 si daca este >= resetez 
	cmp byte[rbx + 37], 60
	jb ore

    ; resetare minut sosire daca depaseste 60
	mov r9, 60
	; pun in rax munutul sosirii pt. impartire
	movzx rax, byte[rbx + 37]
	xor rdx, rdx
	div r9
	; pun restul impartirii minutelor la 60, ca sa raman in intervalul [0,59)
	mov byte[rbx + 37], dl
	; retin daca a ramas o ora in plus (catul impartirii minutelor la 60)
	; gasesc catul in rax
	mov r11, rax

ore:
	;------ORE------;
	; iau ora plecarii
	movzx rdx, byte[rbx + 41]
	; adun orele de intarziere la ora plecarii
	add byte[rbx + 33], dl
	; surplus de la minute
	add byte[rbx + 33], r10b
	; resetez surplusul de la plecare
	xor r10, r10
	; compar noua valoare cu 24 si daca este >= resetez 
	cmp byte[rbx + 33], 24
	jb adaugare_intarziere_ora_sosire

resetare_ora_plecare:
	; pun 24 in r9 pt. impartire
	mov r9, 24
	; pun in rax ora plecarii pt
	movzx rax, byte[rbx + 33]
	xor rdx, rdx
	div r9
	; pun restul impartirii orelor la 24, ca sa raman in intervalul [0,24)
	mov byte[rbx + 33], dl
	; retin daca a ramas vreo zi in plus (catul impartirii minutelor la 24)
	mov r10, rax

adaugare_intarziere_ora_sosire:
	; reiau valoarea de intarziere a orelor, a fost suprascrisa la div
	mov dl, byte[rbx + 41]
	; adun orele de intarziere la ora sosirii
	add byte[rbx + 36], dl
	; surplus de la minute
	add byte[rbx + 36], r11b
	; resetez surplusul de la sosire
	xor r11, r11
	; compar noua valoare cu 24 si daca este >= resetez 
	cmp byte[rbx + 36], 24
	jb zile

	; resetare ora sosire daca depaseste 24
	mov r9, 24
	; pun in rax ora sosirii pt. impartire
	movzx rax, byte[rbx + 36]
	xor rdx, rdx
	div r9
	; pun restul impartirii orelor la 24, ca sa raman in intervalul [0,24)
	mov byte[rbx + 36], dl
	; retin daca a ramas vreo zi in plus (catul impartirii minutelor la 24)
	; gasesc catul in rax
	mov r11, rax

zile:
	;------ZILE------;
	; adun surplusul de la ore la ziua plecarii
	add byte[rbx + 32], r10b
	; adun surplusul de la ore la ziua sosirii
	add byte[rbx + 35], r11b

	;verificare daca am ajuns la finalul vectorului
	inc rcx
	cmp rcx, rsi
	jb parcurgere_zboruri

	pop r15
	pop r14
	pop r13
	pop r12
	pop rbx
	pop rbp
	ret
