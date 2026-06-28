# Portofoliu proiecte - Serban-Pascu Robert 

* Universitatea Politehnica Bucuresti - Facultatea de Automatica si Calculatoare
* Anul 1 - grupa 313CC

Acest repository centralizeaza proiectele si temele realizate pe parcursul primului an de facultate. Codul urmareste o evolutie clara, trecand de la aplicatii web full-stack de nivel inalt pana la optimizari matematice scrise direct pentru procesor.

## Structura repository-ului
Proiectele sunt organizate modular in trei mari directoare, in functie de limbajele si tehnologiile utilizate:

## 1. Proiecte C - Structuri de Date si Gestiunea Memoriei
Fiecare subfolder contine implementari axate pe alocare dinamica riguroasa pe heap si eficienta algoritmica:

- Sistem de Indexare a Fisierelor: Motor de cautare bazat pe un arbore multicai de regasire (Trie) si sortare prin Max-Heap.

- Dispecerat Urgente 112: Simulator de alocare a echipajelor folosind cozi de prioritate si stive implementate pe liste circulare.

- Manipulare-biti-si-memorie: Suita de utilitare pentru manipulare la nivel de bit, criptare XOR cu bit-stuffing si serializare de date intr-un buffer generic void*.

## 2. Proiecte-Assembly - Programare de Nivel Scazut x86-64
Proiecte scrise in sintaxa NASM pe 64 de biti, pornite prin drivere de control (fisiere main.c) din C:

- Circuit-Monaco: Algoritm de reparare a vectorilor de timpi corupti prin calculul mediei vecinilor pe registre.

- Labirint-Versailles: Parcurgere si evadare dintr-o matrice 2D (char) alocata dinamic.

- Aeroport-London: Gestiunea unui vector de structuri de 42 de octeti fara padding (calcul manual de offset-uri, carry-over de timp si sortare ierarhica).

- Validator-sudoku: Verificarea matricilor Sudoku (4x4, 9x9, 16x16) prin vectori de frecventa construiti direct pe stiva.

- Alocare-dinamica: Implementarea unei structuri de vector dinamic direct in asamblare, care gestioneaza memoria pe heap.

- Notatie-postfixata: Un calculator bazat pe stiva care evalueaza expresii matematice scrise in notatie postfixata (unde operatorii vin dupa numere).

- My-printf: O replica personalizata a functiei standard printf, capabila sa primeasca un numar necunoscut de argumente (...).

- Secventa-Langford: Un utilitar axat pe verificarea si generarea de secvente matematice de tip Langford (perechi de numere unde distanta dintre ele este egala cu valoarea lor).

- Diverse: O colectie de patru functii independente care executa operatii matematice si logice simple pe string-uri, matrice liniarizate si bitii unui numar intreg (cifrari elementare, inversari de litere, validari de octeti si gasirea de maxime pe coloane).

## 3. Proiecte-web - Aplicatii Full-Stack si Containerizare
Director orientat spre interactiuni asincrone, stocare de date si portabilitatea mediului de rulare:

- Shopping Cart: Magazin online parodic cu catalog dinamic din JSON, interactiune asincrona in JavaScript (Fetch API / AJAX) pentru adaugare in cos fara refresh, persitenta prin sesiuni si generare locala de comenzi. Intreaga aplicatie este containerizata folosind Docker.

## Standarde tehnice si reguli generale
Zero Memory Leaks: Toate alocarile dinamice din C si Asamblare sunt verificate strict si eliberate complet la finalul executiei (validat prin Valgrind).

Conventii Hardware: Proiectele din Assembly respecta normele System V AMD64 ABI pentru transmiterea argumentelor si salvarea registrelor obligatorii (rbx, rsp, rbp, r12-r15).

Cod Curat: Proiectele sunt complet modularizate in functii, indentate corespunzator si documentate individual prin README-uri dedicate in fiecare folder.