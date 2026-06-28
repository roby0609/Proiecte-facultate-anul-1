CC = gcc
ASM = nasm

CFLAGS = -Wall -Wextra -g -no-pie
ASMFLAGS = -f elf64 -g

TARGET_EXEC = diverse

OBJS = main.o diverse.o

$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(CFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

diverse.o: diverse.asm
	$(ASM) $(ASMFLAGS) $< -o $@

.PHONY: clean

clean:
	rm -f *.o $(TARGET_EXEC)