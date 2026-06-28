#include <stdio.h>
#include <stdlib.h>

extern int my_printf(const char *format, ...);

int main() {
    my_printf("--- Demonstratie 1: Formatari de baza ---\n");
    my_printf("Hello din %s, litera mea preferata este %c si numarul este %lu.\n\n", "Alex", 'x', 67lu);

    my_printf("--- Demonstratie 2: Specificatori alternati ---\n");
    my_printf("%s %lu %c %s %lu\n\n", "Real", 15lu, '-', "Barca", 5lu);

    my_printf("--- Demonstratie 3: Argumente pe stiva ---\n");
    my_printf("%lu %lu %lu %lu %lu %lu %lu %lu %lu %s %s %c %c\n", 
              18lu, 17lu, 16lu, 15lu, 14lu, 13lu, 12lu, 11lu, 10lu, 
              "9", "8", '3', '2');

    return 0;
}