# Structuri dinamice si utilitare in Limbaj de Asamblare

Serban-Pascu Robert

Un set de programe avansate scrise in limbaj de asamblare x86-64, axate pe
managementul heap-ului, evaluarea de expresii pe stiva, functii variadice
si algoritmi de backtracking.

## Implementare vector dinamic pe heap
Crearea unei structuri de vector dinamic (struct vector { int *arr; int len; int cap; }) 
si a functiilor de gestionare a memoriei. Functia new_vector aloca structura si array-ul 
pe heap. set_element si get_element modifica/citesc datele la o pozitie valida, verificand 
limitele. push_element insereaza la final si dubleaza capacitatea vectorului cand se atinge 
limita. pop_element sterge de la final si reduce capacitatea la jumatate daca este posibil, 
fara ca aceasta sa scada sub valoarea 1. free_vector elibereaza toata memoria.
    Am implementat toate functiile in my_vector.asm gestionand manual pointerii din 
    structura. La push_element fac verificarea len == cap si apelez realloc in C pentru 
    a dubla memoria array-ului intern, iar la pop_element folosesc o logica similara 
    pentru a micsora capacitatea la jumatate atunci cand elementele ocupa prea putin spatiu.
* Compilare si rulare:
    $ make
    $ ./my_vector

## Reverse polish notation - Evaluator de Expresii pe Stiva
Evaluarea unor expresii matematice scrise in Notatie Poloneza Inversa (postfixata), unde 
operatorii urmeaza dupa operanzi (ex: "5 1 2 + 4 * + 3 -"). Elementele (numere sau operatori) 
sunt citite ca siruri de caractere linie cu linie din stdin pana la EOF. Numerele trebuie 
convertite in intregi pe 64 de biti (int64_t) si salvate pe stiva, iar la intalnirea unui 
operator (+, -, *, /) se scot ultimele doua valori de pe stiva, se face calculul si se pune 
rezultatul inapoi. La final, se afiseaza singurul numar ramas.
    Logica este scrisa in reverse_polish_notation.asm, unde am folosit stiva hardware a 
    procesorului pentru a stoca numerele convertite cu functia atol din C. La citirea unui 
    operator, dau pop in registre, execut operatia aritmetica respectiva si dau push la 
    rezultat, avand grija la ordinea operanzilor la scadere si impartire (A - B, respectiv A / B).
* Compilare si rulare:
    $ make
    $ ./reverse_polish_notation

## Functie variadica printf custom
Implementarea functiei variadice my_printf(const char *format, ...) care poate primi un 
numar variabil de argumente, fara a folosi functia standard printf din C. Singura functie 
externa permisa pentru afisarea caracterelor pe ecran este putc(). Trebuie sa decodificam 
si sa afisam formatarile pentru caractere (%c), siruri de caractere (%s) si intregi fara 
semn pe 64 de biti (%lu).
    In my_printf.asm parcurg sirul de format byte cu byte. Cand intalnesc caracterul '%', 
    verific urmatorul byte pentru a identifica tipul de date. Argumentele variabile sunt 
    extrase din registrele stabilite de conventia de apelare ABI (rsi, rdx, rcx, r8, r9) 
    sau de pe stiva daca sunt mai multe. Pentru %lu am realizat un algoritm de impartiri 
    succesive la 10 pentru a extrage si printa cifrele in ordine.
* Compilare si rulare:
    $ make
    $ ./my_printf

## Secventa Langford - Validare si backtracking pe secvente
Lucrul cu secvente Langford de ordin n (o secventa de lungime 2n formata din perechi de 
numere de la 1 la n, unde intre cele doua aparitii ale numarului k se afla exact k elemente). 
Functia check_langford primeste un vector si lungimea lui si intoarce 1 daca e o secventa 
Langford valida sau 0 altfel. Functia generate_langford_sequences verifica daca se pot genera
secvente Langford pentru un n dat si apoi genereaza toate secventele Langford posibile pentru ordinele
3 si 4 si le returneaza sortate lexicografic intr-o matrice.
    Codul este implementat in langford.asm. Pentru verificare, parcurg vectorul si caut 
    perechea fiecarui numar, calculand distanta dintre indecsi. Pentru generare am scris 
    un algoritm recursiv de backtracking direct in asamblare, salvand starea pe stiva si 
    completand vectorii pana cand gasim o solutie valida care este salvata in matrice.
* Compilare si rulare:
    $ make
    $ ./langford

## Puzzle-uri si operatii logice pe biti
1. ave: primeste un sir sursa si unul destinatie si schimba caracterele dupa formula (c - 'A' + n) mod 31 + 'A'.
2. switch_cases: inverseaza capitalizarea literelor dintr-un string (mari in mici si invers).
3. heavy: verifica daca cel mai semnificativ bit (MSB) al unui numar este 1 si daca valoarea obtinuta prin concatenarea octetilor 3 si 4 depaseste 255.
4. flat_matrix: primeste o matrice n*n liniarizata intr-un vector si afiseaza cel mai mare numar de pe fiecare coloana.
    Toate functiile sunt scrise in diverse.asm. Am folosit operatii pe biti (and, or, xor, shl, shr) 
    pentru a izola si manipula octetii ceruti la subtask-ul heavy, iar pentru string-uri si 
    matrice am implementat parcurgeri liniare in memorie bazate pe registre de indexare.
* Compilare si rulare:
    $ make
    $ ./diverse
