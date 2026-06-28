# Sistem de Gestiune a interventiilor

Serban-Pascu Robert

* Compilare si rulare
    $ make
    $ ./dispecerat_112

## Structuri de date utilizate
Pentru implementarea acestui proiect am combinat mai multe tipuri de structuri
de date pentru a obtine o eficienta cat mai buna. Concret, am folosit:
- O lista dublu inlantuita circulara cu santinela pentru a stoca toate 
incidentele. 
- O alta lista dublu inlantuita circulara cu santinela pentru a retine 
interventiile curente (acestea reprezentand legatura directa intre 
un echipaj si un incident).
- O stiva (implementata ca lista simplu inlantuita). Aici dau "push" 
de fiecare data cand un echipaj pleaca pe teren in urma unui DISPATCH. 
A fost esentiala pentru a retine istoricul si ordinea interventiilor, 
permitandu-mi sa rezolv comanda UNDO_LAST_DISPATCH extrem de usor.
- Patru cozi (implementate tot ca liste simplu inlantuite), care retin 
doar pointeri catre elementele originale din vectorul de echipaje sau 
lista de incidente. Astfel, o coada este pentru queue_available_units, 
si 3 cozi sunt pentru incidente (high, medium, low). 
- Un vector de incidente alocat dinamic.
- Numeroase structuri pentru a grupa date precum cele necesare pentru 
nodurile listelor sau ale stivei de interventii, pentru ca mai apoi codul 
sa fie cat mai lizibil avand tipurile de date scrise clar.

## Logica programului si parsarea comenzilor
Programul incepe prin deschiderea fisierelor si initializarea campurilor din 
structura "system_s" (alocari dinamice pentru liste, initializare stiva 
si cozi cu NULL). 
Apoi trec la parsarea fisierului de intrare si alocarea dinamica 
a unui vector pentru echipaje. O provocare tehnica aici a fost citirea 
sirurilor de caractere ce contineau spatii la comanda ADD_INCIDENT. 
Am rezolvat asta direct din fscanf folosind un scanset de tipul "\"%[^\"]\"" 
pentru a capta descrierea corect, ignorand ghilimelele.
Urmeaza parcurgerea 
comenzilor din fisier si executarea acestora, apeland functiile create special.

## Functii
Pentru a pastra un cod modular si curat, am impartit logica in mai multe 
functii:

- ENQUEUE_INCIDENT: Primeste adresa incidentului creat si il adauga in coada
corespunzatoare prioritatii lui. Am implementat un parametru "poz" (1 sau 2) 
cu care ii spun functiei daca sa adauge incidentul la finalul cozii 
(comportament normal de ADD) sau la inceputul cozii (comportament necesar 
pentru comanda UNDO).
- ADD_INCIDENT: Aloca memorie pentru un nod nou de incident si pentru
string-ul descrierii, il leaga in lista dublu inlantuita mare si apoi
apeleaza functia ajutatoare enqueue_incident.
- ENQUEUE_UNITS si CHECK_UNITS_AVAILABILITY: Functii simple pentru manipularea
cozii de echipaje. Cea de check parcurge pur si simplu coada de pointeri 
"available" si numara cate noduri gaseste.
- DISPATCH: extrag primul echipaj din coada de available si caut primul 
incident luand cozile de prioritate la rand (high -> medium -> low). 
Le creez o legatura, statusul incidentului devine "intervened", 
iar interventia ajunge in stiva.
- UNDO_LAST_DISPATCH: dau "pop" din stiva pana cand gasesc ultima interventie
ce inca e in desfasurare, ii rup legaturile, intorc echipajul in coada de 
disponibilitati si pun incidentul inapoi in coada corespunzatoare
prioritatii lui.
- SOLVED_INCIDENT: caut incidentul in lista, il marchez ca "solved" 
(daca exista si e valid) si eliberez echipajul.
- SHOW_UNIT, SHOW_INCIDENT, SHOW_INTERVENTIONS: Parcurg vectorul de unitati,
respectiv listele circulare, pentru a afisa datele formatate. Daca ajung inapoi
la santinela si nu au gasit elementul cautat, afiseaza mesajul
standard de eroare.

## Gestiunea memoriei si Coding Style
Pentru a evita orice fel de eroare de executie (segfault), am adaugat validari
stricte. Absolut orice apel de malloc sau fopen din cod este urmat de
un if(...) return -1; si de un mesaj specific de eroare, pentru a ma asigura ca
memoria a fost alocata cu succes.
De asemenea, mi-am formatat tot codul astfel incat nicio linie sa nu depaseasca
limita de 80 de caractere, mentinand codul curat si aliniat frumos cu linii
si titluri.

La finalul rularii, dezmembrez manual toate strcturile de date construite:
parcurg listele eliberand intai string-urile alocate dinamic (description),
apoi nodurile, apoi golesc cozile ramase, stiva si abia la final vectorul de
echipaje si santinelele. Astfel, programul incheie rularea cu zero memory
leaks.