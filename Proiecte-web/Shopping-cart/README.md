# Shopping Cart

## Descriere
Acesta este un magazin online pamflet construit folosind Python, Flask si Bootstrap. 
Am personalizat site-ul cat mai mult ca sa arate si sa functioneze cat mai amuzant.

## Arhitectura si design
- Backend: Am folosit Flask. Functionalitatea este separata: 
logica e in `server.py`, iar datele produselor (ca sa evit hardcodarea) sunt incarcate dinamic din `produse.json`.
- Frontend: HTML randat cu Jinja2 (extinzand un `base.html` comun pentru bara de navigatie) si stilizat cu clase de utility din Bootstrap 5.
- Sesiuni: Cosul de cumparaturi este salvat in session-ul browserului, facandu-l persistent la refresh.
- Persistenta: Formularul de checkout genereaza automat fisiere .txt locale in folderul `comenzi_salvate/`.

## Structura proiectului si rolul fisierelor
- `produse.json`: Functioneaza ca o baza de date pentru a evita hardcodarea informatiilor in codul aplicatiei. Este un fisier text structurat (lista de dictionare) din care backend-ul extrage dinamic produsele, preturile si valutele.
- `server.py`: Reprezinta "creierul" aplicatiei (backend-ul construit cu Flask). Gestioneaza rutele REST-ful cerute in enunt (ex. `/cart/add-item/`), prelucreaza calculele de conversie valutara si manipuleaza `session`-ul browserului pentru a mentine cosul de cumparaturi persistent la refresh.
- `requirements.txt`: Listeaza dependentele Python necesare rularii proiectului (pachetul `Flask`).
- `Dockerfile`: Asigura portabilitatea si reproducerea exacta a mediului de rulare.
- Folderul `templates/`: Contine interfata grafica (Frontend-ul) scrisa in HTML, stilizata cu Bootstrap 5 si procesata de motorul Jinja2.
    - `base.html`: Este sablonul parinte care contine elementele comune (meniul de navigare, importurile CSS externe). Celelalte pagini extind acest sablon pentru a evita codul duplicat, respectand bunele practici.
    - `index.html`, `cart.html`, `checkout.html`, `contact.html`: Vizualizarile specifice pentru fiecare ruta (pagina separata) si functionalitate a magazinului.
- Folderul `comenzi_salvate/`: Aici este demonstrata persistenta datelor. Datele trimise prin metoda POST pe formularul de `/checkout` sunt formatate si salvate pe disk sub forma de fisiere `.txt` individuale pentru fiecare comanda noua.
- Folderul `static/`: Conține resursele media ale site-ului, imaginile `recenzie.png` și `recenzie2.png` folosite pe paginile de review-uri.

## Detalii extra
1. Produsele au preturi in valute diferite - Lei, Euro, Bitcoin, bete;))), etc.. La final, in cos si pe pagina de checkout, un dictionar de conversie transforma totul intr-o valuta unica (Leva, ca tot a disparut recent).
2. Adaugarea in cos pe pagina principala se face in fundal folosind JavaScript (fetch). Am implementat si o notificare cu Bootstrap care apare fara sa dea refresh paginii, pentru a alerta clientul ca a fost adaugat produsul in cosul de cumparaturi.
3. Am adaugat stelute pentru review-uri diferite fiecarui produs - cu exceptia golfului si a tankului ca sa mai ramana clienti totusi;))
4. Am adaugat o pagina suplimentara cu review-uri detaliate de la clienti, din nou, scrise intr-o nota umoristica.

## Rulare Docker
Se poate rula construind imaginea cu `docker build -t shopping-cart ./` 
si pornind containerul cu `docker run -p 5000:5000 -it shopping-cart`.