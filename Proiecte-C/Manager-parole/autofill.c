#include <stdio.h>
#include <string.h>
#include <stdlib.h>

// Structura pentru perechile de campuri si valori
typedef struct
{
    char *field;
    char *value;
} pair;

// Functia 'caracter' returneaza 1 daca caracterul primit este cifra,
// litera sau _ si 0 daca e orice alt caracter
int caracter(char c)
{
    if ((c >= '0' && c <= '9') || (c >= 'a' && c <= 'z') ||
        (c >= 'A' && c <= 'Z') || c == '_')
        return 1;
    return 0;
}

// Functia 'Autofill' prelucreaza textul formularului caracter cu caracter
// si imparte in cuvinte, pastrand semnele de punctuatie la locul lor.
char *AutoFill(char *text, pair *p, int n)
{
    int i, j, ind_text = 0, L = strlen(text), l = 0, gasit;
    char cuv[5000], *rez = NULL, c;

    for (i = 0; i <= L; i++)
    {
        c = text[i];
        // Parcurgem caracter cu caracter si verificam daca este separator
        // sau poate face parte dintr un cuvant
        if (caracter(c))
            cuv[l++] = c;
        else
        {
            if (l > 0)
            {
                cuv[l] = 0;
                gasit = 0;

                for (j = 0; j < n; j++)
                    // Verificam daca cuvantul este un camp
                    if (strcmp(cuv, p[j].field) == 0)
                    {
                        gasit = 1;
                        // Realocam memorie pentru rez cu lungimea valorii
                        rez = (char *)realloc(rez,
                                        (ind_text + strlen(p[j].value) + 1));

                        strcpy(rez + ind_text, p[j].value);
                        ind_text = ind_text + strlen(p[j].value);
                        break;
                    }
                if (!gasit)
                {
                    // Realocare memorie pentru cuvantul din text
                    rez = (char *)realloc(rez,
                                          (ind_text + l + 1) * sizeof(char));
                    strcpy(rez + ind_text, cuv);
                    ind_text = ind_text + l;
                }

                l = 0;
            }

            if (c != '\0')
            {
                //Realocare memorie pentru separator
                rez = (char *)realloc(rez, (ind_text + 2) * sizeof(char));
                rez[ind_text++] = c;
            }
        }
    }

    rez[ind_text] = '\0';
    return rez;
}

// Functia 'main' in care citim n, campurile si calorile
// si textul formularului, alocam memorie si apelam functia de prelucrare
int main()
{
    int n, i, c;
    char text[11000], buff1[11000], buff2[11000], *rez;
    pair *p = NULL;

    scanf("%d", &n);
    p = (pair *)malloc(n * sizeof(pair));

    // Citirea campurilor si a valorilor
    for (i = 0; i < n; i++)
    {
        scanf("%s", buff1);
        scanf("%s", buff2);

        // Aloc memorie pentru buffere
        p[i].field = (char *)malloc(strlen(buff1) + 1);
        p[i].value = (char *)malloc(strlen(buff2) + 1);

        strcpy(p[i].field, buff1);
        strcpy(p[i].value, buff2);
    }

    getchar(); // Pentru '\n' de dupa perechi

    // Citim textul caracter cu caracter
    i = 0;
    while ((c = getchar()) != EOF)
        text[i++] = (char)c;
    text[i] = 0;

    // Apelul functiei 'Autofill' si afisarea rezultatului
    rez = AutoFill(text, p, n);
    printf("%s", rez);

    // Eliberare memorie
    free(rez);
    for (i = 0; i < n; i++)
    {
        free(p[i].field);
        free(p[i].value);
    }
    free(p);

    return 0;
}
