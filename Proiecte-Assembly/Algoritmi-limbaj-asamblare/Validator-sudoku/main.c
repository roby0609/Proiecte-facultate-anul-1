#include <stdio.h>
#include <stdlib.h>

extern int check_row(int **array, int size, int rowNr);
extern int check_column(int **array, int size, int columnNr);
extern int check_box(int **array, int size, int boxNr);

int main() {
    int board_size;

    if (scanf("%d", &board_size) != 1) {
        return 1;
    }

    int **sudoku = (int **)malloc(board_size * sizeof(int *));
    if (sudoku == NULL) {
        printf("Eroare la alocarea memoriei!\n");
        return -1;
    }
    for (int i = 0; i < board_size; i++) {
        sudoku[i] = (int *)malloc(board_size * sizeof(int));
        if (sudoku[i] == NULL) {
            printf("Eroare la alocarea memoriei pentru linii!\n");
            return -1;
        }
    }

    for (int i = 0; i < board_size; i++) {
        for (int j = 0; j < board_size; j++) {
            if (scanf("%d", &sudoku[i][j]) != 1) {
                return 1;
            }
        }
    }

    int sudoku_result = 1;
    for (int i = 0; i < board_size; i++) {
        sudoku_result = check_row(sudoku, board_size, i) & 
                        check_column(sudoku, board_size, i) & 
                        check_box(sudoku, board_size, i);
        
        if (sudoku_result == 0) {
            break;
        }
    }

    printf("Validation result: %d\n", sudoku_result);

    for (int i = 0; i < board_size; i++) {
        free(sudoku[i]);
    }
    free(sudoku);

    return 0;
}