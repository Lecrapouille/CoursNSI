# Les API REST — Interagir avec une base de données Pokémon

> **Niveau** : Terminale NSI  
> **Prérequis** : HTML/CSS de base, Python (fonctions, dictionnaires), notions de base de données SQL (vues dans un autre cours)

---

## 1. Qu'est-ce qu'une API REST ?

### 1.1 Le problème à résoudre

Imagine que tu veux afficher des informations sur des Pokémon dans une page web. Ces données sont stockées dans une base de données sur un **serveur**. Comment les récupérer depuis ton navigateur ?

La réponse : une **API** (Application Programming Interface).

Une API REST est un **contrat de communication** entre un client (ton navigateur, ton script Python) et un serveur. Elle définit :

- **Quelles URL** on peut appeler
- **Quelle méthode HTTP** utiliser (`GET`, `POST`, `PUT`, `DELETE`)
- **Quel format** les données ont en retour (généralement **JSON**)

```
Client (navigateur)          Serveur (API REST)
      |                             |
      |  GET /api/pokemons/25       |
      | --------------------------> |
      |                             |  Cherche dans la BDD
      |  { "id": 25, "nom": "Pikachu", "type": "Électrik" }
      | <-------------------------- |
```

### 1.2 Les méthodes HTTP

| Méthode  | Action               | Exemple                          |
|----------|----------------------|----------------------------------|
| `GET`    | Lire une ressource   | Récupérer un Pokémon             |
| `POST`   | Créer une ressource  | Ajouter un nouveau Pokémon       |
| `PUT`    | Modifier une ressource | Mettre à jour un Pokémon       |
| `DELETE` | Supprimer            | Supprimer un Pokémon             |

### 1.3 Les codes de statut HTTP

Le serveur répond toujours avec un **code de statut** :

| Code | Signification         |
|------|-----------------------|
| 200  | OK — succès           |
| 201  | Created — créé        |
| 400  | Bad Request — requête invalide |
| 404  | Not Found — ressource introuvable |
| 500  | Internal Server Error — bug côté serveur |

### 1.4 Le format JSON

Les API REST échangent des données en **JSON** (JavaScript Object Notation) :

```json
{
  "id": 25,
  "nom": "Pikachu",
  "type_principal": "Électrik",
  "type_secondaire": null,
  "pv": 35,
  "attaque": 55,
  "defense": 40,
  "vitesse": 90
}
```

JSON ressemble beaucoup aux **dictionnaires Python** et aux **objets JavaScript** — c'est intentionnel !

---

## 2. Côté serveur — L'API Python avec Flask

### 2.1 Installation

```bash
pip install flask
```

### 2.2 La base de données SQLite

On suppose une base `pokedex.db` avec la table suivante (vue dans le cours SQL) :

```sql
CREATE TABLE pokemons (
    id          INTEGER PRIMARY KEY,
    nom         TEXT NOT NULL,
    type_principal  TEXT NOT NULL,
    type_secondaire TEXT,
    pv          INTEGER,
    attaque     INTEGER,
    defense     INTEGER,
    vitesse     INTEGER
);
```

Données d'exemple :

```sql
INSERT INTO pokemons VALUES (1,  'Bulbizarre',  'Plante',    'Poison',    45, 49, 49, 45);
INSERT INTO pokemons VALUES (4,  'Salamèche',   'Feu',       NULL,        39, 52, 43, 65);
INSERT INTO pokemons VALUES (7,  'Carapuce',    'Eau',       NULL,        44, 48, 65, 43);
INSERT INTO pokemons VALUES (25, 'Pikachu',     'Électrik',  NULL,        35, 55, 40, 90);
INSERT INTO pokemons VALUES (150,'Mewtwo',      'Psy',       NULL,       106,110, 90,130);
```

### 2.3 Le serveur Flask minimal

```python
# api.py
from flask import Flask, jsonify, request, abort
import sqlite3

app = Flask(__name__)
DB = "pokedex.db"

def get_db():
    """Ouvre une connexion à la base de données."""
    conn = sqlite3.connect(DB)
    conn.row_factory = sqlite3.Row  # Résultats accessibles par nom de colonne
    return conn
```

### 2.4 Route GET — Lire tous les Pokémon

```python
@app.route("/api/pokemons", methods=["GET"])
def get_all_pokemons():
    conn = get_db()
    pokemons = conn.execute("SELECT * FROM pokemons").fetchall()
    conn.close()
    # On convertit chaque Row en dictionnaire
    return jsonify([dict(p) for p in pokemons])
```

Test dans le navigateur ou avec `curl` :

```bash
curl http://localhost:5000/api/pokemons
```

Réponse :
```json
[
  {"id": 1, "nom": "Bulbizarre", "type_principal": "Plante", ...},
  {"id": 4, "nom": "Salamèche", "type_principal": "Feu", ...},
  ...
]
```

### 2.5 Route GET — Lire un Pokémon par son ID

```python
@app.route("/api/pokemons/<int:pokemon_id>", methods=["GET"])
def get_pokemon(pokemon_id):
    conn = get_db()
    pokemon = conn.execute(
        "SELECT * FROM pokemons WHERE id = ?", (pokemon_id,)
    ).fetchone()
    conn.close()

    if pokemon is None:
        abort(404)  # Envoie une erreur 404 si non trouvé

    return jsonify(dict(pokemon))
```

```bash
curl http://localhost:5000/api/pokemons/25
# → {"id": 25, "nom": "Pikachu", ...}

curl http://localhost:5000/api/pokemons/999
# → 404 Not Found
```

### 2.6 Route GET — Filtrer par type

```python
@app.route("/api/pokemons", methods=["GET"])
def get_all_pokemons():
    conn = get_db()
    type_filtre = request.args.get("type")  # ?type=Feu

    if type_filtre:
        pokemons = conn.execute(
            "SELECT * FROM pokemons WHERE type_principal = ?", (type_filtre,)
        ).fetchall()
    else:
        pokemons = conn.execute("SELECT * FROM pokemons").fetchall()

    conn.close()
    return jsonify([dict(p) for p in pokemons])
```

```bash
curl "http://localhost:5000/api/pokemons?type=Feu"
# → uniquement les Pokémon de type Feu
```

### 2.7 Route POST — Créer un Pokémon

```python
@app.route("/api/pokemons", methods=["POST"])
def create_pokemon():
    data = request.get_json()

    # Vérification des champs obligatoires
    if not data or "nom" not in data or "type_principal" not in data:
        abort(400)

    conn = get_db()
    conn.execute(
        """INSERT INTO pokemons (nom, type_principal, type_secondaire, pv, attaque, defense, vitesse)
           VALUES (?, ?, ?, ?, ?, ?, ?)""",
        (data["nom"], data["type_principal"], data.get("type_secondaire"),
         data.get("pv", 50), data.get("attaque", 50),
         data.get("defense", 50), data.get("vitesse", 50))
    )
    conn.commit()
    conn.close()
    return jsonify({"message": "Pokémon créé !"}), 201
```

```bash
curl -X POST http://localhost:5000/api/pokemons \
     -H "Content-Type: application/json" \
     -d '{"nom": "Évoli", "type_principal": "Normal", "pv": 55}'
# → {"message": "Pokémon créé !"} avec code 201
```

### 2.8 Route DELETE — Supprimer un Pokémon

```python
@app.route("/api/pokemons/<int:pokemon_id>", methods=["DELETE"])
def delete_pokemon(pokemon_id):
    conn = get_db()
    result = conn.execute(
        "DELETE FROM pokemons WHERE id = ?", (pokemon_id,)
    )
    conn.commit()
    conn.close()

    if result.rowcount == 0:
        abort(404)

    return jsonify({"message": f"Pokémon {pokemon_id} supprimé."})
```

### 2.9 Lancer le serveur

```python
if __name__ == "__main__":
    app.run(debug=True)  # debug=True → rechargement automatique
```

```bash
python api.py
# Serveur disponible sur http://127.0.0.1:5000
```

---

## 3. Côté client — Interroger l'API en JavaScript

### 3.1 La fonction `fetch`

JavaScript permet d'appeler une API depuis le navigateur avec `fetch`. C'est une fonction **asynchrone** : elle ne bloque pas la page pendant l'attente.

```javascript
// Syntaxe de base
fetch(url)
  .then(response => response.json())   // Convertit la réponse en JSON
  .then(data => {
      console.log(data);               // Utilise les données
  })
  .catch(error => {
      console.error("Erreur :", error);
  });
```

### 3.2 Afficher tous les Pokémon

```html
<!DOCTYPE html>
<html lang="fr">
<head>
    <meta charset="UTF-8">
    <title>Pokédex</title>
    <style>
        body { font-family: sans-serif; max-width: 800px; margin: 40px auto; }
        .carte {
            border: 2px solid #e0e0e0;
            border-radius: 8px;
            padding: 12px;
            margin: 8px;
            display: inline-block;
            width: 180px;
            text-align: center;
        }
        .type { border-radius: 4px; padding: 2px 8px; color: white; font-size: 0.85em; }
        .Feu      { background: #F08030; }
        .Eau      { background: #6890F0; }
        .Plante   { background: #78C850; }
        .Électrik { background: #F8D030; color: #333; }
        .Psy      { background: #F85888; }
        .Normal   { background: #A8A878; }
    </style>
</head>
<body>
    <h1>Mon Pokédex</h1>
    <div id="pokedex"></div>

    <script>
        function afficherPokemons(pokemons) {
            const div = document.getElementById("pokedex");
            div.innerHTML = "";

            pokemons.forEach(p => {
                const carte = document.createElement("div");
                carte.className = "carte";
                carte.innerHTML = `
                    <strong>#${p.id} ${p.nom}</strong><br>
                    <span class="type ${p.type_principal}">${p.type_principal}</span>
                    <p>PV : ${p.pv} | ATK : ${p.attaque}</p>
                `;
                div.appendChild(carte);
            });
        }

        // Appel à l'API
        fetch("/api/pokemons")
            .then(response => response.json())
            .then(data => afficherPokemons(data))
            .catch(err => console.error("Impossible de charger les Pokémon :", err));
    </script>
</body>
</html>
```

### 3.3 Filtrer par type avec un formulaire

```html
<label for="type">Filtrer par type :</label>
<select id="type" onchange="filtrer()">
    <option value="">-- Tous --</option>
    <option value="Feu">Feu</option>
    <option value="Eau">Eau</option>
    <option value="Plante">Plante</option>
    <option value="Électrik">Électrik</option>
</select>

<div id="pokedex"></div>

<script>
    function filtrer() {
        const type = document.getElementById("type").value;
        const url = type ? `/api/pokemons?type=${type}` : "/api/pokemons";

        fetch(url)
            .then(response => response.json())
            .then(data => afficherPokemons(data));
    }

    // Chargement initial
    filtrer();
</script>
```

### 3.4 Afficher un Pokémon au clic

```javascript
function afficherDetail(id) {
    fetch(`/api/pokemons/${id}`)
        .then(response => {
            if (!response.ok) {
                throw new Error(`Erreur ${response.status}`);
            }
            return response.json();
        })
        .then(p => {
            document.getElementById("detail").innerHTML = `
                <h2>${p.nom} (#${p.id})</h2>
                <ul>
                    <li>Type : ${p.type_principal}</li>
                    <li>PV : ${p.pv}</li>
                    <li>Attaque : ${p.attaque}</li>
                    <li>Défense : ${p.defense}</li>
                    <li>Vitesse : ${p.vitesse}</li>
                </ul>
            `;
        })
        .catch(err => alert(err.message));
}
```

### 3.5 Ajouter un Pokémon avec POST

```html
<h2>Ajouter un Pokémon</h2>
<input id="nom"  type="text"   placeholder="Nom">
<input id="type" type="text"   placeholder="Type principal">
<input id="pv"   type="number" placeholder="PV">
<button onclick="ajouterPokemon()">Ajouter</button>

<script>
    function ajouterPokemon() {
        const pokemon = {
            nom:            document.getElementById("nom").value,
            type_principal: document.getElementById("type").value,
            pv:             parseInt(document.getElementById("pv").value)
        };

        fetch("/api/pokemons", {
            method: "POST",
            headers: { "Content-Type": "application/json" },
            body: JSON.stringify(pokemon)   // Convertit l'objet JS en JSON
        })
        .then(response => response.json())
        .then(data => {
            alert(data.message);
            filtrer();  // Recharge la liste
        })
        .catch(err => console.error(err));
    }
</script>
```

### 3.6 Supprimer un Pokémon avec DELETE

```javascript
function supprimerPokemon(id) {
    if (!confirm(`Supprimer le Pokémon #${id} ?`)) return;

    fetch(`/api/pokemons/${id}`, { method: "DELETE" })
        .then(response => {
            if (!response.ok) throw new Error("Suppression impossible");
            return response.json();
        })
        .then(data => {
            alert(data.message);
            filtrer();
        })
        .catch(err => alert(err.message));
}
```

---

## 4. Assembler le tout — Application complète

Voici la structure d'un projet complet :

```
pokedex/
├── api.py           ← Serveur Flask (API REST)
├── pokedex.db       ← Base SQLite
└── static/
    └── index.html   ← Interface web (HTML + JS)
```

Flask sert automatiquement les fichiers du dossier `static/`. On ajoute une route pour la page d'accueil :

```python
from flask import send_from_directory

@app.route("/")
def index():
    return send_from_directory("static", "index.html")
```

**Résumé des routes de l'API :**

| Méthode  | URL                      | Action                        |
|----------|--------------------------|-------------------------------|
| `GET`    | `/api/pokemons`          | Liste tous les Pokémon        |
| `GET`    | `/api/pokemons?type=Feu` | Filtre par type               |
| `GET`    | `/api/pokemons/25`       | Détail d'un Pokémon           |
| `POST`   | `/api/pokemons`          | Crée un Pokémon               |
| `PUT`    | `/api/pokemons/25`       | Modifie un Pokémon            |
| `DELETE` | `/api/pokemons/25`       | Supprime un Pokémon           |

---

## 5. Résumé — Le cycle complet d'une requête

```
1. L'utilisateur clique sur "Afficher Pikachu"
          ↓
2. JavaScript appelle fetch("/api/pokemons/25")
          ↓
3. Le navigateur envoie : GET /api/pokemons/25 HTTP/1.1
          ↓
4. Flask reçoit la requête, exécute get_pokemon(25)
          ↓
5. Flask interroge SQLite : SELECT * FROM pokemons WHERE id = 25
          ↓
6. SQLite retourne la ligne → Flask la convertit en JSON
          ↓
7. Flask répond : HTTP 200 + {"id":25, "nom":"Pikachu", ...}
          ↓
8. JavaScript reçoit le JSON, met à jour le DOM
          ↓
9. La carte Pikachu apparaît dans la page
```

---

## 6. Exercices

### Exercice 1 — Tester l'API
Lance le serveur Flask et teste les routes suivantes dans le navigateur ou avec `curl` :
- Afficher tous les Pokémon
- Afficher uniquement Pikachu (id=25)
- Afficher les Pokémon de type Eau
- Essayer d'afficher un id inexistant (ex: 999) → quel code d'erreur obtient-on ?

### Exercice 2 — Nouvelle route
Ajoute une route `GET /api/pokemons/top/vitesse` qui retourne les **3 Pokémon les plus rapides**.

```python
# Indice : ORDER BY vitesse DESC LIMIT 3
```

### Exercice 3 — Statistiques
Ajoute une route `GET /api/stats` qui retourne :
```json
{
  "total": 5,
  "pv_moyen": 55.8,
  "type_le_plus_commun": "Feu"
}
```

### Exercice 4 — Interface complète
Améliore la page HTML pour :
1. Afficher un bouton "Supprimer" sur chaque carte
2. Ajouter un formulaire pour créer un nouveau Pokémon
3. Afficher un message d'erreur si le nom est vide

### Exercice 5 — Route PUT
Implémente la route `PUT /api/pokemons/<id>` pour modifier les statistiques d'un Pokémon existant. Que se passe-t-il si on essaie de modifier un id inexistant ?

---

## 7. Pour aller plus loin

- **CORS** : quand le client et le serveur sont sur des domaines différents, le navigateur bloque les requêtes. Flask-CORS résout ce problème.
- **Authentification** : les vraies API utilisent des **tokens JWT** pour sécuriser les routes (ex: seul un admin peut supprimer un Pokémon).
- **API publiques** : la vraie PokéAPI (`https://pokeapi.co`) est une API REST gratuite que tu peux interroger directement depuis ton navigateur ou Python !
- **async/await** : une syntaxe moderne pour écrire `fetch` de façon plus lisible :

```javascript
async function chargerPokemon(id) {
    const response = await fetch(`/api/pokemons/${id}`);
    const pokemon = await response.json();
    console.log(pokemon.nom);
}
```
