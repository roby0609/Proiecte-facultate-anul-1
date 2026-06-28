CC = gcc
CFLAGS = -Wall -Wextra -g -std=c99

all: itinerar criptare valiza cheltuieli

itinerar: itinerar.c
	$(CC) $(CFLAGS) itinerar.c -o itinerar

criptare: criptare.c
	$(CC) $(CFLAGS) criptare.c -o criptare

valiza: valiza.c
	$(CC) $(CFLAGS) valiza.c -o valiza

cheltuieli: cheltuieli.c
	$(CC) $(CFLAGS) cheltuieli.c -o cheltuieli

clean:
	rm -f itinerar criptare valiza cheltuieli