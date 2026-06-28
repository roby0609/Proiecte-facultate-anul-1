from flask import Flask, render_template, request, redirect, url_for, session
import json
import os
import datetime

app = Flask(__name__)
app.secret_key = 'parola_mea_super_secreta'

def get_produse():
    with open('produse.json', 'r', encoding='utf-8') as f:
        return json.load(f)

@app.route('/')
def index():
    produse = get_produse()
    return render_template('index.html', produse=produse)

@app.route('/cart')
def cart():
    produse_toate = get_produse()
    cosul_meu = []
    total_leva = 0 
    
    curs_in_leva = {
        "lei": 0.40, 
        "€": 1.95, 
        "$": 1.80, 
        "£": 2.27, 
        "bitcoin": 120000, 
        "patrujdă bani": 0,
        "bete jumate oferta doar pentru tine": 932
    }
    
    if 'cos' in session:
        for item in session['cos']:
            for p in produse_toate:
                if p['id'] == item['id']:
                    pret_real = float(p.get('pret', 0))
                    cantitate = int(item['cantitate'])
                    valuta_p = str(p.get('valuta', 'Lei'))
                    
                    produs_in_cos = {
                        'id': p['id'],
                        'nume': p['nume'],
                        'pret': pret_real,
                        'valuta': valuta_p,
                        'cantitate': cantitate,
                        'subtotal': pret_real * cantitate
                    }
                    cosul_meu.append(produs_in_cos)
                    
                    valuta_cautata = valuta_p.lower().strip()
                    rata_conversie = curs_in_leva.get(valuta_cautata, 1)
                    
                    total_leva += (produs_in_cos['subtotal'] * rata_conversie)
                    
    total_leva = round(total_leva, 2)
    return render_template('cart.html', produse_cos=cosul_meu, total=total_leva)

@app.route('/cart/add-item/')
def add_item():
    id_produs = request.args.get('id', type=int)
    
    if 'cos' not in session:
        session['cos'] = []
        
    cosul = session['cos']
    gasit = False
    
    for item in cosul:
        if item['id'] == id_produs:
            item['cantitate'] += 1
            gasit = True
            break
            
    if not gasit:
        cosul.append({'id': id_produs, 'cantitate': 1})
        
    session['cos'] = cosul
    session.modified = True
    
    return redirect(url_for('cart'))

@app.route('/cart/remove-item')
def remove_item():
    id_produs = request.args.get('id', type=int)
    if 'cos' in session:
        cos_nou = []
        for item in session['cos']:
            if item['id'] != id_produs:
                cos_nou.append(item)
        session['cos'] = cos_nou
        session.modified = True
        
    return redirect(url_for('cart'))

@app.route('/checkout', methods=['GET', 'POST'])
def checkout():
    if request.method == 'POST':
        full_name = request.form.get('full_name')
        email = request.form.get('email')
        phone = request.form.get('phone')
        address = request.form.get('address')
        payment_method = request.form.get('payment_method')
        
        print("--- O NOUA COMANDA A FOST PRIMITA ---")
        print(f"Nume: {full_name}, Email: {email}, Plata: {payment_method}")
        
        if not os.path.exists('comenzi_salvate'):
            os.makedirs('comenzi_salvate')
            
        timp = datetime.datetime.now().strftime("%Y-%m-%d_%H-%M-%S")
        nume_fisier = f"comenzi_salvate/comanda_{timp}.txt"
        
        with open(nume_fisier, 'w', encoding='utf-8') as f:
            f.write(f"Nume: {full_name}\nEmail: {email}\nTelefon: {phone}\nAdresa: {address}\nMetoda plata: {payment_method}\n")
            
        session.pop('cos', None) 
        return render_template('contact.html', mesaj="Comanda a fost salvata pe server cu succes!")
        
    total_leva = 0
    curs_in_leva = {"lei": 0.40, "€": 1.95, "euro": 1.95, "$": 1.80, "usd": 1.80, "£": 2.27, "bitcoin": 120000, "patrujdă bani": 0, "bete jumate oferta doar pentru tine": 932}
    
    if 'cos' in session:
        produse_toate = get_produse()
        for item in session['cos']:
            for p in produse_toate:
                if p['id'] == item['id']:
                    pret_real = float(p.get('pret', 0))
                    cantitate = int(item['cantitate'])
                    valuta_p = str(p.get('valuta', 'Lei'))
                    
                    valuta_cautata = valuta_p.lower().strip()
                    rata_conversie = curs_in_leva.get(valuta_cautata, 1)
                    
                    total_leva += (pret_real * cantitate) * rata_conversie
                    
    total_leva = round(total_leva, 2)
    return render_template('checkout.html', total=total_leva)

@app.route('/contact')
def contact():
    return render_template('contact.html')

@app.route('/review')
def review():
    return render_template('review.html')    

if __name__ == '__main__':
    app.run(host='0.0.0.0', port=5000, debug=True)