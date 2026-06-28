all: vigenere autofill generator_parole

vigenere: vigenere.c
	gcc -Wall -std=c99 vigenere.c -o vigenere

autofill: autofill.c
	gcc -Wall -std=c99 autofill.c -o autofill

generator_parole: generator_parole.c
	gcc -Wall -std=c99 generator_parole.c -o generator_parole

clean:
	rm vigenere
	rm autofill
	rm generator_parole
