#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>

// pseudonime pentru tipurile de date 
typedef uint8_t u8;
typedef uint16_t u16;
typedef uint32_t u32;

void get_items(void *suitcase, int *indices, int num_indices)
{
	int code, dim;
	for (int i = 0; i < num_indices; i++) {
		char *position = (char *)suitcase;

		// sar elemente pana ajung pe pozitia dorita
		for (int j = 0; j < indices[i]; j++) {
			code = *(int *)position;
			position += 4;
			dim = *(int *)position;
			position += 4 + dim;
		}
		// cod si dimensiune element dorit
		code = *(int *)position;
		position += 4;
		dim = *(int *)position;
		position += 4;

		// am ajuns la elementul cautat
		switch (code) {
		case 1:
		{
			printf("%c\n", *position);
			break;
		}
		case 2:
		{
			printf("%d\n", *(int *)position);
			break;
		}
		case 3:
		{
			if (*position == '\0')
				printf("\"\"\n");
			else
				printf("\"%s\"\n", position);
			break;
		}
		case 4:
		{ // afisez 1 octet, dimensiunea u8
			printf("0x%02X\n", *(u8 *)position);
			break;
		}
		case 5:
		{ // afisez 2 octeti
			printf("0x%04X\n", *(u16 *)position);
			break;
		}
		}
	}
}

int main()
{
	// citire numar de date citite
	int nr_data, offset = 0;
	scanf("%d", &nr_data);
	// valiza
	void *suitcase = malloc(1000);
	// pointer la char care ajuta calculele din valiza
	char *position = (char *)suitcase;

	// salvez in valiza datele dupa urmatoarea regula: tip-dimensiune-date
	for (int i = 0; i < nr_data; i++) {
		// citire cod pentru a sti tipul de date care urmeaza a fi citit
		int code;
		scanf("%d", &code);

		// scriu codul in valiza
		memcpy(position + offset, &code, 4);
		offset += 4;
		int dim = 0;

		// citire date
		switch (code) {
		case 1:
		{ // char
			dim = 1;
			char c;
			scanf(" %c", &c);
			// scriu dimensiunea in valiza
			memcpy(position + offset, &dim, 4);
			offset += 4;
			// mutare date cu alocare de memorie automata
			memcpy(position + offset, &c, 1);
			offset++;
			break;
		}
		case 2:
		{ // int
			dim = 4;
			int n;
			scanf("%d", &n);
			memcpy(position + offset, &dim, 4);
			offset += 4;
			memcpy(position + offset, &n, 4);
			offset += 4;
			break;
		}
		case 3:
		{ // string
			int nr_chr;
			char s[50];
			s[0] = '\0';
			scanf("%d", &nr_chr);
			if (nr_chr > 0) {
				scanf("%s", s);
			} else { // citim caracterele date dupa 0 (ex: 0 "")
				char temp[10];
				scanf("%s", temp);
			}
			nr_chr++; // pt '\0'
			memcpy(position + offset, &nr_chr, 4);
			offset += 4;
			memcpy(position + offset, s, nr_chr);
			offset += nr_chr;
			break;
		}
		case 4:
		{ // hexa de 1 octet
			dim = 1;
			u32 hex_short;
			scanf("%x", &hex_short);
			memcpy(position + offset, &dim, 4);
			offset += 4;
			memcpy(position + offset, &hex_short, 1);
			offset++;
			break;
		}
		case 5:
		{ // hexa de 2 octeti
			dim = 2;
			u32 hex_long;
			scanf("%x", &hex_long);
			memcpy(position + offset, &dim, 4);
			offset += 4;
			memcpy(position + offset, &hex_long, 2);
			offset += 2;
		}
		}
	}

	// numar de pozitii cautate
	int nr_poz, poz[20];
	scanf("%d", &nr_poz);
	for (int i = 0; i < nr_poz; i++)
		scanf("%d", &poz[i]);

	get_items(suitcase, poz, nr_poz);
	free(suitcase);
	return 0;
}
