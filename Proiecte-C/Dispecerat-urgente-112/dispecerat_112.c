/* ȘERBAN-PASCU Robert - 313CC */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/*----------------------------Echipaje-------------------------------*/
typedef struct
{
	int id;
	char type;
	int availability;
} unit;

typedef struct unit_q_node
{
	unit *node;
	struct unit_q_node *next;
} unit_q_node;

typedef struct
{
	unit_q_node *first;
	unit_q_node *last;
} unit_queue;
/*-------------------------------------------------------------------*/

/*----------------------------Incidente------------------------------*/
typedef struct
{
	int id;
	char priority[7];
	char *description;
	char status[11];
} incident;

typedef struct incident_node
{
	incident data;
	struct incident_node *next;
	struct incident_node *prev;
} incident_node;

typedef struct incident_q_node
{
	incident_node *incident;
	struct incident_q_node *next;
} incident_q_node;

typedef struct
{
	incident_q_node *first;
	incident_q_node *last;
} incident_queue;
/*-------------------------------------------------------------------*/

/*--------------------------Interventii------------------------------*/
typedef struct
{
	incident *incident;
	unit *unit;
} intervention;

typedef struct intervention_node
{
	intervention data;
	struct intervention_node *next;
	struct intervention_node *prev;
} intervention_node;

typedef struct intervention_s_node
{
	intervention_node *incident;
	struct intervention_s_node *next;
} intervention_s_node;
/*-------------------------------------------------------------------*/

/*------------------------------Sistem-------------------------------*/
typedef struct
{
	// vector de unitati alocat dinamic
	unit *units;
	int total_units;

	// pointer catre santinela listei de incidente
	incident_node *incidents;

	// pointer catre santinela listei de interventii
	intervention_node *interventions;

	// Cozi
	unit_queue queue_available_units;
	incident_queue queue_high;
	incident_queue queue_medium;
	incident_queue queue_low;

	// Stiva
	intervention_s_node *front;
} system_s;
/*-------------------------------------------------------------------*/

/*--------------------------ADD_INCIDENT-----------------------------*/
void enqueue_incident(incident_queue *q, incident_node *nod, int poz)
{
	incident_q_node *nou = (incident_q_node *)
		malloc(sizeof(incident_q_node));
	// verificare alocare de memorie
	if (nou == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return;
	}
	nou->incident = nod;
	nou->next = NULL;

	if (q->last == NULL)
		q->first = q->last = nou;
	// adaugam la finalul cozii
	else if (poz == 2)
	{
		q->last->next = nou;
		q->last = nou;
	}
	// adaugam la inceputul cozii
	else if (poz == 1)
	{
		nou->next = q->first;
		q->first = nou;
	}
}

void add_incident(system_s *s, int id, char *priority, char *description)
{
	// alocare nod incident nou si setarea datelor
	incident_node *nou = (incident_node *)
		malloc(sizeof(incident_node));
	// verificare alocare de memorie
	if (nou == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return;
	}
	nou->data.description = (char *)
		malloc((strlen(description) + 1) * sizeof(char));
	// verificare alocare de memorie
	if (nou->data.description == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return;
	}

	strcpy(nou->data.status, "queued");
	strcpy(nou->data.description, description);
	nou->data.id = id;
	strcpy(nou->data.priority, priority);

	// legarea in lista de incidente
	nou->prev = s->incidents->prev;
	nou->prev->next = nou;
	s->incidents->prev = nou;
	nou->next = s->incidents;

	// adaugare in coada dupa prioritate
	if (strcmp(nou->data.priority, "high") == 0)
		enqueue_incident(&(s->queue_high), nou, 2);
	else if (strcmp(nou->data.priority, "medium") == 0)
		enqueue_incident(&(s->queue_medium), nou, 2);
	else if (strcmp(nou->data.priority, "low") == 0)
		enqueue_incident(&(s->queue_low), nou, 2);
}
/*-------------------------------------------------------------------*/

/*--------------------CHECK_UNITS_AVAILABILITY-----------------------*/
void enqueue_units(unit_queue *q, unit *nod)
{
	unit_q_node *nou = (unit_q_node *)malloc(sizeof(unit_q_node));
	// verificare alocare de memorie
	if (nou == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return;
	}
	nou->node = nod;
	nou->next = NULL;

	if (q->last == NULL)
		q->first = q->last = nou;
	else
	{
		q->last->next = nou;
		q->last = nou;
	}
}

void check_units_availability(system_s *s, FILE *f)
{
	int i = 0;
	unit_q_node *aux = s->queue_available_units.first;
	while (aux != NULL)
	{
		i++;
		aux = aux->next;
	}

	fprintf(f, "Number of available units: %d\n", i);
}
/*-------------------------------------------------------------------*/

/*-----------------------------DISPATCH------------------------------*/
void dispatch(system_s *s, FILE *f)
{
	if (s->queue_available_units.first == NULL ||
		(s->queue_high.first == NULL && s->queue_medium.first == NULL &&
		 s->queue_low.first == NULL))
	{
		fprintf(f, "INVALID OPERATION! ERROR 404\n");
		return;
	}

	unit_q_node *aux1 = s->queue_available_units.first;
	unit *u = aux1->node;
	s->queue_available_units.first = aux1->next;
	if (s->queue_available_units.first == NULL)
		s->queue_available_units.last = NULL;
	free(aux1);

	incident_node *i;
	incident_q_node *aux2;
	if (s->queue_high.first != NULL)
	{
		aux2 = s->queue_high.first;
		i = aux2->incident;
		s->queue_high.first = aux2->next;
		if (s->queue_high.first == NULL)
			s->queue_high.last = NULL;
	}
	else if (s->queue_medium.first != NULL)
	{
		aux2 = s->queue_medium.first;
		i = aux2->incident;
		s->queue_medium.first = aux2->next;
		if (s->queue_medium.first == NULL)
			s->queue_medium.last = NULL;
	}
	else if (s->queue_low.first != NULL)
	{
		aux2 = s->queue_low.first;
		i = aux2->incident;
		s->queue_low.first = aux2->next;
		if (s->queue_low.first == NULL)
			s->queue_low.last = NULL;
	}
	free(aux2);

	u->availability = 0;
	strcpy(i->data.status, "intervened");

	intervention_node *nou = (intervention_node *)
		malloc(sizeof(intervention_node));
	// verificare alocare de memorie
	if (nou == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return;
	}
	nou->data.incident = &(i->data);
	nou->data.unit = u;

	// legarea in lista de interventii
	nou->prev = s->interventions->prev;
	nou->prev->next = nou;
	s->interventions->prev = nou;
	nou->next = s->interventions;

	// adaugarea in stiva
	intervention_s_node *n = (intervention_s_node *)
		malloc(sizeof(intervention_s_node));
	// verificare alocare de memorie
	if (n == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return;
	}
	n->incident = nou;
	n->next = s->front;
	s->front = n;
}
/*-------------------------------------------------------------------*/

/*-----------------------UNDO_LAST_DISPATCH--------------------------*/
void undo_last_dispatch(system_s *s, FILE *f)
{
	intervention_s_node *s_nod;
	intervention_node *nod = NULL;
	while (s->front != NULL)
	{
		s_nod = s->front;
		s->front = s_nod->next;
		nod = s_nod->incident;
		free(s_nod);
		if (strcmp(nod->data.incident->status, "intervened") == 0)
			break;
		nod = NULL;
	}
	if (nod == NULL)
	{
		fprintf(f, "INVALID OPERATION! ERROR 404\n");
		return;
	}

	nod->next->prev = nod->prev;
	nod->prev->next = nod->next;

	nod->data.unit->availability = 1;
	enqueue_units(&(s->queue_available_units), nod->data.unit);
	strcpy(nod->data.incident->status, "queued");

	int id = nod->data.incident->id;
	incident_node *inc_nod = s->incidents->next;
	while (inc_nod->data.id != id)
		inc_nod = inc_nod->next;

	if (strcmp(inc_nod->data.priority, "high") == 0)
		enqueue_incident(&(s->queue_high), inc_nod, 1);
	else if (strcmp(inc_nod->data.priority, "medium") == 0)
		enqueue_incident(&(s->queue_medium), inc_nod, 1);
	else if (strcmp(inc_nod->data.priority, "low") == 0)
		enqueue_incident(&(s->queue_low), inc_nod, 1);

	free(nod);
}
/*-------------------------------------------------------------------*/

/*------------------------SOLVED_INCIDENT----------------------------*/
void solved_incident(system_s *s, int id_inc, FILE *f)
{
	incident_node *inc = s->incidents->next;
	while (inc != s->incidents && inc->data.id != id_inc)
		inc = inc->next;
	if (inc == s->incidents ||
		strcmp(inc->data.status, "intervened") != 0)
	{
		fprintf(f, "INVALID OPERATION! ERROR 404\n");
		return;
	}
	strcpy(inc->data.status, "solved");

	intervention_node *nod = s->interventions->next;
	while (nod != s->interventions && nod->data.incident->id != id_inc)
		nod = nod->next;
	unit *u = nod->data.unit;
	u->availability = 1;
	enqueue_units(&(s->queue_available_units), u);
}
/*-------------------------------------------------------------------*/

/*----------------------------SHOW_UNIT------------------------------*/
void show_unit(system_s *s, int id_unit, FILE *f)
{
	int i, ok = 0;
	unit *u = s->units;
	for (i = 0; i < s->total_units; i++)
		if (u[i].id == id_unit)
		{
			switch (u[i].availability)
			{
			case 1:
				fprintf(f, "Unit %d is type %c and is available\n",
						u[i].id, u[i].type);
				break;
			case 0:
				fprintf(f, "Unit %d is type %c and is unavailable\n",
						u[i].id, u[i].type);
			}
			ok = 1;
			break;
		}
	if (ok == 0)
		fprintf(f, "INVALID OPERATION! ERROR 404\n");
}
/*-------------------------------------------------------------------*/

/*--------------------------SHOW_INCIDENT----------------------------*/
void show_incident(system_s *s, int id_incident, FILE *f)
{
	incident_node *i = s->incidents->next;
	while (i != s->incidents && i->data.id != id_incident)
		i = i->next;
	if (i == s->incidents)
	{
		fprintf(f, "INVALID OPERATION! ERROR 404\n");
		return;
	}
	fprintf(f, "Incident %d has %s priority, the following description: "
			   "\"%s\" and is %s\n",
			id_incident, i->data.priority,
			i->data.description, i->data.status);
}
/*-------------------------------------------------------------------*/

/*-----------------------SHOW_INTERVENTIONS--------------------------*/
void show_interventions(system_s *s, FILE *f)
{
	intervention_node *i = s->interventions->next;
	if (s->interventions->next == s->interventions)
	{
		fprintf(f, "No intervention has been initiated\n");
		return;
	}
	while (i != s->interventions)
	{
		fprintf(f, "Incident %d was assigned to unit %d, and has the "
				   "following status: \"%s\"\n",
				i->data.incident->id,
				i->data.unit->id, i->data.incident->status);
		i = i->next;
	}
}
/*-------------------------------------------------------------------*/

/*-------------------------------main--------------------------------*/
int main()
{
	// deschidere fisiere
	FILE *fin = fopen("dispecerat.in", "r");
	FILE *fout = fopen("dispecerat.out", "w");

	// verificare deschidere fisiere
	if (fin == NULL || fout == NULL)
	{
		printf("EROARE LA DESCHIDEREA FISIERELOR!!\n");
		return -1;
	}

	system_s s;

	// Initializare lista de incidente
	s.incidents = (incident_node *)malloc(sizeof(incident_node));
	// verificare alocare de memorie
	if (s.incidents == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return -1;
	}
	s.incidents->data.id = 0;
	strcpy(s.incidents->data.priority, "low");
	s.incidents->data.description = (char *)malloc(14 * sizeof(char));
	// verificare alocare de memorie
	if (s.incidents->data.description == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return -1;
	}
	strcpy(s.incidents->data.description, "test incident");
	strcpy(s.incidents->data.status, "solved");
	s.incidents->next = s.incidents;
	s.incidents->prev = s.incidents;

	// Initializare lista de interventii
	s.interventions = (intervention_node *)malloc(sizeof(intervention_node));
	// verificare alocare de memorie
	if (s.interventions == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return -1;
	}
	s.interventions->data.incident = NULL;
	s.interventions->data.unit = NULL;
	s.interventions->next = s.interventions;
	s.interventions->prev = s.interventions;

	// Initializare cozi si stiva cu NULL
	s.queue_available_units.first = s.queue_available_units.last = NULL;
	s.queue_high.first = s.queue_high.last = NULL;
	s.queue_medium.first = s.queue_medium.last = NULL;
	s.queue_low.first = s.queue_low.last = NULL;
	s.front = NULL;

	// Citire echipaje din fisier
	int nr_echipaje;
	fscanf(fin, "%d", &nr_echipaje);
	s.total_units = nr_echipaje;
	s.units = (unit *)malloc(nr_echipaje * sizeof(unit));
	// verificare alocare de memorie
	if (s.units == NULL)
	{
		printf("EROARE LA ALOCAREA MEMORIEI!!\n");
		return -1;
	}

	for (int i = 0; i < nr_echipaje; i++)
	{
		fscanf(fin, "%d %c", &(s.units[i].id), &(s.units[i].type));
		s.units[i].availability = 1;
		enqueue_units(&s.queue_available_units, &s.units[i]);
	}

	// Citire comenzi
	int nr_comenzi;
	fscanf(fin, "%d", &nr_comenzi);

	char comanda[30];
	for (int i = 0; i < nr_comenzi; i++)
	{
		fscanf(fin, "%s", comanda);

		if (strcmp(comanda, "ADD_INCIDENT") == 0)
		{
			int id;
			char priority[10];
			char description[1000];
			description[0] = '\0';

			fscanf(fin, "%d %s ", &id, priority);
			// Citire descriere cu descriptor de sir %[] care permite
			// citirea spatiilor 
			// Se citeste sirul cu spatii pana cand sunt intalnite
			// ghilimelele de inchidere
			// Citeste ghilimelele care incadreaza textul si le ignora,
			// fara a le salva in variabila
			fscanf(fin, "\"%[^\"]\"", description);
			add_incident(&s, id, priority, description);
		}
		else if (strcmp(comanda, "CHECK_UNITS_AVAILABILITY") == 0)
			check_units_availability(&s, fout);
		else if (strcmp(comanda, "DISPATCH") == 0)
			dispatch(&s, fout);
		else if (strcmp(comanda, "UNDO_LAST_DISPATCH") == 0)
			undo_last_dispatch(&s, fout);
		else if (strcmp(comanda, "SOLVED_INCIDENT") == 0)
		{
			int id_incident;
			fscanf(fin, "%d", &id_incident);
			solved_incident(&s, id_incident, fout);
		}
		else if (strcmp(comanda, "SHOW_UNIT") == 0)
		{
			int id_unit;
			fscanf(fin, "%d", &id_unit);
			show_unit(&s, id_unit, fout);
		}
		else if (strcmp(comanda, "SHOW_INCIDENT") == 0)
		{
			int id_incident;
			fscanf(fin, "%d", &id_incident);
			show_incident(&s, id_incident, fout);
		}
		else if (strcmp(comanda, "SHOW_INTERVENTIONS") == 0)
			show_interventions(&s, fout);
	}

	// Eliberare memorie
	// Lista de incidente
	incident_node *inc = s.incidents->next;
	while (inc != s.incidents)
	{
		incident_node *temp = inc;
		inc = inc->next;
		// Eliberam string-ul alocat dinamic
		free(temp->data.description);
		free(temp);
	}
	// Santinela
	free(s.incidents->data.description);
	free(s.incidents);

	// Lista de interventii
	intervention_node *inter = s.interventions->next;
	while (inter != s.interventions)
	{
		intervention_node *temp = inter;
		inter = inter->next;
		free(temp);
	}
	// Santinela
	free(s.interventions);

	// Stiva
	while (s.front != NULL)
	{
		intervention_s_node *temp = s.front;
		s.front = s.front->next;
		free(temp);
	}

	// Cozile
	while (s.queue_available_units.first != NULL)
	{
		unit_q_node *temp = s.queue_available_units.first;
		s.queue_available_units.first = temp->next;
		free(temp);
	}
	while (s.queue_high.first != NULL)
	{
		incident_q_node *temp = s.queue_high.first;
		s.queue_high.first = temp->next;
		free(temp);
	}
	while (s.queue_medium.first != NULL)
	{
		incident_q_node *temp = s.queue_medium.first;
		s.queue_medium.first = temp->next;
		free(temp);
	}
	while (s.queue_low.first != NULL)
	{
		incident_q_node *temp = s.queue_low.first;
		s.queue_low.first = temp->next;
		free(temp);
	}

	// Vectorul de unitati
	free(s.units);

	// Inchidere fisiere
	fclose(fin);
	fclose(fout);

	return 0;
}