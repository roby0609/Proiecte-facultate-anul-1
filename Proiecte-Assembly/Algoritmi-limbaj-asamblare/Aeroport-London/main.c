#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <stdint.h>

struct date
{
	uint8_t day;
	uint8_t hour;
	uint8_t minutes;
};

struct ticket
{
	char destination[32];	   // 32 bytes
	struct date departingTime; // 3 bytes
	struct date arrivingTime;  // 3 bytes
	uint16_t bag_weight;	   // 2 bytes
	uint8_t delayMinutes;	   // 1 byte
	uint8_t delayHours;		   // 1 byte
};

extern void apply_delay(struct ticket *tickets, int nr_tickets);
extern void filter_flights(struct ticket *origTickets, struct ticket *destTickets,
						   int *nr_tickets, int min_bag_weight);
extern int sort_and_return(struct ticket *tickets, int nr_tickets,
						   struct ticket *bestTicket, char *destination);

int main()
{
	int nr_tickets;

	if (scanf("%d", &nr_tickets) != 1)
		return 1;

	struct ticket *tickets = calloc(nr_tickets, sizeof(struct ticket));
	if (tickets == NULL)
	{
		printf("Eroare la alocarea memoriei!\n");
		return -1;
	}

	for (int i = 0; i < nr_tickets; i++)
	{
		scanf("%s", tickets[i].destination);
		scanf("%hhu:%hhu:%hhu", &tickets[i].departingTime.day, &tickets[i].departingTime.hour, &tickets[i].departingTime.minutes);
		scanf("%hhu:%hhu:%hhu", &tickets[i].arrivingTime.day, &tickets[i].arrivingTime.hour, &tickets[i].arrivingTime.minutes);
		scanf("%hu", &tickets[i].bag_weight);
		scanf("%hhu:%hhu", &tickets[i].delayHours, &tickets[i].delayMinutes);
	}

	int min_bag_weight;
	char search_destination[32];

	scanf("%d", &min_bag_weight);
	scanf("%s", search_destination);

	apply_delay(tickets, nr_tickets);

	struct ticket *filtered_tickets = calloc(nr_tickets, sizeof(struct ticket));
	int nr_filtered = nr_tickets;
	if (filtered_tickets != NULL)
		filter_flights(tickets, filtered_tickets, &nr_filtered, min_bag_weight);

	struct ticket best_ticket;
	memset(&best_ticket, 0, sizeof(struct ticket));
	int found = 0;

	if (filtered_tickets != NULL && nr_filtered > 0)
		found = sort_and_return(filtered_tickets, nr_filtered, &best_ticket, search_destination);

	printf("Zboruri ramase dupa aplicarea intarzierilor si filtrare (%d):\n", nr_filtered);
	for (int i = 0; i < nr_filtered; i++)
	{
		printf("- %s | Sosire: Ziua %hhu, %02hhu:%02hhu | Bagaj acceptat: %hu kg\n",
			   filtered_tickets[i].destination,
			   filtered_tickets[i].arrivingTime.day, filtered_tickets[i].arrivingTime.hour, filtered_tickets[i].arrivingTime.minutes,
			   filtered_tickets[i].bag_weight);
	}

	printf("\nCel mai bun zbor catre %s:\n", search_destination);
	if (found)
	{
		printf("-> %s | Sosire optimizata: Ziua %hhu, %02hhu:%02hhu | Limita bagaj: %hu kg\n",
			   best_ticket.destination,
			   best_ticket.arrivingTime.day, best_ticket.arrivingTime.hour, best_ticket.arrivingTime.minutes,
			   best_ticket.bag_weight);
	}
	else
		printf("-> Nu a fost gasit niciun zbor valabil pentru destinatia ceruta.\n");

	free(tickets);
	free(filtered_tickets);

	return 0;
}