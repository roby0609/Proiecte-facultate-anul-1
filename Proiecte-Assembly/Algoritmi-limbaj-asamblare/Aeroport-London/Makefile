CC = gcc
ASM = nasm

CFLAGS = -Wall -Wextra -g -no-pie
ASMFLAGS = -f elf64 -g

TARGET_EXEC = london

OBJS = main.o London1.o London2.o London3.o

$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(CFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

London1.o: London1.asm
	$(ASM) $(ASMFLAGS) $< -o $@

London2.o: London2.asm
	$(ASM) $(ASMFLAGS) $< -o $@

London3.o: London3.asm
	$(ASM) $(ASMFLAGS) $< -o $@

.PHONY: clean

clean:
	rm -f *.o $(TARGET_EXEC)