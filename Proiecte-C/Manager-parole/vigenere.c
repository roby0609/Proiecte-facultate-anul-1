#include <stdio.h>
#include <string.h>

// Functia 'validare' de validare a input-ului
// scoate '\n' citit de fgets daca exista
// Textul si cheia sunt valide doar daca contin numai litere
// Returneaza 1 daca textul e valid si 0 in caz contrar
int validare(char *s)
{
    int i, l = strlen(s);

    //Eliminare '\n', daca exista
    if(s[l - 1] == '\n')
    {
        s[l - 1] = 0;
        l--;
    }

    if (l == 0)
        return 0;

    //Verificare daca exista alte caractere in afara de litere
    for (i = 0; i < l; i++)
        if (s[i] < 'A' || (s[i] > 'Z' && s[i] < 'a') || s[i] > 'z')
            return 0;
    
    return 1;
}

// Avem nevoie de un set de caractere restrans,
// format doar din litere mici si mari
// Functia 'indexare' atribuie fiecarei litere un numar
// a-z => 0-25 ; A-Z => 26-51
int indexare(char lit)
{
    if (lit >= 'a' && lit <= 'z')
        return lit - 'a';

    return lit - 'A' + 26;
}

// Functia de criptare care primeste ca parametrii:
// textul, cheia si parola, pe care o modifica
void criptare(char *t, char *c, char *p)
{
    int i, index_text, index_cheie, index_parola;
    int lt = strlen(t), lc = strlen(c);

    for (i = 0; i < lt; i++)
    {
        //Index pt caracter text si cheie
        index_text = indexare(t[i]);
        index_cheie = indexare(c[i % lc]);

        //Aplicam %52 la suma indicilor, ca sa ramanem in setul stabilit
        index_parola = (index_text + index_cheie) % 52;

        //Atribuim litera corespunzatoare dupa codificare in sirul p
        if (index_parola >= 0 && index_parola <= 25)
            p[i] = index_parola + 'a';
        else
            p[i] = index_parola - 26 + 'A';
    }
    //Terminator de sir
    p[lt] = 0;
}

// Citirea textului si a cheii de la tastatura si implementarea functiilor
int main()
{
    char text[20000], cheie[20000], parola[20000];
    
    //Citire cheie si text si verificare
    if (fgets(cheie, 20000, stdin) == NULL)
        return 0;
    if (fgets(text, 20000, stdin) == NULL)
        return 0;

    //Afisare "INVALID" daca textul sau cheia nu e bun/buna
    if (!validare(text) || !validare(cheie))
    {
        puts("INVALID");
        return 0;
    }

    //Apelul functiei 'criptare'
    criptare(text, cheie, parola);
    puts(parola);
    return 0;
}