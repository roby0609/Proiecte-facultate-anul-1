CC = gcc
ASM = nasm

CFLAGS = -Wall -Wextra -g -no-pie
ASMFLAGS = -f elf64 -g

TARGET_EXEC = monaco

OBJS = main.o monaco.o

$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(CFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

monaco.o: monaco.asm
	$(ASM) $(ASMFLAGS) $< -o $@

.PHONY: clean

clean:
	rm -f *.o $(TARGET_EXEC)