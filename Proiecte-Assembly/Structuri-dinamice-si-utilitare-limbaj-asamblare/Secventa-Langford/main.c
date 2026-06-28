#include <stdio.h>
#include <stdlib.h>

extern int check_langford(int *sequence, int len);
extern int **generate_langford_sequences(int k, int *seq_num);

void test_generation(int k) {
    int seq_num = 0;
    printf("--- Demonstratie generare pentru k = %d ---\n", k);
    
    int **sequences = generate_langford_sequences(k, &seq_num);
    
    if (sequences == NULL || seq_num == 0) {
        printf("Nu exista secvente Langford pentru k = %d.\n\n", k);
        return;
    }
    
    printf("Au fost gasite %d secvente implementate manual:\n", seq_num);
    for (int i = 0; i < seq_num; i++) {
        printf("Secventa %d: ", i + 1);
        for (int j = 0; j < 2 * k; j++) {
            printf("%d ", sequences[i][j]);
        }
        printf("\n");
        free(sequences[i]);
    }
    free(sequences);
    printf("\n");
}

int main() {
    int len;

    printf("Introduceti lungimea vectorului si elementele:\n");
    
    if (scanf("%d", &len) == 1 && len > 0) {
        int *sequence = malloc(len * sizeof(int));
        if (sequence != NULL) {
            for (int i = 0; i < len; i++) {
                scanf("%d", &sequence[i]);
            }
            
            int result = check_langford(sequence, len);
            
            for (int i = 0; i < len; i++) {
                printf("%d ", sequence[i]);
            }
            if (result == 1) {
                printf("ESTE secventa Langford.\n\n");
            } else {
                printf("NU este secventa Langford.\n\n");
            }
            free(sequence);
        }
    }

    test_generation(3);
    test_generation(4);
    test_generation(5);

    return 0;
}