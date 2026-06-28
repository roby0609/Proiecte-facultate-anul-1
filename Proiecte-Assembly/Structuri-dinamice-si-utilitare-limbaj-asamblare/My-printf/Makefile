CC = gcc
ASM = nasm

CFLAGS = -Wall -Wextra -g -no-pie
ASMFLAGS = -f elf64 -g

TARGET_EXEC = my_printf

OBJS = main.o my_printf.o

$(TARGET_EXEC): $(OBJS)
	$(CC) $(OBJS) -o $@ $(CFLAGS)

main.o: main.c
	$(CC) $(CFLAGS) -c $< -o $@

my_printf.o: my_printf.asm
	$(ASM) $(ASMFLAGS) $< -o $@

.PHONY: clean

clean:
	rm -f *.o $(TARGET_EXEC)