#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Functia 'codificare1' retine numarul de aparitii
// pentru fiecare caracter in vectorul static frec
// si construieste sirul format din caracterul primit pentru codificare,
// numarul de aparitii si '\0'
char *codificare1(char c)
{
    // Vectorul de frecventa static
    // pentru a tine minte valorile intre apeluri
    static int frec[128];
    int n, cifre, cop, i;
    char *s;

    n = frec[(int)c];
    frec[(int)c]++;
    cop = n;

    // Numarul de cifre al lui n
    if (n == 0)
        cifre = 1;
    else
        cifre = 0;
    while (cop)
    {
        cifre++;
        cop /= 10;
    }

    // Alocam memorie pentru nr. de cifre + caracter + terminator
    s = (char *)malloc(cifre + 2);

    // Punem caracterul
    s[0] = c;
    if (n == 0)
        s[1] = '0';
    else
        // adaugam cifrele in sir de la coada sirului spre cap
        for (i = cifre; i > 0; i--)
        {
            s[i] = (n % 10) + '0';
            n /= 10;
        }
    s[1 + cifre] = 0;

    return s;
}

// Functia 'codificare2' aplica operatiile pe biti
// necesare codificarii
char *codificare2(char c)
{
    unsigned char cc = (unsigned char)c;
    char *s;
    int i, unu = 0, masca = 32, masca1 = 254, cifre, cop;

    // Neg bitii 3 si 6
    cc = cc ^ (1 << 3);
    cc = cc ^ (1 << 6);

    // Numarare biti de 1
    for (i = 0; i < 8; i++)
        if (((cc >> i) & 1) != 0)
            unu++;

    // OR cu 00100000 (32 in baza 10)
    cc = cc | masca;

    // Bitul de pe poz 0 setat la 0 (& cu 11111110 - 254)
    cc = cc & masca1;

    // Numarul de cifre al lui unu
    cop = unu;
    if (unu == 0)
        cifre = 1;
    else
        cifre = 0;
    while (cop)
    {
        cifre++;
        cop /= 10;
    }

    // Alocam memorie pentru nr. de biti de 1 + caracter + terminator
    s = (char *)malloc(cifre + 2);

    // Punem caracterul modificat
    s[0] = (char)cc;

    if (unu == 0)
        s[1] = '0';
    else
        // adaugam cifrele in sir de la coada sirului spre cap
        for (i = cifre; i > 0; i--)
        {
            s[i] = (unu % 10) + '0';
            unu /= 10;
        }
    s[1 + cifre] = 0;

    return s;
}

// Functia 'codificare3' transforma literele mici
// in litere mari si lasa alte caractere neschimbate
char *codificare3(char c)
{
    char *s;
    // Alocam memorie pentru caracter si '\0'
    s = (char *)malloc(2);
    if (c >= 'a' && c <= 'z')
        s[0] = c - 32;
    else
        s[0] = c;

    s[1] = 0;
    return s;
}

// Functia 'generare' intoarce un sir initial aleator, de lungime l,
// folosind functia rand si seed
char *generare(int seed, int l)
{
    int i;
    char *s;
    s = malloc(l + 1);

    // Setam seed cu functia srand
    srand(seed);

    // Generez caractere random cu codul ASCII intre 32 si 125
    // => 125-32+1=94 caractere posibile, incepand cu 32
    for (i = 0; i < l; i++)
        s[i] = (rand() % 94) + 32;

    s[l] = '\0';
    return s;
}

// Functia 'codif' primeste parola si decide aleatoriu
// ce functie de codificare sa aplice
char *codif(char *parola, int l, char *(*f[])(char))
{
    char *rez = NULL, *caracter;
    int lf = 0;

    for (int i = 0; i < l; i++)
    {
        // Alegem aleator codificarea cu codul 0, 1 sau 2
        caracter = f[rand() % 3](parola[i]);

        // Realocam sirul final si lipim caracterul codificat
        rez = realloc(rez, lf + strlen(caracter) + 1);
        strcpy(rez + lf, caracter);

        lf += strlen(caracter);
        free(caracter);
    }
    return rez;
}

// Functia 'main' in care citesc seed si L si apelez functiile 'generare'
// si 'codif', afisez rezultatul codificarii si eliberez memoria
int main()
{
    //2 pointeri la siruri de caractere si un vector de pointeri la functii 
    char *init, *rez; 
    char *(*codificari[3])(char) = {codificare1, codificare2, codificare3};
    int seed, L;

    scanf("%d%d", &seed, &L);
    init = generare(seed, L);
    rez = codif(init, L, codificari);

    printf("%s\n", rez);

    //Eliberare memorie 
    free(init);
    free(rez);
    return 0;
}