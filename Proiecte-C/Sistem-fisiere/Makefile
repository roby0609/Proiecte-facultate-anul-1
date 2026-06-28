CC = gcc
CFLAGS = -Wall -Wextra -g
build: search_index
search_index: sistem_fisiere.c
	$(CC) $(CFLAGS) sistem_fisiere.c -o search_index
run:
	./search_index
clean:
	rm -f search_index