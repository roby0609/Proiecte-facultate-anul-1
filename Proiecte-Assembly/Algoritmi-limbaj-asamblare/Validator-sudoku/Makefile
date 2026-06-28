CC = gcc
ASM = nasm

CFLAGS = -Wall -Wextra -g -no-pie
ASMFLAGS = -f elf64 -g

TARGET_EXEC = sudoku

OBJS = main.o check_sudoku.o

$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(CFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

check_sudoku.o: check_sudoku.asm
	$(ASM) $(ASMFLAGS) $< -o $@

.PHONY: clean

clean:
	rm -f *.o $(TARGET_EXEC)