#include <stdio.h>
#include <stdlib.h>

typedef struct position {
    unsigned int line;
    unsigned int col;
} Position;

extern void solve_labyrinth(unsigned int *out_line, unsigned int *out_col,
                            unsigned int m, unsigned int n, char **maze);

int main() {
    unsigned int m, n;
    
    // Citire dimensiuni matrice (linii si coloane)
    if (scanf("%u %u", &m, &n) != 2) {
        return 1;
    }

    // Alocare dinamica pentru char** maze
    char **maze = (char **)malloc(m * sizeof(char *));
    if (maze == NULL) {
        printf("Eroare la alocarea memoriei pentru linii!\n");
        return -1;
    }

    for (unsigned int line = 0; line < m; line++) {
        maze[line] = (char *)malloc(n * sizeof(char));
        if (maze[line] == NULL) {
            printf("Eroare la alocarea memoriei pentru coloane!\n");
            return -1;
        }
        
        // Citire elemente matrice (sare automat peste spatii si \n)
        for (unsigned int col = 0; col < n; col++) {
            scanf(" %c", &maze[line][col]);
        }
    }

    Position sol = {0, 0};

    // Apel functie asamblare
    solve_labyrinth(&sol.line, &sol.col, m, n, maze);

    // Afisare coordonate de iesire
    printf("Exit position: (%u, %u)\n", sol.line, sol.col);

    // Eliberare memorie
    for (unsigned int line = 0; line < m; line++) {
        free(maze[line]);
    }
    free(maze);

    return 0;
}