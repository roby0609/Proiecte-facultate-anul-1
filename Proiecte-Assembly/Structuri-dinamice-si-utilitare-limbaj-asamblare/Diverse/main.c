#include <stdio.h>
#include <stdlib.h>
#include <string.h>

extern void ave(char *src, char *dest, int n);
extern void switch_cases(char *src, char *dest);
extern void heavy(int number);
extern void flat_matrix(int *mat, int n);

int main() {
    char op[20];

    while (scanf("%s", op) != EOF) {
        if (strcmp(op, "ave") == 0) {
            char src[100];
            char dest[100] = {0};
            int n;
            if (scanf("%s %d", src, &n) == 2) {
                ave(src, dest, n);
                printf("%s\n", dest);
            }
        } 
        else if (strcmp(op, "switch") == 0) {
            char src[100];
            char dest[100] = {0};
            if (scanf("%s", src) == 1) {
                switch_cases(src, dest);
                printf("%s\n", dest);
            }
        } 
        else if (strcmp(op, "heavy") == 0) {
            int num;
            if (scanf("%d", &num) == 1) {
                heavy(num);
            }
        } 
        else if (strcmp(op, "matrix") == 0) {
            int n;
            if (scanf("%d", &n) == 1 && n > 0) {
                int *mat = malloc(n * n * sizeof(int));
                if (mat != NULL) {
                    for (int i = 0; i < n * n; i++) {
                        scanf("%d", &mat[i]);
                    }
                    flat_matrix(mat, n);
                    free(mat);
                }
            }
        } 
        else if (strcmp(op, "exit") == 0) {
            break;
        } 
        else {
            printf("Wrong command\n");
            break;
        }
    }

    return 0;
}