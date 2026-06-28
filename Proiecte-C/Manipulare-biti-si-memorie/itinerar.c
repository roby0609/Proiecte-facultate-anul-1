#include <stdio.h>
#include <stdlib.h>

void solve_itinerary(int rows, int cols, int matrix[rows][cols], int start_x,
					 int start_y, unsigned char *instrs, int num_instrs)
{
	int poz_x = start_x, poz_y = start_y, i;

	// vector in care este retinut daca a fost folosita o instructiune speciala
	// pentru a nu o repeta
	int special_instrs[num_instrs];
	for (i = 0; i < num_instrs; i++)
		special_instrs[i] = 0;

	// executare instructiuni
	for (i = 0; i < num_instrs; i++) {
		unsigned char current_instr = instrs[i];

		unsigned char mask = 15;				  // 00001111
		unsigned char dir = current_instr & mask; // directia de deplasare

		// daca primul bit din instructiune este setat
		unsigned char go_back = (current_instr >> 7) & 1;

		// iau ultimii 3 biti din prima jumatate a instructiunii
		unsigned char jumps_or_repeats = (current_instr >> 4) & 7;

		// execut saltul
		if (go_back == 1 && special_instrs[i] == 0) {
			special_instrs[i] = 1;
			i = i - jumps_or_repeats - 1;
		} else { // instructiune normala de repetare
			int repeat = jumps_or_repeats;
			// daca e o instructiune de salt la care am revenit,
			// facem pasul doar o data
			if (go_back == 1)
				repeat = 1;

			// pentru instructiuni de tip x000xxxx, trebuie executat o data
			if (repeat == 0)
				repeat = 1;

			// repetam instructiunea
			for (int k = 0; k < repeat; k++)
				// verificare directia si casuta din matrice
				if (((dir & 1) == 1) && (poz_y - 1 >= 0) &&
					((matrix[poz_y][poz_x] & 1) != 1))
					poz_y--;
				else if (((dir & 2) == 2) && (poz_x + 1 < cols) &&
						 ((matrix[poz_y][poz_x] & 2) != 2))
					poz_x++;
				else if (((dir & 4) == 4) && (poz_y + 1 < rows) &&
						 ((matrix[poz_y][poz_x] & 4) != 4))
					poz_y++;
				else if (((dir & 8) == 8) && (poz_x - 1 >= 0) &&
						 ((matrix[poz_y][poz_x] & 8) != 8))
					poz_x--;
		}
	}
	printf("(%d, %d)\n", poz_x, poz_y);
}

int main()
{
	// citire variabile si alocare memorie
	int rows, cols;
	scanf("%d %d", &rows, &cols);

	int matrix[rows][cols];
	for (int i = 0; i < rows; i++)
		for (int j = 0; j < cols; j++)
			scanf("%d", &matrix[i][j]);

	int start_x, start_y;
	scanf("%d %d", &start_x, &start_y);

	int num_instrs;
	scanf("%d", &num_instrs);

	unsigned char *instrs =
		(unsigned char *)malloc(num_instrs * sizeof(unsigned char));

	for (int i = 0; i < num_instrs; i++)
		scanf("%hhu", &instrs[i]);

	// apelul functiei
	solve_itinerary(rows, cols, matrix, start_x, start_y, instrs, num_instrs);

	// eliberarea memoriei
	free(instrs);

	return 0;
}
