# Sistem de indexare a fisierelor

Serban-Pascu Robert

* Compilare si rulare
    $ make
    $ ./search_index

## Structuri de date utilizate
Am utilizat structurile de date impuse, combinandu-le pentru a asigura
o gestionare eficienta. Am grupat datele fiecarei structuri de date
in cate o structura pentru lizibilitate si robustete:
- Arbore multicai de regasire (Trie): Este structura centrala a proiectului,
utilizata pentru a indexa cuvintele-cheie. Fiecare nod contine un vector de 
pointeri catre fii (26 pentru literele mici), un camp nr_cuvinte (folosit ca 
flag pentru final de cuvant), nr_fii (retine cati fii nu sunt NULL),
pass_cnt (pentru a contoriza cate cuvinte trec prin acel nod) si, 
cel mai important, un vector alocat dinamic de referinte 
(nod_fisier **fis) catre fisierele care contin acel cuvant, impreuna
cu cap si nr_fis (pentru capacitatea si dimensiunea actuala a vectorului 
de fisiere)
- Lista dublu inlantuita: Am folosit-o pentru a stoca fisierele 
propriu-zise in ordinea adaugarii lor. Fiecare nod din lista retine
identificatorul, scorul si un vector de string-uri pentru cuvintele-cheie
unice ale fisierului respectiv. 
- Max-Heap: Utilizat exclusiv pentru operatia TOPK. Heap-ul este construit
pe baza scorului de relevanta al fisierelor, avand ca regula de departajare
ordinea lexicografica a id-urilor in cazul scorurilor egale. 

## Logica programului si parsarea comenzilor
Programul incepe prin deschiderea fisierelor indexare.in si indexare.out
si initializarea structurilor de baza. Am implementat o bucla care citeste
numarul total de operatii si apoi analizeaza fiecare comanda folosind fscanf
si strcmp. Apoi apelez functia corespunzatoare comenzii si programul continua
cu codul din functii.

## Functii
Am modularizat codul pentru a asigura o lizibilitate crescuta:
- ADD si ADDKW:
Aceste functii insereaza fisierele in lista si cuvintele
in Trie. La fiecare inserare in Trie, nodurile terminale isi maresc dinamic
capacitatea vectorului de referinte prin realloc (dubland memoria cand se
atinge limita).
- DEL si DELKW:
Dupa eliminarea unei referinte dintr-un nod terminal, am implementat o
functie recursiva de stergere care "urca" in arbore si elimina nodurile care
devin inutile (cele care nu mai sunt terminale si nu mai au fii).
- TOPK:
Extrage referintele dintr-un nod terminal si le organizeaza intr-un
heap. Folosind operatiile de sift-up si sift-down, extrag
cele mai bune k elemente, garantand astfel ordinea ceruta.
- PRINT:
Parcurge arborele in adancime (DFS) pentru a afisa toate
cuvintele in ordine lexicografica, impreuna cu fișierele lor sortate.
- PREFIX (Bonus):
Localizez nodul unde se termina prefixul, apoi parcurg recursiv tot subarborele
acelui nod pentru a colecta toate fisierele unice intalnite in nodurile
terminale. Rezultatele sunt sortate lexicografic inainte de afisare si sunt
eliminate duplicatele.

## Gestiunea memoriei si Coding Style
- Am verificat fiecare apel de malloc si realloc pentru
a preveni erorile de alocare. Pentru a trece testele de Valgrind,
am implementat o functie recursiva free_arbore_regasire care elibereaza
fiecare nod, vectorul de fii si vectorul de referinte. De asemenea,
am avut grija sa eliberez toate string-urile din structura fișierelor si
lista dublu inlantuita la finalul programului. Programul incheie rularea
cu zero memory leaks.
- Codul respecta limita de caractere pe linie astfel incat sa poata fi usor
vizualizat si este comentat corespunzator pentru a explica in mod special
pasii logici mai complicati.