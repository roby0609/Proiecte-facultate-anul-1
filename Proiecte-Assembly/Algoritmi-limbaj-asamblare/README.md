# Algoritmi de nivel scazut in Limbaj de Asamblare x86-64

Serban-Pascu Robert

O colectie de patru programe axate pe programarea aproape de hardware, 
interfatarea dintre limbajul C si limbajul de asamblare pe 64 de biti, 
manipularea de structuri si vectori de frecventa.

## Monaco Grand Prix - Reparare date si lap times
Citesc doi vectori paraleli de aceeasi lungime (num_drivers): drivers_in_time (timpii de 
tur ai pilotilor, intregi pe 4 octeti) si errors (flaguri de eroare, char pe 1 octet, unde 
0 = OK si 1 = date corupte). Trebuie sa numaram toate erorile gasite si sa generam timpii 
corectati in drivers_out_time dupa regulile: daca error e 0, copiem timpul intact; daca 
error e 1 si elementul e la mijloc, timpul devine media vecinilor de la stanga si dreapta 
(rotunjita in jos); daca elementul corupt e la margini (primul sau ultimul), ia valoarea 
singurului sau vecin valabil.
    Am scris logica in monaco.asm. Folosesc registrele rdi si rsi pentru a accesa vectorii. 
    Parcurg datele intr-o bucla, identific flag-urile de eroare cu instructiunea test, iar 
    in caz de date corupte aplic salturi conditionate catre etichete speciale pentru margini 
    sau mijloc, salvand rezultatul final prin offset direct in vectorul din rcx.
* Compilare si rulare:
    $ make
    $ ./monaco

## The Royal Labyrinth of Versailles - Navigare in labirint 2D
Gasirea coordonatelor de iesire dintr-un labirint reprezentat printr-o matrice de caractere 
(char** maze) alocata dinamic, de dimensiuni m*n. Valoarea '1' reprezinta un perete, iar '0' 
reprezinta drum liber. Edi porneste mereu de la pozitia (0,0) si se poate deplasa doar pe 
directiile Sus, Jos, Stanga, Dreapta (fara diagonale). Iesirea se considera atinsa cand se 
ajunge pe ultima linie (m-1) sau ultima coloana (n-1). Exista o singura solutie corecta, 
fara fundaturi sau bifurcatii.
    In paris.asm am implementat algoritmul de parcurgere a labirintului. Incarc adresele 
    liniilor din char** prin mutari de tip qword, verific fiecare vecin valabil cu cmp si 
    fac jump direct pe etichetele de mutare (dreapta, jos, stanga, sus). Pentru a preveni 
    buclele infinite, marchez casuta curenta cu caracterul '1' inainte de a merge mai departe.
* Compilare si rulare:
    $ make
    $ ./labyrinth

## The London Airport - Operatii pe vectori de structuri
Procesarea unui vector de structuri de dimensiune fixa (42 de octeti per zbor), ce contine 
date despre destinatie, ore, minute si greutatea bagajelor. Avem 3 subtask-uri:
1. apply_delay: Adauga intarzierile de ore si minute la timpul de plecare si sosire, operand 
carry-over la ore si zile daca minutele trec de 59 sau orele de 23.
2. filter_flights: Copiaza intr-un vector nou doar zborurile ce au bag_weight >= min_bag_weight.
3. sort_and_return: Sorteaza vectorul in-place dupa criteriile: zi sosire mai mica, ora mai mica, 
minut mai mic, iar la egalitate greutate mai mare. Intoarce 1 daca gaseste un zbor spre o 
destinatie cautata sau 0 altfel.
    Codul este impartit in trei fisiere separate: London1.asm, London2.asm si London3.asm. 
    Calculez manual adresa fiecarui element inmultind indexul curent cu dimensiunea structurii (42). 
    Folosesc instructiunile div si mul pentru a calcula corect depasirile de timp la subtask-ul 1, 
    bucle de copiere byte cu byte la subtask-ul 2 si comparatii ierarhice extinse pentru sortare la subtask-ul 3.
* Compilare si rulare:
    $ make
    $ ./london

## Sudoku - Validare matrice de tip sudoku
Validarea unei table de Sudoku de dimensiuni 4x4, 9x9 sau 16x16. Task-ul este impartit in 3 
subtask-uri transmise prin functii: check_row (verifica daca o linie respecta regulile), 
check_column (verifica o coloana) si check_box (verifica un sub-patrat de dimensiune sqrt*sqrt). 
Fiecare regiune trebuie sa contina toate numerele de la 1 la dimensiunea tablei exact o singura data.
    In check_sudoku.asm am implementat algoritmii de validare. Am folosit stiva pentru a 
    construi vectori de frecventa rapizi sau am aplicat masti de biti pe registre pentru 
    a marca cifrele intalnite si a depista duplicatele. Pentru subtask-ul 3, calculez adresa 
    de pornire a sub-patratului din matrice folosind formule matematice bazate pe id-ul box-ului primit.
* Compilare si rulare:
    $ make
    $ ./sudoku
