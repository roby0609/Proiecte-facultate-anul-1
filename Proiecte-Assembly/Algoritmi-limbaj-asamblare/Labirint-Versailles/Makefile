CC = gcc
ASM = nasm

CFLAGS = -Wall -Wextra -g -no-pie
ASMFLAGS = -f elf64 -g

TARGET_EXEC = labyrinth

OBJS = main.o labyrinth.o

$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(CFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

labyrinth.o: labyrinth.asm
	$(ASM) $(ASMFLAGS) $< -o $@

.PHONY: clean

clean:
	rm -f *.o $(TARGET_EXEC)