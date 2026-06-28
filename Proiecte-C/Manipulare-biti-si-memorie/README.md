# Sistem de utilitare si gesiune a memoriei la nivel scazut

Serban-Pascu Robert

Un set de patru programe scrise in limbajul C, axate pe operatii pe biti,
criptare si gestiunea manuala a memoriei intr-un buffer generic.

## Parcurgere labirint si navigare pe biti
Citesc o matrice ce reprezinta un labirint, unde fiecare numar se traduce 
pe 4 biti (0b abcd) si fiecare bit de 1 reprezinta un perete: bitul a pentru 
Vest, b pentru Sud, c pentru Est si d pentru Nord. Dupa matrice, citesc coordonatele 
de start (x, y) si o serie de instructiuni transmise ca un octet (byte). 
Ultimii 4 biti din octet dau directia de deplasare (la fel ca peretii), iar primii 
4 biti contin cerinte speciale: daca primul bit e 1, sarim inapoi in istoric 
un numar de pasi, iar daca e 0, repetam instructiunea curenta de x ori. 
Trebuie sa calculam pozitia finala pe grid.
    Am citit matricea si instructiunile de la tastatura. Am folosit masti
    de biti pentru a extrage directia si bucatile de control. Daca primul
    bit din instructiune este setat, inseamna ca fac un salt inapoi in
    fluxul de instructiuni, altfel repeta mutarea de un cadrul unui for,
    verificand mereu sa nu trec prin pereti sau sa ies din matrice.
* Compilare si rulare:
    $ make itinerar
    $ ./itinerar

## Protocol de criptare
Securizarea unui mesaj prin statii radio folosind o cheie dinamica de tip 
u8. Fiecare caracter din mesaj este mai intai XOR-at cu cheia, 
iar apoi ordinea bitilor sai este complet inversata. Dupa inversare, 
se aplica un algoritm de stuffing bit cu bit: daca bitul curent din mesajul 
inversat se potriveste ca valoare cu bitul cheii de pe aceeasi pozitie, se 
adauga un bit de control 1, altfel se adauga 0. Rezultatul final se converteste 
in format Big Endian, se salveaza pe un 16 biti si se afiseaza in hexa.
    Functia encrypt_message primeste mesajul si cheia. Mai intai aplic
    XOR intre ele, iar printr-un for de 8 pasi shiftez si inversez complet 
    ordinea bitilor. Dupa aceea, parcurg bitii de la stanga la dreapta, verific 
    potrivirea cu bitii cheii ca sa pun bitul de control, schimb rezultatul 
    in Big Endian prin shiftari si il returnez pentru a fi afisat cu %X.
* Compilare si rulare:
    $ make criptare
    $ ./criptare

## Decodificare date in void buffer
Gestiunea si stocarea unor obiecte de tipuri complet diferite (cod 1 pentru char, 
cod 2 pentru int, cod 3 pentru string, cod 4 pentru hexa pe 1 octet si cod 5 
pentru hexa pe 2 octeti) intr-un singur bloc de memorie continua de tip void*. 
Datele trebuie impachetate exact in ordinea citirii, respectand structura 
tip-dimensiune-date. La final, primim o lista de indecsi si trebuie sa 
extragem exact valorile stocate pe acele pozitii fara sa stricam memoria.
    In main aloc dinamic un buffer generic de 1000 de octeti si salvez datele 
    una dupa alta dupa regula tip-dimensiune-date folosind memcpy si un offset 
    pe care il adun mereu. Functia get_items primeste valiza si indecsii, 
    parcurge memoria sarind peste elemente adunand dimensiunile citite din 
    antet pana ajunge la pozitia cautata, unde printeaza valoarea corecta 
    printr-un switch.
* Compilare si rulare:
    $ make valiza
    $ ./valiza

## Decompresie jurnal de cheltuieli
Procesarea unui jurnal de cheltuieli unde fiecare cheltuiala este compactata 
intr-un singur intreg pe 32 de biti, actionand ca un registru 
hardware. Informatiile sunt impachetate de la cel mai semnificativ byte la cel 
mai putin semnificativ byte astfel: Byte 3 (biti 24-31) reprezinta Luna, 
Byte 2 (biti 16-23) reprezinta Ziua, Byte 1 (biti 8-15) reprezinta Codul Categoriei 
(1=Food, 2=Transport, 3=Accommodation, 4=Entertainment), iar Byte 0 (biti 0-7) 
reprezinta Suma in euro. Trebuie sa calculam sumele totale cheltuite pe categorii 
intr-o anumita luna data ca tinta.
    Am citit numarul de tranzactii si luna cautata. Pentru fiecare tranzactie 
    citita in format hexa, folosesc shiftari la dreapta (>> 24, >> 8) si masti 
    pe biti (& 0xFF) ca sa izolez octetul pentru luna, codul categoriei si suma. 
    Daca luna coincide cu cea cautata, adun valoarea sumei in pozitia corecta 
    din vectorul de frecventa si afisez rezultatele formatate la final.
* Compilare si rulare:
    $ make cheltuieli
    $ ./cheltuieli

## Mentiuni
* Codul este impartit in functii - modularizare.
* Toate alocarile dinamice sunt verificate si memoria este eliberata complet.
* Nu am folosit variabile globale sau statice.
* Codul este indentat.