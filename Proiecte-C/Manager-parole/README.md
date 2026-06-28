# Password Manager

Serban-Pascu Robert

Un manager de parole modular, dezvoltat in limbajul C ca proiect in cadrul 
cursului de Programarea Calculatoarelor si Limbaje de Programare 1 
(Anul I, Semestrul 1). 
Proiectul include module de criptare, completare automata a datelor 
si generare securizata.
Timp de implementare ~ aproximativ 9-10 ore.

## Cifrul Vigenere
Criptarea unui text printr-o varianta modificata a cifrului
Vigenère, folosind un alfabet extins de 52 de litere (a-z, A-Z).
* Explicatii: 
    Am folosit o functie de validare a input-ului pentru afisarea
    "INVALID", o functie de indexare a literelor intr un alfabet restrans
    si o functie de criptare, care apeleaza functia de indexare
    si realizeaza criptarea folosind cheia. In main am citit 
    textul si cheia, verificat input-ul si am afisat rezultatul.
* Compilare si rulare:
    $ make vigenere
    $ ./vigenere

## AutoFill
Inlocuirea dinamica a unor sabloane/campuri dintr-un text cu 
valori predefinite, respectand alocarea exacta a memoriei.
* Explicatii: 
    Am citit caracter cu caracter, pentru a putea rezolva cazurile in care
    cuvintele sunt lipite cu separatori, care ar fi fost dificil de
    rezolvat cu strtok. Functia caracter returneaza 0 sau 1 in functie
    de caracterul primit: daca acesta este separator sau nu. Functia AutoFill
    apeleaza functia caracter si aloca dinamic rezultatul textului completat.
    In main am citit n, campurile si valorile, textul si am apelat AutoFill,
    dupa care am eliberat memoria.
* Compilare si rulare:
    $ make autofill
    $ ./autofill

## Generare Parole
Generarea unei parole complexe pornind de la un seed aleator,
aplicand dinamic 3 tipuri de codificari prin pointeri la functii.
* Explicatii: 
    Functia generare intoarce un sir aleator initial. Functia codif alege
    random care dintre cele 3 metode de codificare va fi folosita pentru caracterul
    curent si apeleaza una dintre cele 3 functii care implementeaza fiecare
    tip de codificare. In main am citit seed si L si am apelat functia de generare
    si apoi pe cea de codificare.
* Compilare si rulare:
    $ make generator_parole
    $ ./generator_parole

## Mentiuni
* Codul este impartit in functii - modularizare.
* Am folosit doar limbajul C (ANSI).
* Se elibereaza memoria alocata.
* Nu am folosit variabile globale.
* Codul este indentat.
