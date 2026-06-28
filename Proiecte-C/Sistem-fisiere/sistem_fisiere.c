/* ȘERBAN-PASCU Robert - 313CC */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*---------------------------------STRUCTURI---------------------------------*/
typedef struct nod_fisier
{
	char id[100];
	int scor;
	char **cuv_cheie; // vector de string-uri care retine cuvintele proprii
	int nr_chei;	  // numarul de cuvinte-cheie ale fisierul curent
	struct nod_fisier *next;
	struct nod_fisier *prev;
} nod_fisier;

typedef struct lista_fisiere
{
	nod_fisier *head;
	nod_fisier *tail;
	int dim;
} lista_fisiere;

typedef struct arbore_regasire
{
	struct arbore_regasire *fiu[26];
	int nr_cuvinte;	  // numarul de cuvinte care se termina in nod
	int nr_fii;		  // numarul de noduri fiu folosite pentru cuvinte
	int pass_cnt;	  // numarul de cuvinte care contin nodul
	nod_fisier **fis; // vector de pointeri catre fisierele care contin
					  // cuvantul-cheie care se termina in nodul curent
	int nr_fisiere;	  // numarul curent de fisiere din vector
	int cap_fis;	  // capacitatea vectorului pt. fisiere
} arbore_regasire;
/*---------------------------------------------------------------------------*/

/*----------------------------------FUNCTII----------------------------------*/
/*----------------------functii suplimentare pt. arbore----------------------*/
void init_arbore_regasire(arbore_regasire **arb)
{
	// aloc memorie pentru arbore si pentru vectorul de pointeri la fisiere
	*arb = (arbore_regasire *)malloc(sizeof(arbore_regasire));
	// verificare alocare de memorie
	if (*arb == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		exit(-1);
	}
	(*arb)->fis = (nod_fisier **)malloc(5 * sizeof(nod_fisier *));
	// verificare alocare de memorie
	if ((*arb)->fis == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		exit(-1);
	}

	// initializare campuri arbore
	(*arb)->nr_cuvinte = 0;
	(*arb)->nr_fii = 0;
	(*arb)->pass_cnt = 0;
	(*arb)->nr_fisiere = 0;
	(*arb)->cap_fis = 5;
	for (int i = 0; i < 26; i++)
		(*arb)->fiu[i] = NULL;
}

arbore_regasire *insert_arbore_regasire(arbore_regasire *radacina,
										char *cuvant)
{
	arbore_regasire *aux = radacina;
	for (int i = 0; cuvant[i] != '\0'; i++)
	{
		// iau indexul literei curente din [0,26]
		int idx = cuvant[i] - 'a';
		if (aux->fiu[idx] == NULL)
		{
			init_arbore_regasire(&aux->fiu[idx]);
			aux->nr_fii++;
		}
		// trec la litera urmatoare
		aux = aux->fiu[idx];
		// cresc contorul de cuvinte care contin litera curenta
		aux->pass_cnt++;
	}
	// exista un cuvant care se termina in acest nod
	aux->nr_cuvinte = 1;

	// returnez nodul terminal al cuvantului ca sa pot pune referinta
	return aux;
}

arbore_regasire *cautare_arbore_regasire(arbore_regasire *radacina,
										 char *cuvant)
{
	arbore_regasire *aux = radacina;
	for (int i = 0; cuvant[i] != '\0'; i++)
	{
		int idx = cuvant[i] - 'a';
		if (aux->fiu[idx] == NULL)
			// ma opresc si intorc NULL daca cuvantul se opreste
			// inainte de final
			return NULL;
		aux = aux->fiu[idx];
	}
	return aux;
}

void sterge_arbore_regasire(arbore_regasire **nod, char *cuvant, int nivel)
{
	if (*nod == NULL)
		return;

	if (cuvant[nivel] == '\0')
		// daca am ajuns la finalul cuvantului, setez nr. de cuvinte
		// care se termina in nodul terminal la 0
		(*nod)->nr_cuvinte = 0;
	else
	{
		int idx = cuvant[nivel] - 'a';
		// apel recursiv
		sterge_arbore_regasire(&((*nod)->fiu[idx]), cuvant, nivel + 1);

		// scad numarul de fii ai tatalui nodului de sters
		if ((*nod)->fiu[idx] == NULL)
			(*nod)->nr_fii--;

		// scad numarul de cuvinte care contin (trec) prin nodul din cuvant
		(*nod)->pass_cnt--;
	}

	if ((*nod)->nr_cuvinte == 0 && (*nod)->nr_fii == 0 && nivel > 0)
	{
		// eliberare memorie
		free((*nod)->fis);
		free(*nod);
		*nod = NULL;
	}
}

void free_arbore_regasire(arbore_regasire *nod)
{
	if (nod == NULL)
		return;
	for (int i = 0; i < 26; i++)
		free_arbore_regasire(nod->fiu[i]);
	free(nod->fis);
	free(nod);
}
/*---------------------------------------------------------------------------*/

/*-----------------------------------1.add-----------------------------------*/
void add(lista_fisiere *lista, char *id, int scor, int nr_chei,
		 char **cuvinte_cheie, FILE *fisier_iesire, arbore_regasire *radacina)
{
	nod_fisier *aux = lista->head;
	int i, j;

	// verificare daca fisierul exista deja in lista
	while (aux != NULL)
	{
		if (strcmp(aux->id, id) == 0)
		{
			// id-ul exista deja in lista fisierelor
			fprintf(fisier_iesire, "EXISTS\n");
			return;
		}
		aux = aux->next;
	}

	// creare nod de lista nou si initializare
	nod_fisier *nou = (nod_fisier *)malloc(sizeof(nod_fisier));
	// verificare alocare de memorie
	if (nou == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		exit(-1);
	}
	nou->next = NULL;
	nou->prev = NULL;
	nou->scor = scor;
	strcpy(nou->id, id);

	int cnt_unic = 0;
	// alocare memorie pentru vectorul de cuvinte-cheie
	nou->cuv_cheie = (char **)malloc(nr_chei * sizeof(char *));
	// verificare alocare de memorie
	if (nou->cuv_cheie == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		exit(-1);
	}
	for (i = 0; i < nr_chei; i++)
	{
		int dublu = 0;
		// verific daca am adaugat deja cuvantul
		for (j = 0; j < cnt_unic; j++)
		{
			if (strcmp(nou->cuv_cheie[j], cuvinte_cheie[i]) == 0)
			{
				dublu = 1;
				break;
			}
		}

		// sar peste pasul de inserare a cuvantului, deoarece este deja
		if (dublu == 1)
			continue;

		// alocare memorie pentru un cuvant propriu
		int n = strlen(cuvinte_cheie[i]);
		nou->cuv_cheie[cnt_unic] = (char *)malloc((n + 1) * sizeof(char));
		// verificare alocare de memorie
		if (nou->cuv_cheie[cnt_unic] == NULL)
		{
			printf("EROARE LA ALOCAREA MEMORIEI!!\n");
			exit(-1);
		}
		strcpy(nou->cuv_cheie[cnt_unic], cuvinte_cheie[i]);
		cnt_unic++;
	}
	nou->nr_chei = cnt_unic;

	// adaugare fisier la finalul listei
	nou->prev = lista->tail;
	if (lista->head == NULL)
	{
		lista->head = nou;
		lista->tail = nou;
	}
	else if (lista->tail != NULL)
	{
		lista->tail->next = nou;
		lista->tail = nou;
	}
	lista->dim++;

	// adaugare cuvinte-cheie in arborele de regasire
	// vectorul de cuvinte proprii nu contine dubluri
	for (i = 0; i < nou->nr_chei; i++)
	{
		arbore_regasire *arb;
		arb = insert_arbore_regasire(radacina, nou->cuv_cheie[i]);

		// adaugare referinta catre fisier in nodul terminal
		int n = arb->nr_fisiere;
		if (n >= arb->cap_fis)
		{
			// dublez capacitatea daca este depasita
			arb->cap_fis *= 2;
			arb->fis = (nod_fisier **)
				realloc(arb->fis, (arb->cap_fis) * sizeof(nod_fisier *));
			// verificare alocare de memorie
			if (arb->fis == NULL)
			{
				printf("EROARE LA ALOCAREA MEMORIEI!!\n");
				exit(-1);
			}
		}
		// folosesc nodul terminal returnat de functia insert
		arb->fis[n] = nou;
		arb->nr_fisiere++;
	}

	// afisez mesajul de succes, deoarece programul nu s-a oprit la verificare
	fprintf(fisier_iesire, "OK\n");
}
/*---------------------------------------------------------------------------*/

/*-----------------------------------2.del-----------------------------------*/
void del(lista_fisiere *lista, arbore_regasire *radacina, char *id_sters,
		 FILE *fisier_iesire)
{
	nod_fisier *aux = lista->head, *sters;
	int i, j, gasit = 0;

	// verificare daca exista in lista
	while (aux != NULL)
	{
		if (strcmp(aux->id, id_sters) == 0)
		{
			gasit = 1;
			// identificare fisier in lista
			sters = aux;
			break;
		}
		aux = aux->next;
	}
	if (gasit == 0)
	{
		// fisierul nu exista in lista
		fprintf(fisier_iesire, "NOT FOUND\n");
		return;
	}

	// stergere referinte din nodurile terminale
	for (i = 0; i < sters->nr_chei; i++)
	{
		// iau ultimul nod din cuvantul-cheie curent
		arbore_regasire *nod_terminal =
			cautare_arbore_regasire(radacina, sters->cuv_cheie[i]);

		// verificare de siguranta
		if (nod_terminal == NULL)
			continue;

		// caut referinta catre fisierul curent din nodul terminal
		for (j = 0; j < nod_terminal->nr_fisiere; j++)
			if (strcmp(nod_terminal->fis[j]->id, sters->id) == 0)
			{
				// mut ultimul fisier pe pozitia j, stergand referinta
				int n = nod_terminal->nr_fisiere - 1;
				nod_terminal->fis[j] = nod_terminal->fis[n];
				nod_terminal->nr_fisiere--;
				if (nod_terminal->nr_fisiere == 0)
					sterge_arbore_regasire(&radacina, sters->cuv_cheie[i], 0);
				break;
			}
	}

	// sterg fisierul din lista
	if (sters == lista->head)
		lista->head = sters->next;
	if (sters == lista->tail)
		lista->tail = sters->prev;
	if (sters->next != NULL)
		sters->next->prev = sters->prev;
	if (sters->prev != NULL)
		sters->prev->next = sters->next;
	sters->next = NULL;
	sters->prev = NULL;
	lista->dim--;

	// eliberare memorie
	for (int i = 0; i < sters->nr_chei; i++)
		free(sters->cuv_cheie[i]);
	free(sters->cuv_cheie);
	free(sters);

	// afisez mesajul de succes
	fprintf(fisier_iesire, "OK\n");
}
/*---------------------------------------------------------------------------*/

/*---------------------------------3.addkw-----------------------------------*/
void addkw(lista_fisiere *lista, arbore_regasire *radacina,
		   char *id_adaugat, char *cuvant, FILE *fisier_iesire)
{
	nod_fisier *aux = lista->head;
	int j, existent = 0;

	while (aux != NULL)
	{
		// verific daca fisierul cu id-ul cautat exista in lista
		if (strcmp(aux->id, id_adaugat) == 0)
		{
			existent = 1;

			// parcurg vectorul de cuvinte proprii si verific daca
			// fisierul curent are asociat cuvantul cautat
			for (j = 0; j < aux->nr_chei; j++)
				if (strcmp(aux->cuv_cheie[j], cuvant) == 0)
				{
					// fisierul exista si are deja asociat cuvantul-cheie
					// operatia este reusita
					fprintf(fisier_iesire, "OK\n");
					return;
				}
			break;
		}
		aux = aux->next;
	}
	if (existent == 0)
	{
		// fisierul nu exista in lista
		fprintf(fisier_iesire, "NOT FOUND\n");
		return;
	}

	// daca am gasit fisierul cautat si nu are asociat cuvantul nou
	// adaug cuvantul-cheie in vectorul de cuvinte proprii ale fisierului

	// cresc numarul de cuvinte-cheie si aloc memorie pentru inca 1
	int nr_cuv = aux->nr_chei + 1;
	aux->nr_chei++;
	aux->cuv_cheie = (char **)
		realloc(aux->cuv_cheie, nr_cuv * sizeof(char *));
	// verificare alocare de memorie
	if (aux->cuv_cheie == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		exit(-1);
	}

	// aloc memorie pentru noua cheie
	int nr_lit = strlen(cuvant) + 1;
	aux->cuv_cheie[nr_cuv - 1] = (char *)malloc(nr_lit * sizeof(char));
	// verificare alocare de memorie
	if (aux->cuv_cheie[nr_cuv - 1] == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		exit(-1);
	}
	strcpy(aux->cuv_cheie[nr_cuv - 1], cuvant);

	// inserez cuvantul propriu in arbore
	arbore_regasire *nod_terminal = insert_arbore_regasire(radacina, cuvant);

	// adaugare referinta catre fisier in nodul terminal
	int n = nod_terminal->nr_fisiere;
	if (n >= nod_terminal->cap_fis)
	{
		// dublez capacitatea daca este depasita
		nod_terminal->cap_fis *= 2;
		nod_terminal->fis = (nod_fisier **)
			realloc(nod_terminal->fis,
					(nod_terminal->cap_fis) * sizeof(nod_fisier *));
		// verificare alocare de memorie
		if (nod_terminal->fis == NULL)
		{
			printf("EROARE LA ALOCAREA MEMORIEI!!\n");
			exit(-1);
		}
	}
	// folosesc nodul terminal returnat de functia insert
	nod_terminal->fis[n] = aux;
	nod_terminal->nr_fisiere++;

	// afisez mesajul de succes
	fprintf(fisier_iesire, "OK\n");
}
/*---------------------------------------------------------------------------*/

/*---------------------------------4.delkw-----------------------------------*/
void delkw(lista_fisiere *lista, arbore_regasire *radacina,
		   char *id_sters, char *cuvant, FILE *fisier_iesire)
{
	nod_fisier *aux = lista->head;
	int i, j, existent = 0, gasit = 0;

	while (aux != NULL)
	{
		// verific daca fisierul cu id-ul cautat exista in lista
		if (strcmp(aux->id, id_sters) == 0)
		{
			existent = 1;

			// parcurg vectorul de cuvinte proprii si verific daca
			// fisierul curent nu are asociat cuvantul cautat
			for (i = 0; i < aux->nr_chei; i++)
				if (strcmp(aux->cuv_cheie[i], cuvant) == 0)
				{
					gasit = 1;
					break;
				}
			break;
		}
		aux = aux->next;
	}
	if (existent == 0)
	{
		// fisierul nu exista in lista
		fprintf(fisier_iesire, "NOT FOUND\n");
		return;
	}
	if (gasit == 0)
	{
		// fisierul exista, dar nu are asociat cuvantul cautat,
		// asadar operatia este reusita
		fprintf(fisier_iesire, "OK\n");
		return;
	}

	// daca verificarile de pana acum nu au fost adevarate, inseamna ca
	// fisierul exista in lista si are asociat cuvantul-cheie de sters

	// caut cuvantul in arbore si iau nodul terminal
	arbore_regasire *nod_terminal = cautare_arbore_regasire(radacina, cuvant);

	if (nod_terminal != NULL)
	{
		// caut referinta catre fisier din nodul terminal
		for (j = 0; j < nod_terminal->nr_fisiere; j++)
			if (strcmp(nod_terminal->fis[j]->id, aux->id) == 0)
			{
				// mut ultimul fisier pe pozitia j, stergand referinta
				int n = nod_terminal->nr_fisiere - 1;
				nod_terminal->fis[j] = nod_terminal->fis[n];
				nod_terminal->nr_fisiere--;
				if (nod_terminal->nr_fisiere == 0)
					sterge_arbore_regasire(&radacina, aux->cuv_cheie[i], 0);
				break;
			}
	}

	// elimin cuvantul cheie din lista fisierului,
	// aducand ultimul cuvant pe pozitia sa
	int nr_cuv = aux->nr_chei;
	free(aux->cuv_cheie[i]);

	// mut doar dacă nu sterg fix ultimul element
	if (i != nr_cuv - 1)
		aux->cuv_cheie[i] = aux->cuv_cheie[nr_cuv - 1];
	aux->cuv_cheie[nr_cuv - 1] = NULL;
	// scad numarul de cuvinte cheie
	aux->nr_chei--;

	// afisez mesajul de succes
	fprintf(fisier_iesire, "OK\n");
}
/*---------------------------------------------------------------------------*/

/*---------------------------------5.find------------------------------------*/
int compara(const void *a, const void *b)
{ // functie de comparare pt. qsort
	// functia va primi parametri de tip nod_fisier **,
	// vectori de fisiere ai cuvintelor din arbore
	nod_fisier *f1 = *(nod_fisier **)a;
	nod_fisier *f2 = *(nod_fisier **)b;
	// compar id-urile fisierelor lexicografic
	return strcmp(f1->id, f2->id);
}

void find(arbore_regasire *radacina, char *cuvant, FILE *fisier_iesire)
{
	// iau nodul terminal intors de functia de cautare
	arbore_regasire *nod_terminal = cautare_arbore_regasire(radacina, cuvant);

	// daca nu exista fisiere referite de nod, afisez EMPTY
	if (nod_terminal == NULL || nod_terminal->nr_fisiere == 0)
	{
		fprintf(fisier_iesire, "EMPTY\n");
		return;
	}

	// sortez fisierele din nodul terminal al cuvantului cu qsort
	qsort(nod_terminal->fis, nod_terminal->nr_fisiere,
		  sizeof(nod_fisier *), compara);

	// afisez numarul de fisiere si id-urile
	fprintf(fisier_iesire, "%d ", nod_terminal->nr_fisiere);
	for (int i = 0; i < nod_terminal->nr_fisiere; i++)
		fprintf(fisier_iesire, "%s ", nod_terminal->fis[i]->id);
	fprintf(fisier_iesire, "\n");
}
/*---------------------------------------------------------------------------*/

/*----------------------------------6.topk-----------------------------------*/
void topk(arbore_regasire *radacina, char *cuvant, int k,
		  FILE *fisier_iesire)
{
	// iau nodul terminal al cuvantului cautat, care e returnat de 'cautare'
	arbore_regasire *nod_terminal = cautare_arbore_regasire(radacina, cuvant);

	// daca nodul terminal e NULL sau nu are nicio referinta catre un fisier,
	// afisez EMPTY
	if (nod_terminal == NULL || nod_terminal->nr_fisiere == 0 || k == 0)
	{
		fprintf(fisier_iesire, "EMPTY\n");
		return;
	}

	// construiesc max-heap pe baza scorului de relevanta
	int cap = nod_terminal->nr_fisiere;
	nod_fisier **max_heap = (nod_fisier **)malloc(cap * sizeof(nod_fisier *));
	// verificare alocare de memorie
	if (max_heap == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		exit(-1);
	}

	for (int i = 0; i < cap; i++)
	{
		// adaug fisierele pe ultima pozitie
		max_heap[i] = nod_terminal->fis[i];

		// daca scorul fisierului e egal cu al predecesorului, compar id-urile
		// lexicografic si iau pe cel mai mic, iar daca scorul e mai mare,
		// iau fisierul curent si in ambele cazuri il mut mai sus in heap
		int curent = i;
		while (curent > 0)
		{
			// indicele la care se afla parintele nodului curent
			int parinte = (curent - 1) / 2;

			// verific daca nodul curent are prioritate mai mare
			// decat parintele
			if (max_heap[curent]->scor > max_heap[parinte]->scor ||
				(max_heap[curent]->scor == max_heap[parinte]->scor &&
				 strcmp(max_heap[curent]->id, max_heap[parinte]->id) < 0))
			{
				// interschimbare
				nod_fisier *aux = max_heap[curent];
				max_heap[curent] = max_heap[parinte];
				max_heap[parinte] = aux;
				curent = parinte;
			}
			else
				break;
		}
	}

	// daca nu am k fisiere, le afisez pe toate
	if (k > nod_terminal->nr_fisiere)
		k = nod_terminal->nr_fisiere;

	// afisez k
	fprintf(fisier_iesire, "%d ", k);

	int dim = cap;
	// extrag radacina heap-max-ului, adica fisierul cu cel mai mare scor
	// de k ori
	for (int i = 0; i < k; i++)
	{
		// afisez id-ul fisierului curent - radacina heapului
		fprintf(fisier_iesire, "%s ", max_heap[0]->id);

		// aduc in locul radacinii ultimul element si scad dimensiunea
		max_heap[0] = max_heap[dim - 1];
		dim--;

		int poz = 0, st, dr;
		// cobor noua radacina prin interschimbari pana la locul potrivit
		while (1)
		{
			// calcul index la care se afla fiii
			st = 2 * poz + 1;
			dr = 2 * poz + 2;
			int mai_mare;

			// verific daca index pt. fii a ramas mai mic decat nr. de noduri
			// din heap
			// trebuie ca cel putin fiul stang sa existe
			if (st >= dim)
				break;
			mai_mare = st;

			// care fiu are scorul mai mare
			if (dr < dim && ((max_heap[dr]->scor > max_heap[st]->scor) ||
							 (max_heap[dr]->scor == max_heap[st]->scor &&
							  strcmp(max_heap[dr]->id, max_heap[st]->id) < 0)))
				mai_mare = dr;

			// verific daca parintele are scorul mai mic decat
			// cel mai mare copil, caz in care interschimb
			if (max_heap[mai_mare]->scor > max_heap[poz]->scor ||
				(max_heap[mai_mare]->scor == max_heap[poz]->scor &&
				 strcmp(max_heap[mai_mare]->id, max_heap[poz]->id) < 0))
			{
				nod_fisier *aux = max_heap[poz];
				max_heap[poz] = max_heap[mai_mare];
				max_heap[mai_mare] = aux;

				// nodul de mutat e acum pe pozitia
				// fostului sau fiu mai mare
				poz = mai_mare;
			}
			// am adus nodul pe pozitia buna
			else
				break;
		}
	}
	fprintf(fisier_iesire, "\n");
	free(max_heap);
}
/*---------------------------------------------------------------------------*/

/*----------------------------------7.print----------------------------------*/
void formare_cuvant(arbore_regasire *nod_curent, char *cuvant, int nivel,
					FILE *fisier_iesire)
{ // functie auxiliara pentru parcurgerea arborelui si formarea cuvintelor

	// verific daca nodul curent este un nod terminal
	cuvant[nivel] = '\0';
	if (nod_curent->nr_cuvinte > 0)
	{
		// afisez nodul curent si numarul de fisiere,
		// daca are fisiere asociate
		if (nod_curent->nr_fisiere > 0)
		{
			fprintf(fisier_iesire, "%s %d ", cuvant, nod_curent->nr_fisiere);

			// sortez fisierele cuvantului in ordine lexicografica
			qsort(nod_curent->fis, nod_curent->nr_fisiere,
				  sizeof(nod_fisier *), compara);
		}

		// afisez numele fisierelor in ordine lexicografica
		for (int i = 0; i < nod_curent->nr_fisiere; i++)
			fprintf(fisier_iesire, "%s ", nod_curent->fis[i]->id);
		fprintf(fisier_iesire, "\n");
	}

	// parcurg toti copiii nodului curent si apelez functia recursiv
	for (int i = 0; i < 26; i++)
	{
		if (nod_curent->fiu[i] != NULL)
		{
			// pun pe pozitia curenta din cuvant, care este
			// si adancimea la care am ajuns in arbore, litera
			// corespunzatoare fiului curent
			cuvant[nivel] = 'a' + i;

			// apel recursiv pentru urmatorul nivel
			formare_cuvant(nod_curent->fiu[i], cuvant, nivel + 1,
						   fisier_iesire);
		}
	}
}

void print(arbore_regasire *radacina, FILE *fisier_iesire)
{
	// daca radacina nu are niciun fiu si nu este nici un cuvant in sine,
	// afisez EMPTY
	if (radacina->nr_fii == 0 && radacina->nr_cuvinte == 0)
	{
		fprintf(fisier_iesire, "EMPTY\n");
		return;
	}

	// apelez functia recursiva de afisare care primeste la inceput radacina,
	// un cuvant gol, nivelul 0 si fisierul de iesire
	char cuvant[101];
	formare_cuvant(radacina, cuvant, 0, fisier_iesire);
}
/*---------------------------------------------------------------------------*/

/*---------------------------------8.prefix----------------------------------*/
void cautare_subarbore(arbore_regasire *subradacina, FILE *fisier_iesire,
					   nod_fisier ***colectie_referinte, int *cap,
					   int *dim)
{ // functie recursiva de parcurgere a subarborelui

	// colectez toti pointerii din toate nodurile din subarbore,
	// deoarece toate fisierele incep automat cu prefixul cautat
	for (int i = 0; i < subradacina->nr_fisiere; i++)
	{
		// daca numarul de fisiere curent e mai mare decat capacitatea, realoc
		if (*dim >= *cap)
		{
			*colectie_referinte = (nod_fisier **)
				realloc(*colectie_referinte,
						2 * (*cap) * sizeof(nod_fisier *));
			// verificare alocare de memorie
			if (*colectie_referinte == NULL)
			{
				printf("EROARE LA ALOCAREA MEMORIEI!!\n");
				exit(-1);
			}
			(*cap) *= 2;
		}

		(*colectie_referinte)[*dim] = subradacina->fis[i];
		(*dim)++;
	}

	// parcurg toti copiii nodului curent si apelez functia recursiv
	for (int i = 0; i < 26; i++)
		if (subradacina->fiu[i] != NULL)
			// apel recursiv pentru urmatorul nivel
			cautare_subarbore(subradacina->fiu[i], fisier_iesire,
							  colectie_referinte, cap, dim);
}

void prefix(arbore_regasire *radacina, char *prefix_cautat,
			FILE *fisier_iesire)
{
	// caut prefixul in arbore si verific daca exista, luand ultimul nod
	arbore_regasire *subradacina =
		cautare_arbore_regasire(radacina, prefix_cautat);

	// daca prefixul nu exista in arbore, afisez EMPTY
	if (subradacina == NULL)
	{
		fprintf(fisier_iesire, "EMPTY\n");
		return;
	}

	// toate cuvintele care se afla in subarborele care are ca radacina
	// nodul terminal al prefixului, incep cu acest prefix

	// vector de pointeri la fisiere in care adun toate referintele
	int cap = 5, dim = 0;
	nod_fisier **colectie_referinte = (nod_fisier **)
		malloc(cap * sizeof(nod_fisier *));
	// verificare alocare de memorie
	if (colectie_referinte == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		exit(-1);
	}

	// apelez functia recursiva care parcurge subarborele si afiseaza
	cautare_subarbore(subradacina, fisier_iesire,
					  &colectie_referinte, &cap, &dim);

	// daca nu am gasit niciun fisier, afisez EMPTY
	if (dim == 0)
	{
		fprintf(fisier_iesire, "EMPTY\n");
		free(colectie_referinte);
		return;
	}

	// acum in colectie_referinte am toate fisierele care contin prefixul
	// sortez lexicografic
	qsort(colectie_referinte, dim, sizeof(nod_fisier *), compara);

	// calculez nr. de fisiere unice din vector
	int unice = 1;
	for (int i = 1; i < dim; i++)
		if (strcmp(colectie_referinte[i]->id,
				   colectie_referinte[i - 1]->id) != 0)
			unice++;
	fprintf(fisier_iesire, "%d ", unice);

	// afisez fisierele si le sar pe cele care se repeta
	// fisierele se pot repeta daca au mai multe cuvinte-cheie care incep
	// cu prefixul cautat
	fprintf(fisier_iesire, "%s ", colectie_referinte[0]->id);
	for (int i = 1; i < dim; i++)
		if (strcmp(colectie_referinte[i]->id,
				   colectie_referinte[i - 1]->id) != 0)
			fprintf(fisier_iesire, "%s ", colectie_referinte[i]->id);
	fprintf(fisier_iesire, "\n");

	// eliberare memorie
	free(colectie_referinte);
}
/*---------------------------------------------------------------------------*/

/*-----------------------------------MAIN------------------------------------*/
int main()
{
	// deschidere fisiere
	FILE *fin = fopen("indexare.in", "r");
	FILE *fout = fopen("indexare.out", "w");
	// verificare deschidere fisiere
	if (fin == NULL || fout == NULL)
	{
		printf("EROARE LA DESCHIDEREA FISIERELOR!\n");
		if (fin)
			fclose(fin);
		if (fout)
			fclose(fout);
		return -1;
	}

	// initializare lista
	lista_fisiere *lista = (lista_fisiere *)malloc(sizeof(lista_fisiere));
	// verificare alocare de memorie
	if (lista == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return -1;
	}
	lista->dim = 0;
	lista->head = NULL;
	lista->tail = NULL;

	// initializare arbore
	arbore_regasire *radacina;
	init_arbore_regasire(&radacina);

	// citire din fisier
	int nr_comenzi;
	fscanf(fin, "%d", &nr_comenzi);
	for (int i = 0; i < nr_comenzi; i++)
	{
		// citire comanda
		char comanda[10];
		fscanf(fin, "%s ", comanda);

		// prelucrare comanda
		if (strcmp(comanda, "ADD") == 0)
		{
			// citire date pentru comanda
			char id[50], *cuvinte_cheie[300], buff[101];
			int scor, nr_chei, cnt = 0;
			fscanf(fin, "%s %d %d ", id, &scor, &nr_chei);
			for (int j = 0; j < nr_chei; j++)
			{
				fscanf(fin, "%s ", buff);
				// alocare memorie pentru vectorul de cuvinte-cheie
				cuvinte_cheie[cnt] = (char *)
					malloc((strlen(buff) + 1) * sizeof(char));
				// verificare alocare de memorie
				if (cuvinte_cheie[cnt] == NULL)
				{
					printf("EROARE LA ALOCAREA MEMORIEI!!\n");
					return -1;
				}
				strcpy(cuvinte_cheie[cnt++], buff);
			}
			add(lista, id, scor, nr_chei, cuvinte_cheie, fout, radacina);
			for (int j = 0; j < cnt; j++)
				free(cuvinte_cheie[j]);
		}

		else if (strcmp(comanda, "DEL") == 0)
		{
			// citire id fisier
			char buff[101];
			fscanf(fin, "%s", buff);
			del(lista, radacina, buff, fout);
		}

		else if (strcmp(comanda, "ADDKW") == 0)
		{
			// citire id fisier si cuvant propriu de adaugat
			char buff1[101], buff2[101];
			fscanf(fin, "%s %s", buff1, buff2);
			addkw(lista, radacina, buff1, buff2, fout);
		}

		else if (strcmp(comanda, "DELKW") == 0)
		{
			// citire id fisier si cuvant propriu de sters
			char buff1[101], buff2[101];
			fscanf(fin, "%s %s", buff1, buff2);
			delkw(lista, radacina, buff1, buff2, fout);
		}

		else if (strcmp(comanda, "FIND") == 0)
		{
			// citire cuvant de cautat
			char buff[101];
			fscanf(fin, "%s", buff);
			find(radacina, buff, fout);
		}

		else if (strcmp(comanda, "TOPK") == 0)
		{
			// citire cuvant si k
			char buff[101];
			int k;
			fscanf(fin, "%s %d", buff, &k);
			topk(radacina, buff, k, fout);
		}

		else if (strcmp(comanda, "PRINT") == 0)
			print(radacina, fout);

		else if (strcmp(comanda, "PREFIX") == 0)
		{
			// citire prefix de cautat
			char buff[101];
			fscanf(fin, "%s", buff);
			prefix(radacina, buff, fout);
		}
	}

	// inchidere fisiere
	fclose(fin);
	fclose(fout);

	// eliberarea memoriei alocate peste tot in program
	// eliberez lista
	nod_fisier *curent = lista->head;
	while (curent != NULL)
	{
		nod_fisier *urmator = curent->next;
		for (int i = 0; i < curent->nr_chei; i++)
			free(curent->cuv_cheie[i]);
		free(curent->cuv_cheie);
		free(curent);
		curent = urmator;
	}
	free(lista);
	// eliberez arborele
	free_arbore_regasire(radacina);

	return 0;
}