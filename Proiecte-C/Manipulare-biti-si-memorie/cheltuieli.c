#include <stdio.h>
#include <stdint.h>

// pseudonime pentru tipurile de date 
typedef uint8_t u8;
typedef uint32_t u32;

int main(void)
{
	// citire si alocare variabile
	int nr_transactions, target_month, sums[5] = {0};
	scanf("%d %d", &nr_transactions, &target_month);

	u32 transaction;
	for (int i = 0; i < nr_transactions; i++) {
		scanf("%x", &transaction);

		// shiftare cu 24 biti pentru a lua primul octet
		// si aplicare & pentru a lua numarul propriu-zis
		u8 month = (transaction >> 24) & 0xFF;

		// shiftare cu 16 biti pentru al 2 lea octet
		// si punerea valorii pe o variabila de 8 biti
		// asa incat sa iau doar octetul pentru zi, dar nu folosesc variabila:

		// u8 day = (transaction >> 16) & 0xFF;

		// shiftare cu 8 biti pentru codul cheltuielii
		u8 code = (transaction >> 8) & 0xFF;
		// suma cheltuita este in ultimul octet
		u8 amount = transaction & 0xFF;

		if (month == target_month && code >= 1 && code <= 4)
			sums[code] += amount;
	}

	printf("1 : %d\n2 : %d\n3 : %d\n4 : %d\n\n",
		   sums[1], sums[2], sums[3], sums[4]);

	return 0;
}
