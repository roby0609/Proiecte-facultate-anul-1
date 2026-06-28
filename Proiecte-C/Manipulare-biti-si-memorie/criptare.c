#include <stdio.h>
#include <stdint.h>

// pseudonime pentru tipurile de date 
typedef uint8_t u8;
typedef uint16_t u16;

u16 encrypt_message(u8 msg, u8 key)
{
	u8 xor_msg = msg ^ key;
	u8 rev = 0;

	u16 rez = 0;

	// inversare
	for (int i = 0; i < 8; i++) {
		// shiftez spre stanga
		rev <<= 1;
		// setez cel mai nesemnificativ bit
		// in functie de ultimul bit din xor_msg
		rev |= (xor_msg & 1);
		xor_msg >>= 1;
	}

	// umplere
	for (int i = 7; i >= 0; i--) {
		// shiftare la stanga cu 2 pozitii pentru bitii care vor fi adaugati
		rez <<= 2;

		// iau bitii de la stanga la dreapta
		int bit_data = (rev >> i) & 1;
		int bit_key = (key >> i) & 1;
		int bit_control = 0;
		if (bit_data == bit_key)
			bit_control = 1;

		// adaugare bit din mesajul inversaj + bit de umplere in rezultat
		int couple_bits = (bit_data << 1) | bit_control;
		rez |= couple_bits;
	}

	// Big Endian
	u16 aux = rez << 8;
	rez >>= 8;
	rez |= aux;

	return rez;
}

int main()
{
	// variabile temporare pentru citire in hexa
	unsigned int temp_msg = 0;
	unsigned int temp_key = 0;

	if (scanf("%x %x", &temp_msg, &temp_key) == 2) {
		u16 msg = 0, rez = 0;
		u8 key = 0;

		msg = (u16)temp_msg;
		key = (u8)temp_key;

		// apel functie
		rez = encrypt_message(msg, key);

		printf("0x%X\n", rez);
	}

	return 0;
}
