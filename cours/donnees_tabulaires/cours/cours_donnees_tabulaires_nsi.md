# Données tabulaires : CSV, Python et Pandas

> **Niveau :** Seconde → Terminale NSI  
> **Prérequis :** bases Python (variables, boucles, fonctions), notion de fichier  
> **Ce cours prépare à :** le cours sur les bases de données et SQL

---

## 1. Qu'est-ce qu'une donnée tabulaire ?

Nous produisons et consommons des données tabulaires en permanence : un carnet de notes, un tableau de bord sportif, une liste de contacts. Une **donnée tabulaire** est une collection d'informations organisée en **lignes** (enregistrements) et **colonnes** (attributs).

```
| Nom     | Prénom | Âge | Ville     |
|---------|--------|-----|-----------|
| Dupont  | Alice  |  17 | Lyon      |
| Martin  | Bob    |  18 | Bordeaux  |
| Leroy   | Clara  |  17 | Lyon      |
```

Trois termes importants à retenir :

- **Enregistrement** (ou ligne) : toutes les informations concernant *un* individu
- **Attribut** (ou colonne) : *une* caractéristique partagée par tous les individus
- **Valeur** : la donnée à l'intersection d'une ligne et d'une colonne

---

## 2. Le format CSV

### 2.1 Principe

Le format **CSV** (*Comma-Separated Values*) est la façon la plus simple de stocker une table dans un fichier texte. Chaque ligne du fichier correspond à un enregistrement ; les valeurs sont séparées par un délimiteur (virgule, point-virgule ou tabulation).

```
Nom,Prénom,Âge,Ville
Dupont,Alice,17,Lyon
Martin,Bob,18,Bordeaux
Leroy,Clara,17,Lyon
```

> La **première ligne** contient généralement les noms des colonnes (l'**en-tête**).

### 2.2 Variantes courantes

| Délimiteur | Usage typique |
|------------|---------------|
| `,`        | Standard international (anglophone) |
| `;`        | Excel français (la virgule sert de séparateur décimal) |
| `\t`       | Fichiers TSV, données scientifiques |

### 2.3 Cas particuliers à connaître

Si une valeur contient le délimiteur, on l'entoure de guillemets :

```
Nom,Commentaire
Dupont,"Habite à Lyon, France"
```

### 2.4 Avantages et limites

| ✅ Avantages | ⚠️ Limites |
|---|---|
| Lisible par n'importe quel éditeur texte | Pas de types de données (tout est texte) |
| Universel, interopérable | Pas de formules, pas de mise en forme |
| Léger | Ambiguïté sur le délimiteur |

### 2.5 Lien avec Excel

Un fichier Excel (`.xlsx`) est bien plus riche qu'un CSV : il contient plusieurs feuilles, des formules, des graphiques, des mises en forme. Mais pour **échanger des données brutes** entre applications (Python, R, bases de données…), on exporte toujours en CSV : c'est le *plus petit dénominateur commun* de l'échange de données.

---

## 3. Représenter une table en Python

Avant d'utiliser une bibliothèque, il faut savoir représenter une table avec les structures Python de base. Deux approches coexistent.

### 3.1 Liste de tuples

Un **tuple** est une séquence **immuable** d'éléments :

```python
# Un enregistrement = un tuple
alice = ("Dupont", "Alice", 17, "Lyon")
bob   = ("Martin", "Bob",  18, "Bordeaux")
clara = ("Leroy",  "Clara", 17, "Lyon")

# La table = une liste de tuples
table = [alice, bob, clara]

# Accès par indice
print(table[0][2])   # 17 (âge d'Alice)
```

**Avantage :** compact, immuable (protection contre modification accidentelle).  
**Inconvénient :** on accède aux champs par position (indice), ce qui est peu lisible.

### 3.2 Liste de dictionnaires

Un **dictionnaire** associe des clés nommées à des valeurs :

```python
table = [
    {"nom": "Dupont", "prénom": "Alice", "âge": 17, "ville": "Lyon"},
    {"nom": "Martin", "prénom": "Bob",   "âge": 18, "ville": "Bordeaux"},
    {"nom": "Leroy",  "prénom": "Clara", "âge": 17, "ville": "Lyon"},
]

# Accès par nom de colonne
print(table[0]["âge"])   # 17
```

**Avantage :** accès par nom → code lisible et moins sujet aux erreurs.  
**Inconvénient :** plus verbeux, légèrement moins efficace en mémoire.

> En NSI, la représentation **liste de dictionnaires** est celle que vous utiliserez le plus souvent.

### 3.3 Comparaison tuple / liste / dictionnaire

| Structure | Ordonné ? | Modifiable ? | Accès par | Usage typique |
|-----------|-----------|--------------|-----------|---------------|
| `tuple`   | Oui       | **Non**      | Indice    | Enregistrement figé, retour de fonction |
| `list`    | Oui       | Oui          | Indice    | Séquence de même type |
| `dict`    | Oui (3.7+)| Oui          | Clé nommée| Enregistrement avec champs nommés |

---

## 4. Tuples vs Structures : une distinction importante

### 4.1 Qu'est-ce qu'une structure ?

En C ou C++, une **structure** (`struct`) regroupe des champs *hétérogènes* sous un même nom, avec des noms de champs :

```c
struct Eleve {
    char nom[50];
    int  age;
    float moyenne;
};
```

En Python, le dictionnaire joue ce rôle, mais Python propose aussi des alternatives plus proches d'une vraie structure.

### 4.2 `namedtuple` : le tuple avec des noms

```python
from collections import namedtuple

Eleve = namedtuple("Eleve", ["nom", "prénom", "âge", "ville"])

alice = Eleve("Dupont", "Alice", 17, "Lyon")

print(alice.âge)    # 17  ← accès par nom
print(alice[2])     # 17  ← accès par indice (toujours possible)
print(alice)        # Eleve(nom='Dupont', prénom='Alice', âge=17, ville='Lyon')
```

Le `namedtuple` combine le **meilleur des deux mondes** : l'immuabilité du tuple + la lisibilité du dictionnaire. Il est particulièrement adapté pour représenter des enregistrements qu'on ne modifie pas.

### 4.3 `dataclass` (Python 3.7+) : la vraie structure moderne

```python
from dataclasses import dataclass

@dataclass
class Eleve:
    nom: str
    prénom: str
    âge: int
    ville: str

alice = Eleve("Dupont", "Alice", 17, "Lyon")
alice.âge = 18      # modifiable (contrairement au tuple)
print(alice)        # Eleve(nom='Dupont', prénom='Alice', âge=18, ville='Lyon')
```

### 4.4 Tableau récapitulatif

| | `tuple` | `list of dict` | `namedtuple` | `dataclass` |
|---|---|---|---|---|
| Champs nommés | ❌ | ✅ | ✅ | ✅ |
| Modifiable | ❌ | ✅ | ❌ | ✅ |
| Typage explicite | ❌ | ❌ | ❌ | ✅ |
| Mémoire | ⭐⭐⭐ | ⭐ | ⭐⭐⭐ | ⭐⭐ |
| Usage NSI courant | 🔵 Seconde | 🔵 Première | 🔵 Terminale | (hors programme) |

---

## 5. Manipuler une table en Python pur

Avant Pandas, il faut savoir faire ces opérations fondamentales à la main. Ce sont exactement les mêmes opérations que SQL !

### 5.1 Lire un fichier CSV

```python
import csv

def lire_csv(chemin):
    """Retourne une liste de dictionnaires."""
    table = []
    with open(chemin, newline="", encoding="utf-8") as f:
        lecteur = csv.DictReader(f)
        for ligne in lecteur:
            table.append(dict(ligne))
    return table

eleves = lire_csv("eleves.csv")
```

> `csv.DictReader` utilise automatiquement la première ligne comme noms de colonnes.

⚠️ **Attention aux types** : tout est lu comme `str`. Il faut convertir explicitement :

```python
for e in eleves:
    e["âge"] = int(e["âge"])
```

### 5.2 Sélection (projection de colonnes)

```python
# Garder seulement nom et ville
def selectionner(table, colonnes):
    return [{col: ligne[col] for col in colonnes} for ligne in table]

noms_villes = selectionner(eleves, ["nom", "ville"])
```

### 5.3 Filtrage (sélection de lignes)

```python
# Garder les élèves de Lyon
def filtrer(table, condition):
    return [ligne for ligne in table if condition(ligne)]

lyonnais = filtrer(eleves, lambda e: e["ville"] == "Lyon")
```

### 5.4 Tri

```python
# Trier par âge croissant
tries = sorted(eleves, key=lambda e: e["âge"])

# Trier par ville, puis par nom
tries2 = sorted(eleves, key=lambda e: (e["ville"], e["nom"]))
```

### 5.5 Agrégation

```python
# Moyenne d'âge
ages = [e["âge"] for e in eleves]
moyenne = sum(ages) / len(ages)

# Compter par ville
from collections import Counter
par_ville = Counter(e["ville"] for e in eleves)
# Counter({'Lyon': 2, 'Bordeaux': 1})
```

### 5.6 Jointure (relier deux tables)

Supposons une deuxième table avec les codes postaux des villes :

```python
villes = [
    {"ville": "Lyon",     "code": "69000"},
    {"ville": "Bordeaux", "code": "33000"},
]

def jointure(table1, table2, cle):
    """Jointure sur une clé commune."""
    index = {ligne[cle]: ligne for ligne in table2}
    resultat = []
    for ligne in table1:
        if ligne[cle] in index:
            fusion = {**ligne, **index[ligne[cle]]}
            resultat.append(fusion)
    return resultat

enrichis = jointure(eleves, villes, "ville")
```

---

## 6. Pandas : la bibliothèque de référence

### 6.1 Pourquoi Pandas ?

Faire les opérations précédentes à la main est formateur, mais fastidieux sur de vraies données (milliers de lignes, dizaines de colonnes). **Pandas** est une bibliothèque Python qui fournit une structure de données appelée `DataFrame` — essentiellement une table — et des opérations optimisées dessus.

> Pandas fait en une ligne ce qu'on vient de coder en 10 lignes. Et il le fait 100× plus vite.

### 6.2 Installation

```bash
pip install pandas
```

### 6.3 Le DataFrame

```python
import pandas as pd

# Créer depuis une liste de dictionnaires
data = [
    {"nom": "Dupont", "prénom": "Alice", "âge": 17, "ville": "Lyon"},
    {"nom": "Martin", "prénom": "Bob",   "âge": 18, "ville": "Bordeaux"},
    {"nom": "Leroy",  "prénom": "Clara", "âge": 17, "ville": "Lyon"},
]
df = pd.DataFrame(data)
print(df)
```

```
      nom prénom  âge      ville
0  Dupont  Alice   17       Lyon
1  Martin    Bob   18   Bordeaux
2   Leroy  Clara   17       Lyon
```

Le **DataFrame** a :
- des **colonnes** nommées (les attributs)
- un **index** (les numéros de ligne, à gauche)
- des **types** automatiquement inférés

### 6.4 Lire / écrire un CSV

```python
# Lire
df = pd.read_csv("eleves.csv")

# Écrire (sans l'index dans le fichier)
df.to_csv("eleves_modifies.csv", index=False)
```

Pandas gère automatiquement l'encodage, les guillemets et les types numériques.

### 6.5 Explorer un DataFrame

```python
df.shape          # (3, 4)  → 3 lignes, 4 colonnes
df.dtypes         # types de chaque colonne
df.head(2)        # 2 premières lignes
df.tail(2)        # 2 dernières lignes
df.describe()     # statistiques descriptives (min, max, moyenne…)
df.columns        # noms des colonnes
df.info()         # résumé complet
```

### 6.6 Sélection de colonnes

```python
# Une colonne → Series (vecteur)
df["nom"]
df.nom           # syntaxe alternative

# Plusieurs colonnes → DataFrame
df[["nom", "ville"]]
```

### 6.7 Filtrage de lignes

```python
# Élèves de Lyon
df[df["ville"] == "Lyon"]

# Élèves de 17 ans habitant Lyon
df[(df["âge"] == 17) & (df["ville"] == "Lyon")]

# Utiliser query() (syntaxe plus lisible)
df.query("âge == 17 and ville == 'Lyon'")
```

### 6.8 Tri

```python
# Tri croissant par âge
df.sort_values("âge")

# Tri décroissant par âge, puis croissant par nom
df.sort_values(["âge", "nom"], ascending=[False, True])
```

### 6.9 Agrégation

```python
# Statistiques globales
df["âge"].mean()    # moyenne
df["âge"].max()     # maximum
df["âge"].min()     # minimum

# Grouper par ville
df.groupby("ville")["âge"].mean()
# ville
# Bordeaux    18.0
# Lyon        17.0

# Compter les élèves par ville
df.groupby("ville").size()
```

### 6.10 Ajouter / modifier des colonnes

```python
# Nouvelle colonne calculée
df["majeur"] = df["âge"] >= 18

# Modifier une colonne
df["nom"] = df["nom"].str.upper()

# Supprimer une colonne
df = df.drop(columns=["majeur"])
```

### 6.11 Jointure (merge)

```python
villes_df = pd.DataFrame([
    {"ville": "Lyon",     "code": "69000"},
    {"ville": "Bordeaux", "code": "33000"},
])

# Jointure sur la colonne "ville"
df_enrichi = df.merge(villes_df, on="ville")
```

C'est exactement un `JOIN` SQL.

### 6.12 Valeurs manquantes

Les données réelles sont rarement parfaites. Pandas représente les valeurs manquantes par `NaN` (*Not a Number*).

```python
df.isnull().sum()          # compter les NaN par colonne
df.dropna()                # supprimer les lignes avec au moins un NaN
df.fillna({"âge": 17})    # remplacer les NaN de "âge" par 17
```

---

## 7. Pandas et SQL : deux langages, une même logique

Avant d'attaquer le cours SQL, voici comment les concepts se correspondent :

| Opération | Python pur | Pandas | SQL |
|---|---|---|---|
| Lire les données | `csv.DictReader` | `pd.read_csv()` | `SELECT * FROM table` |
| Sélection de colonnes | compréhension dict | `df[["col1", "col2"]]` | `SELECT col1, col2` |
| Filtrage | `if condition` | `df[df["col"] == val]` | `WHERE col = val` |
| Tri | `sorted()` | `df.sort_values()` | `ORDER BY` |
| Comptage / agrégat | `Counter`, `sum()` | `df.groupby().agg()` | `GROUP BY` + `COUNT`, `SUM`… |
| Jointure | boucle imbriquée | `df.merge()` | `JOIN … ON` |
| Valeurs manquantes | test `None` | `df.dropna()` | `IS NULL` |

> **Retenir :** Pandas et SQL répondent aux mêmes questions sur des données tabulaires. Pandas travaille sur des fichiers en mémoire (CSV, Excel) ; SQL travaille sur des bases de données persistantes côté serveur.

---

## 8. Exercices progressifs

### Niveau Seconde — Manipulation CSV en Python pur

**Exercice 1.** Télécharger le fichier `pokemon.csv` (disponible sur Kaggle). Écrire une fonction qui retourne la liste des noms de tous les Pokémon de type `"Fire"`.

**Exercice 2.** Écrire une fonction `moyenne_stat(table, type_pokemon, stat)` qui calcule la moyenne d'une statistique (ex. `"HP"`) pour un type donné.

### Niveau Première — Pandas

**Exercice 3.** Reprendre les exercices 1 et 2 avec Pandas. Comparer la longueur du code.

**Exercice 4.** Avec `pokemon.csv`, afficher les 5 Pokémon ayant la plus haute valeur de `"Attack"`. Ajouter une colonne `"ratio"` = `Attack / Defense`.

**Exercice 5.** Grouper les Pokémon par génération (`"Generation"`) et calculer la moyenne de toutes les statistiques numériques pour chaque génération.

### Niveau Terminale — Jointure et données complexes

**Exercice 6.** À partir de deux fichiers CSV (`commandes.csv` et `produits.csv`), effectuer une jointure pour obtenir le chiffre d'affaires total par catégorie de produit.

**Exercice 7.** Nettoyer un fichier CSV contenant des valeurs manquantes et des doublons. Justifier chaque choix de traitement (`dropna` vs `fillna`).

---

## 9. Points clés à retenir

1. Le **CSV** est le format universel d'échange de données tabulaires ; tout le reste (Excel, SQL, Pandas) peut en importer et en exporter.

2. En Python pur, une table est une **liste de dictionnaires** (accès par nom de colonne) ; les tuples conviennent pour des enregistrements qu'on ne modifie pas.

3. **Tuple ≠ structure** : un tuple ordonne des valeurs par position ; une structure (`namedtuple`, `dataclass`) les nomme. Le nom rend le code lisible et moins fragile.

4. **Pandas** automatise les opérations fondamentales sur les tables (filtrage, tri, agrégation, jointure) avec une syntaxe concise et des performances optimisées.

5. Les opérations Pandas ont un **équivalent SQL direct** : apprendre Pandas prépare naturellement à SQL.

---

*Ce cours fait partie de la séquence : Données tabulaires (ce cours) → Bases de données relationnelles → SQL*
