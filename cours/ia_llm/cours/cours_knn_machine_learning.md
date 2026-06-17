# Apprentissage automatique et algorithme des k plus proches voisins

> **Niveau :** Terminale NSI  
> **Thème :** Algorithmique — Apprentissage automatique  
> **Prérequis :** Listes Python, fonctions, distances, tableaux de données (CSV/pandas)

---

## Sommaire

1. [Introduction au Machine Learning](#1-introduction-au-machine-learning)
2. [Vocabulaire et concepts fondamentaux](#2-vocabulaire-et-concepts-fondamentaux)
3. [L'algorithme des k plus proches voisins (k-NN)](#3-lalgorithme-des-k-plus-proches-voisins-k-nn)
4. [Calcul de distance](#4-calcul-de-distance)
5. [Implémentation en Python](#5-implémentation-en-python)
6. [Choisir la valeur de k](#6-choisir-la-valeur-de-k)
7. [Évaluation d'un classifieur](#7-évaluation-dun-classifieur)
8. [Aller plus loin avec scikit-learn](#8-aller-plus-loin-avec-scikit-learn)
9. [Biais et limites](#9-biais-et-limites)
10. [Exercices](#10-exercices)

---

## 1. Introduction au Machine Learning

### 1.1 Qu'est-ce que l'apprentissage automatique ?

L'**apprentissage automatique** (ou *machine learning*, abrégé ML) est un sous-domaine de l'intelligence artificielle. L'idée centrale est simple :

> **Au lieu de programmer explicitement des règles, on donne des exemples à la machine pour qu'elle apprenne d'elle-même.**

#### Approche classique vs Machine Learning

| Approche classique | Machine Learning |
|---|---|
| Humain → Règles + Données → Résultats | Humain → Données + Résultats → Règles |
| Ex : `if température > 38 → fièvre` | Ex : on donne 10 000 dossiers médicaux, la machine trouve les patterns |

#### Exemples du quotidien

- **Filtre anti-spam** : la messagerie apprend à distinguer spams et mails légitimes
- **Recommandation** : Netflix prédit les films qui vous plairont
- **Reconnaissance faciale** : déverrouillage du téléphone
- **Traduction automatique** : Google Translate
- **Médecine** : détection de tumeurs sur des radios

### 1.2 Les trois grandes familles de ML

```
Machine Learning
│
├── Apprentissage supervisé  ← On s'intéresse à ça aujourd'hui
│   (on connaît les réponses attendues)
│   Exemples : classification, régression
│
├── Apprentissage non supervisé
│   (on ne connaît pas les réponses)
│   Exemples : clustering, réduction de dimension
│
└── Apprentissage par renforcement
    (un agent apprend par essai/erreur)
    Exemples : jeux, robots
```

### 1.3 Classification vs Régression

En **apprentissage supervisé**, on distingue deux types de problèmes :

- **Classification** : prédire une **catégorie** (classe discrète)
  - Est-ce un spam ou non ? → `{spam, not-spam}`
  - Quelle espèce de fleur ? → `{setosa, versicolor, virginica}`
  - Ce mail est-il dangereux ? → `{safe, phishing}`

- **Régression** : prédire une **valeur numérique** (continue)
  - Quel sera le prix de cette maison ?
  - Quelle température demain ?

> L'algorithme **k-NN** peut faire les deux, mais nous nous concentrerons sur la **classification**.

---

## 2. Vocabulaire et concepts fondamentaux

### 2.1 Dataset (jeu de données)

Un **dataset** est un tableau de données organisé en :
- **lignes** : les **individus** (aussi appelés exemples, instances, observations)
- **colonnes** : les **attributs** ou **caractéristiques** (*features*)
- une colonne spéciale : la **classe** ou **étiquette** (*label*)

#### Exemple : classification de fruits

| Poids (g) | Couleur (codée) | Diamètre (cm) | **Fruit** |
|---|---|---|---|
| 182 | rouge=0 | 8.0 | pomme |
| 176 | rouge=0 | 7.5 | pomme |
| 132 | jaune=1 | 6.0 | citron |
| 128 | jaune=1 | 5.8 | citron |
| 105 | vert=2  | 5.5 | citron |
| 195 | orange=3| 8.5 | orange |

```python
# Représentation en Python
dataset = [
    # [poids, couleur, diametre, classe]
    [182, 0, 8.0, "pomme"],
    [176, 0, 7.5, "pomme"],
    [132, 1, 6.0, "citron"],
    [128, 1, 5.8, "citron"],
    [105, 2, 5.5, "citron"],
    [195, 3, 8.5, "orange"],
]
```

### 2.2 Entraînement et test

Pour savoir si un modèle est bon, on **divise** le dataset en deux parties :

```
Dataset complet (100%)
│
├── Données d'entraînement (train set) — généralement 80%
│   → Le modèle apprend à partir de ces données
│
└── Données de test (test set) — généralement 20%
    → On évalue le modèle sur des données qu'il n'a jamais vues
```

> ⚠️ **Règle fondamentale** : les données de test ne doivent **jamais** servir à l'entraînement ! Sinon on "triche" et on ne sait pas si le modèle sait vraiment généraliser.

```python
import random

def diviser_dataset(dataset, proportion_train=0.8):
    """Divise aléatoirement un dataset en train et test."""
    data = dataset[:]
    random.shuffle(data)
    n_train = int(len(data) * proportion_train)
    train = data[:n_train]
    test  = data[n_train:]
    return train, test

# Exemple
data = list(range(10))  # [0, 1, 2, ..., 9]
train, test = diviser_dataset(data)
print("Train :", train)  # ex: [3, 7, 1, 0, 5, 2, 9, 6]
print("Test  :", test)   # ex: [4, 8]
```

---

## 3. L'algorithme des k plus proches voisins (k-NN)

### 3.1 Idée intuitive

> **Dis-moi qui sont tes voisins, je te dirai qui tu es.**

L'algorithme des **k plus proches voisins** (k Nearest Neighbors, k-NN) repose sur une idée simple :

- On dispose d'un ensemble de données **étiquetées** (dont on connaît la classe).
- Pour classer un **nouvel élément inconnu**, on cherche les **k exemples les plus proches** dans les données d'entraînement.
- On attribue au nouvel élément la **classe majoritaire** parmi ces k voisins.

### 3.2 Illustration géométrique

Imaginons des données avec **deux attributs** (x, y) et **deux classes** (● rouge, ■ bleu) :

```
y
│
5 │   ●   ●
4 │     ■   ■
3 │   ●   ?   ■
2 │       ■
1 │   ●
  └─────────────── x
    1 2 3 4 5
```

Pour le point `?` en position (3, 3), avec k=3 :
- On calcule la distance à tous les points connus
- Les 3 plus proches sont : ■(3,2), ■(4,4), ●(2,3) (hypothèse)
- Vote : 2 bleus vs 1 rouge → `?` est classifié **bleu** (■)

### 3.3 L'algorithme étape par étape

```
ALGORITHME k-NN (nouvelle_observation, k, données_entraînement)
    ENTRÉES : 
        - nouvelle_observation : les attributs du point à classer
        - k : nombre de voisins à considérer
        - données_entraînement : liste de [attributs, classe]
    
    ÉTAPE 1 : Calculer la distance entre nouvelle_observation
              et CHAQUE point des données d'entraînement
    
    ÉTAPE 2 : Trier les points par distance croissante
    
    ÉTAPE 3 : Garder les k points les plus proches (les k premiers)
    
    ÉTAPE 4 : Compter les votes → quelle classe est majoritaire ?
    
    RETOURNER : la classe majoritaire
```

---

## 4. Calcul de distance

### 4.1 Distance euclidienne

La **distance euclidienne** est la distance "à vol d'oiseau" entre deux points. C'est le théorème de Pythagore généralisé.

En **2D** (deux attributs x et y) :

$$d(A, B) = \sqrt{(x_B - x_A)^2 + (y_B - y_A)^2}$$

En **n dimensions** (n attributs) :

$$d(A, B) = \sqrt{\sum_{i=1}^{n} (b_i - a_i)^2}$$

```python
import math

def distance_euclidienne(point_a, point_b):
    """
    Calcule la distance euclidienne entre deux points.
    Les points sont des listes de coordonnées numériques.
    
    Exemple :
    >>> distance_euclidienne([1, 2], [4, 6])
    5.0
    """
    assert len(point_a) == len(point_b), "Les points doivent avoir la même dimension"
    somme = 0
    for a, b in zip(point_a, point_b):
        somme += (b - a) ** 2
    return math.sqrt(somme)

# Tests
print(distance_euclidienne([0, 0], [3, 4]))   # 5.0  (triangle 3-4-5)
print(distance_euclidienne([1, 2], [4, 6]))   # 5.0
print(distance_euclidienne([0, 0, 0], [1, 1, 1]))  # ~1.732
```

### 4.2 Pourquoi pas juste la somme des différences ?

```python
# Distance de Manhattan (L1)
def distance_manhattan(point_a, point_b):
    """Distance en suivant un quadrillage de rues (comme à Manhattan)."""
    return sum(abs(b - a) for a, b in zip(point_a, point_b))

# Comparaison
A = [0, 0]
B = [3, 4]
print(distance_euclidienne(A, B))  # 5.0
print(distance_manhattan(A, B))    # 7  (3 + 4)
```

> En NSI, on utilisera principalement la **distance euclidienne**.

### 4.3 Le problème de l'échelle (normalisation)

Imaginons un dataset de personnes avec :
- Taille en cm : entre 150 et 200 → plage de 50
- Salaire en euros : entre 1500 et 5000 → plage de 3500

```python
# Problème : le salaire "écrase" la taille dans le calcul de distance !
alice = [170, 2000]   # taille=170cm, salaire=2000€
bob   = [185, 2010]   # taille=185cm, salaire=2010€
carol = [171, 3500]   # taille=171cm, salaire=3500€

print(distance_euclidienne(alice, bob))    # sqrt(225 + 100) ≈ 18.0
print(distance_euclidienne(alice, carol))  # sqrt(1 + 2250000) ≈ 1500.0

# Alice est plus "proche" de Bob (même salaire), mais Carol a presque la même taille
# Le salaire domine complètement la distance !
```

**Solution : normaliser** les données pour que chaque attribut soit sur la même échelle.

```python
def normaliser(dataset):
    """
    Normalisation min-max : ramène chaque colonne dans [0, 1].
    """
    if not dataset:
        return dataset
    
    n_attributs = len(dataset[0])
    minimums = [min(row[i] for row in dataset) for i in range(n_attributs)]
    maximums = [max(row[i] for row in dataset) for i in range(n_attributs)]
    
    normalise = []
    for row in dataset:
        nouvelle_ligne = []
        for i in range(n_attributs):
            plage = maximums[i] - minimums[i]
            if plage == 0:
                val = 0
            else:
                val = (row[i] - minimums[i]) / plage
            nouvelle_ligne.append(val)
        normalise.append(nouvelle_ligne)
    
    return normalise

# Exemple
data = [[170, 2000], [185, 2010], [171, 3500]]
data_norm = normaliser(data)
print(data_norm)
# [[0.0, 0.0], [1.0, 0.0067], [0.067, 1.0]]
# Maintenant les deux attributs ont le même poids !
```

---

## 5. Implémentation en Python

### 5.1 Implémentation complète de k-NN

```python
import math
from collections import Counter

# ─────────────────────────────────────────────
# Fonctions utilitaires
# ─────────────────────────────────────────────

def distance_euclidienne(point_a, point_b):
    """Distance euclidienne entre deux vecteurs de même taille."""
    return math.sqrt(sum((b - a) ** 2 for a, b in zip(point_a, point_b)))


def knn_classer(nouvelle_obs, train, k):
    """
    Classifie nouvelle_obs en utilisant les k plus proches voisins.
    
    Paramètres :
        nouvelle_obs : list  — attributs du point à classer
        train        : list  — liste de (attributs, classe)
        k            : int   — nombre de voisins
    
    Retourne :
        str — la classe prédite
    """
    # Étape 1 : calculer toutes les distances
    distances = []
    for attributs, classe in train:
        d = distance_euclidienne(nouvelle_obs, attributs)
        distances.append((d, classe))
    
    # Étape 2 : trier par distance croissante
    distances.sort(key=lambda x: x[0])
    
    # Étape 3 : garder les k plus proches
    k_voisins = distances[:k]
    
    # Étape 4 : vote majoritaire
    classes_voisins = [classe for _, classe in k_voisins]
    compteur = Counter(classes_voisins)
    classe_predite = compteur.most_common(1)[0][0]
    
    return classe_predite
```

### 5.2 Exemple complet : classifier des fleurs (Iris)

Le **dataset Iris** est un classique du ML. Il contient 150 fleurs de 3 espèces différentes, décrites par 4 mesures.

```python
# Dataset Iris simplifié (10 exemples)
# Attributs : [longueur_sépale, largeur_sépale, longueur_pétale, largeur_pétale]
# Classes : setosa, versicolor, virginica

iris_train = [
    ([5.1, 3.5, 1.4, 0.2], "setosa"),
    ([4.9, 3.0, 1.4, 0.2], "setosa"),
    ([4.7, 3.2, 1.3, 0.2], "setosa"),
    ([5.0, 3.6, 1.4, 0.2], "setosa"),
    ([5.4, 3.9, 1.7, 0.4], "setosa"),
    ([7.0, 3.2, 4.7, 1.4], "versicolor"),
    ([6.4, 3.2, 4.5, 1.5], "versicolor"),
    ([6.9, 3.1, 4.9, 1.5], "versicolor"),
    ([5.5, 2.3, 4.0, 1.3], "versicolor"),
    ([6.5, 2.8, 4.6, 1.5], "versicolor"),
    ([6.3, 3.3, 6.0, 2.5], "virginica"),
    ([5.8, 2.7, 5.1, 1.9], "virginica"),
    ([7.1, 3.0, 5.9, 2.1], "virginica"),
    ([6.3, 2.9, 5.6, 1.8], "virginica"),
    ([6.5, 3.0, 5.8, 2.2], "virginica"),
]

# Nouvelles fleurs à classer
a_classer = [
    [5.0, 3.4, 1.5, 0.2],   # devrait être setosa
    [6.0, 2.9, 4.5, 1.5],   # devrait être versicolor
    [6.9, 3.1, 5.8, 2.3],   # devrait être virginica
]

for fleur in a_classer:
    prediction = knn_classer(fleur, iris_train, k=3)
    print(f"Fleur {fleur} → {prediction}")
```

**Sortie attendue :**
```
Fleur [5.0, 3.4, 1.5, 0.2] → setosa
Fleur [6.0, 2.9, 4.5, 1.5] → versicolor
Fleur [6.9, 3.1, 5.8, 2.3] → virginica
```

### 5.3 Visualiser les voisins (version détaillée)

```python
def knn_detail(nouvelle_obs, train, k):
    """Version détaillée qui montre les k voisins choisis."""
    distances = []
    for attributs, classe in train:
        d = distance_euclidienne(nouvelle_obs, attributs)
        distances.append((d, attributs, classe))
    
    distances.sort(key=lambda x: x[0])
    k_voisins = distances[:k]
    
    print(f"=== Classement de {nouvelle_obs} avec k={k} ===")
    print(f"{'Rang':<5} {'Distance':<12} {'Classe':<15} {'Attributs'}")
    print("-" * 55)
    for i, (d, attrs, classe) in enumerate(k_voisins, 1):
        print(f"{i:<5} {d:<12.4f} {classe:<15} {attrs}")
    
    classes = [c for _, _, c in k_voisins]
    compteur = Counter(classes)
    print(f"\nVotes : {dict(compteur)}")
    gagnant = compteur.most_common(1)[0][0]
    print(f"→ Prédiction : {gagnant}")
    return gagnant

# Utilisation
knn_detail([5.0, 3.4, 1.5, 0.2], iris_train, k=3)
```

**Sortie :**
```
=== Classement de [5.0, 3.4, 1.5, 0.2] avec k=3 ===
Rang  Distance     Classe          Attributs
-------------------------------------------------------
1     0.1732       setosa          [5.1, 3.5, 1.4, 0.2]
2     0.3317       setosa          [4.9, 3.0, 1.4, 0.2]
3     0.3742       setosa          [5.0, 3.6, 1.4, 0.2]

Votes : {'setosa': 3}
→ Prédiction : setosa
```

### 5.4 Exemple 2 : prédire si un email est un spam

```python
# Features : [nb_mots_suspects, nb_majuscules_pct, nb_liens, contient_argent]
# Classe : "spam" ou "ham" (non-spam)

emails_train = [
    ([15, 0.8, 5, 1], "spam"),
    ([12, 0.7, 3, 1], "spam"),
    ([18, 0.9, 7, 1], "spam"),
    ([10, 0.6, 4, 1], "spam"),
    ([20, 0.85, 8, 1], "spam"),
    ([2, 0.1, 1, 0],  "ham"),
    ([0, 0.05, 0, 0], "ham"),
    ([3, 0.15, 2, 0], "ham"),
    ([1, 0.08, 1, 0], "ham"),
    ([4, 0.2, 1, 0],  "ham"),
]

# Test
test_emails = [
    [16, 0.75, 6, 1],   # ressemble à un spam
    [1, 0.1, 0, 0],     # ressemble à un ham
    [5, 0.3, 2, 0],     # ambigu
]

for email in test_emails:
    pred = knn_classer(email, emails_train, k=3)
    print(f"Email {email} → {pred}")
```

---

## 6. Choisir la valeur de k

### 6.1 Impact de k

Le choix de k est crucial et influence fortement les prédictions.

```python
# Dataset jouet en 2D : points appartenant à 2 classes
# Classe A : autour de (1,1) et (2,2)
# Classe B : autour de (4,4) et (5,5)

train_2d = [
    ([1.0, 1.0], "A"), ([1.5, 1.2], "A"), ([2.0, 1.8], "A"),
    ([1.2, 2.1], "A"), ([0.8, 1.5], "A"),
    ([4.0, 4.0], "B"), ([4.5, 3.8], "B"), ([5.0, 4.5], "B"),
    ([3.8, 4.2], "B"), ([4.2, 5.0], "B"),
    # Point "intrus" de classe A au milieu des B
    ([4.1, 4.1], "A"),  # ← point aberrant !
]

# Nouveau point ambigu
nouveau = [3.8, 3.9]

print("Impact de k sur la prédiction :")
for k in [1, 3, 5, 7]:
    pred = knn_classer(nouveau, train_2d, k=k)
    print(f"  k={k} → {pred}")
```

**Sortie typique :**
```
Impact de k sur la prédiction :
  k=1 → A   ← trop sensible au point aberrant !
  k=3 → B   
  k=5 → B   
  k=7 → B   ← plus robuste
```

### 6.2 Règles pour choisir k

| k trop petit | k trop grand |
|---|---|
| Sensible aux données aberrantes | Trop "lisse", perd les détails |
| **Surapprentissage** (overfitting) | **Sous-apprentissage** (underfitting) |
| Frontières de décision très irrégulières | Frontières de décision trop lisses |

> **Bonnes pratiques :**
> - Utiliser un **k impair** pour éviter les égalités (surtout avec 2 classes)
> - Souvent, k entre **3 et 10** est un bon point de départ
> - Utiliser la **validation croisée** pour trouver le k optimal

```python
def trouver_meilleur_k(train, test, k_max=20):
    """Teste différentes valeurs de k et retourne celle avec la meilleure précision."""
    meilleur_k = 1
    meilleure_precision = 0
    
    for k in range(1, k_max + 1):
        # Évaluer sur le test set
        nb_correct = 0
        for attributs, vraie_classe in test:
            pred = knn_classer(attributs, train, k)
            if pred == vraie_classe:
                nb_correct += 1
        precision = nb_correct / len(test)
        
        print(f"k={k:2d} → précision = {precision:.2%}")
        
        if precision > meilleure_precision:
            meilleure_precision = precision
            meilleur_k = k
    
    print(f"\nMeilleur k : {meilleur_k} (précision : {meilleure_precision:.2%})")
    return meilleur_k
```

---

## 7. Évaluation d'un classifieur

### 7.1 La précision (accuracy)

La métrique la plus simple :

$$\text{précision} = \frac{\text{nombre de bonnes prédictions}}{\text{nombre total de prédictions}}$$

```python
def evaluer(train, test, k):
    """
    Évalue un classifieur k-NN sur le test set.
    
    Retourne la précision (entre 0.0 et 1.0).
    """
    nb_correct = 0
    for attributs, vraie_classe in test:
        pred = knn_classer(attributs, train, k)
        if pred == vraie_classe:
            nb_correct += 1
    
    return nb_correct / len(test)

# Exemple avec Iris
iris_test = [
    ([4.6, 3.1, 1.5, 0.2], "setosa"),
    ([6.7, 3.1, 4.4, 1.4], "versicolor"),
    ([6.0, 3.0, 4.8, 1.8], "virginica"),
    ([5.8, 4.0, 1.2, 0.2], "setosa"),
    ([5.6, 2.5, 3.9, 1.1], "versicolor"),
]

precision = evaluer(iris_train, iris_test, k=3)
print(f"Précision : {precision:.2%}")  # ex: 100.00%
```

### 7.2 La matrice de confusion

Pour aller plus loin, la **matrice de confusion** montre en détail les erreurs commises.

```python
def matrice_confusion(train, test, k, classes):
    """
    Construit et affiche la matrice de confusion.
    
    Lignes = vraie classe
    Colonnes = classe prédite
    """
    # Initialiser la matrice à 0
    n = len(classes)
    matrice = [[0] * n for _ in range(n)]
    
    idx = {classe: i for i, classe in enumerate(classes)}
    
    for attributs, vraie_classe in test:
        pred = knn_classer(attributs, train, k)
        i = idx[vraie_classe]
        j = idx[pred]
        matrice[i][j] += 1
    
    # Affichage
    print("Matrice de confusion :")
    print(f"{'':>15}", end="")
    for classe in classes:
        print(f"{classe:>12}", end="")
    print()
    print("-" * (15 + 12 * n))
    
    for i, classe in enumerate(classes):
        print(f"{classe:>15}", end="")
        for j in range(n):
            print(f"{matrice[i][j]:>12}", end="")
        print()
    
    return matrice

# Exemple
classes_iris = ["setosa", "versicolor", "virginica"]
matrice_confusion(iris_train, iris_test, k=3, classes=classes_iris)
```

**Sortie :**
```
Matrice de confusion :
                      setosa  versicolor   virginica
---------------------------------------------------------
         setosa            2           0           0
     versicolor            0           2           0
      virginica            0           1           0
```

> Sur cet exemple, 1 virginica a été classé à tort comme versicolor.

### 7.3 Précision, rappel et F1-score (pour aller plus loin)

Pour des classes déséquilibrées, la précision simple peut être trompeuse.

```python
# Problème avec une classe déséquilibrée :
# Imaginons 95 spams et 5 hams dans le test
# Un classifieur qui dit "tout est spam" aura 95% de précision... mais sera inutile !

# Pour mieux évaluer :
# - Précision (precision) : parmi les mails classés "spam", combien sont vrais spams ?
# - Rappel (recall)       : parmi les vrais spams, combien ai-je détectés ?
# - F1-score              : moyenne harmonique de précision et rappel

def calculer_metriques(vrais, predits, classe_positive):
    """
    Calcule précision, rappel, F1 pour une classe positive donnée.
    """
    vp = sum(1 for v, p in zip(vrais, predits) if v == classe_positive and p == classe_positive)
    fp = sum(1 for v, p in zip(vrais, predits) if v != classe_positive and p == classe_positive)
    fn = sum(1 for v, p in zip(vrais, predits) if v == classe_positive and p != classe_positive)
    
    precision = vp / (vp + fp) if (vp + fp) > 0 else 0
    rappel    = vp / (vp + fn) if (vp + fn) > 0 else 0
    f1 = 2 * precision * rappel / (precision + rappel) if (precision + rappel) > 0 else 0
    
    print(f"Classe '{classe_positive}' :")
    print(f"  Vrais positifs (VP) : {vp}")
    print(f"  Faux positifs  (FP) : {fp}")
    print(f"  Faux négatifs  (FN) : {fn}")
    print(f"  Précision : {precision:.2%}")
    print(f"  Rappel    : {rappel:.2%}")
    print(f"  F1-score  : {f1:.2%}")
```

---

## 8. Aller plus loin avec scikit-learn

En pratique, les informaticiens utilisent la bibliothèque **scikit-learn** qui implémente des centaines d'algorithmes de ML de façon optimisée.

### 8.1 Installation

```bash
pip install scikit-learn
```

### 8.2 k-NN avec scikit-learn

```python
from sklearn.neighbors import KNeighborsClassifier
from sklearn.model_selection import train_test_split
from sklearn.datasets import load_iris
from sklearn.metrics import accuracy_score, classification_report

# Charger le vrai dataset Iris (150 exemples)
iris = load_iris()
X = iris.data     # attributs (tableau numpy)
y = iris.target   # classes (0, 1, 2)

print(f"Taille du dataset : {X.shape}")  # (150, 4)
print(f"Classes : {iris.target_names}")  # ['setosa' 'versicolor' 'virginica']

# Division train/test (80% / 20%)
X_train, X_test, y_train, y_test = train_test_split(
    X, y, test_size=0.2, random_state=42
)

print(f"Entraînement : {len(X_train)} exemples")
print(f"Test         : {len(X_test)} exemples")

# Créer et entraîner le modèle k-NN avec k=5
modele = KNeighborsClassifier(n_neighbors=5)
modele.fit(X_train, y_train)

# Prédire sur le test set
y_pred = modele.predict(X_test)

# Évaluation
print(f"\nPrécision : {accuracy_score(y_test, y_pred):.2%}")
print("\nRapport détaillé :")
print(classification_report(y_test, y_pred, target_names=iris.target_names))
```

### 8.3 Trouver le meilleur k avec scikit-learn

```python
from sklearn.neighbors import KNeighborsClassifier
from sklearn.model_selection import cross_val_score
import numpy as np

# Tester différentes valeurs de k
k_values = range(1, 21)
scores = []

for k in k_values:
    modele = KNeighborsClassifier(n_neighbors=k)
    # Validation croisée à 5 plis
    cv_scores = cross_val_score(modele, X, y, cv=5)
    scores.append(cv_scores.mean())
    print(f"k={k:2d} → score moyen = {cv_scores.mean():.4f}")

meilleur_k = k_values[np.argmax(scores)]
print(f"\nMeilleur k : {meilleur_k}")
```

### 8.4 Exemple sur un dataset réel : titanic simplifié

```python
import pandas as pd
from sklearn.neighbors import KNeighborsClassifier
from sklearn.preprocessing import MinMaxScaler
from sklearn.model_selection import train_test_split
from sklearn.metrics import accuracy_score

# Données Titanic très simplifiées
# Features : [age, pclass, sex (0=femme, 1=homme), fare]
# Label : survived (0=mort, 1=survécu)
data = {
    'age':      [22, 38, 26, 35, 35, 54, 2,  27, 14, 4,  58, 20, 39, 14, 55, 2,  31],
    'pclass':   [3,  1,  3,  1,  3,  1,  3,  3,  2,  3,  2,  3,  3,  3,  2,  3,  1],
    'sex':      [1,  0,  0,  0,  1,  1,  1,  0,  0,  0,  0,  1,  1,  1,  0,  1,  0],
    'fare':     [7.25, 71.28, 7.92, 53.10, 8.05, 51.86, 21.07, 11.13,
                 30.07, 16.70, 26.55, 8.05, 31.27, 31.27, 16.00, 21.07, 51.86],
    'survived': [0, 1, 1, 1, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 1, 0, 1]
}

df = pd.DataFrame(data)

X = df[['age', 'pclass', 'sex', 'fare']].values
y = df['survived'].values

# Normalisation (importante ici car fare >> age)
scaler = MinMaxScaler()
X_norm = scaler.fit_transform(X)

# Split
X_train, X_test, y_train, y_test = train_test_split(X_norm, y, test_size=0.3, random_state=0)

# k-NN
knn = KNeighborsClassifier(n_neighbors=3)
knn.fit(X_train, y_train)

print(f"Précision : {knn.score(X_test, y_test):.2%}")

# Prédire pour un nouveau passager
# [age=25, pclass=3, sex=1 (homme), fare=10]
nouveau = scaler.transform([[25, 3, 1, 10]])
pred = knn.predict(nouveau)
print(f"Survie prédite : {'oui' if pred[0] == 1 else 'non'}")
```

---

## 9. Biais et limites

### 9.1 Limites algorithmiques

| Problème | Explication |
|---|---|
| **Coût en temps** | Pour classer un point, on calcule la distance à **tous** les points d'entraînement → O(n·d) par prédiction |
| **Coût en mémoire** | On doit stocker **tout** le dataset d'entraînement |
| **Curse of dimensionality** | Avec beaucoup de dimensions, les points deviennent tous "également lointains" |
| **Sensible aux valeurs aberrantes** | Un point mal étiqueté peut fausser les prédictions (surtout avec k petit) |
| **Besoin de normalisation** | Si les attributs ont des échelles différentes, les résultats sont biaisés |

### 9.2 Biais dans les données

> ⚠️ **Un algorithme aussi puissant soit-il ne peut pas compenser de mauvaises données.**

```python
# Exemple de biais : dataset de recrutement historiquement biaisé

recrutement_train = [
    # [annees_experience, diplome, genre (0=F, 1=H)] → embauche
    ([5, 1, 1], "oui"),  # homme avec diplôme : embauché
    ([3, 1, 1], "oui"),  # homme avec diplôme : embauché
    ([8, 1, 1], "oui"),  # homme avec diplôme : embauché
    ([5, 1, 0], "non"),  # femme avec diplôme : non (biais historique !)
    ([7, 1, 0], "non"),  # femme avec diplôme : non (biais historique !)
    ([2, 0, 1], "non"),  # homme sans diplôme : non
    ([1, 0, 0], "non"),  # femme sans diplôme : non
]

# Candidature : [6 ans d'expérience, diplômée, femme]
candidature = [6, 1, 0]
pred = knn_classer(candidature, recrutement_train, k=3)
print(f"Décision : {pred}")  # → "non" à cause du biais dans les données !
```

**Conclusion :** Si les données d'entraînement reflètent des **discriminations passées**, l'algorithme les perpétue. C'est le problème fondamental du biais algorithmique.

### 9.3 Questions éthiques

Les systèmes de ML posent des questions importantes :

1. **Transparence** : peut-on expliquer pourquoi une décision a été prise ?  
   (k-NN est relativement interprétable : "on vous a classé ainsi car vos voisins étaient...")
   
2. **Équité** : le modèle traite-t-il tous les groupes de manière équitable ?

3. **Responsabilité** : qui est responsable si le modèle prend une mauvaise décision ?

4. **Vie privée** : k-NN garde toutes les données d'entraînement → risque de fuite de données personnelles.

---

## 10. Exercices

### Exercice 1 — Distance euclidienne (✦)

Calculez à la main la distance euclidienne entre les points suivants :

a) A(3, 4) et B(0, 0)  
b) A(1, 1, 1) et B(4, 5, 1)  
c) A(2, 7) et B(−1, 3)

**Vérifiez avec Python :**
```python
print(distance_euclidienne([3, 4], [0, 0]))     # ?
print(distance_euclidienne([1, 1, 1], [4, 5, 1]))  # ?
print(distance_euclidienne([2, 7], [-1, 3]))    # ?
```

---

### Exercice 2 — k-NN à la main (✦✦)

Voici un dataset de maisons :

| Surface (m²) | Nb pièces | Jardin | **Prix** |
|---|---|---|---|
| 50 | 2 | non | bas |
| 80 | 3 | non | moyen |
| 120 | 4 | oui | élevé |
| 60 | 3 | non | moyen |
| 150 | 5 | oui | élevé |
| 45 | 2 | non | bas |

Encodez `non=0, oui=1` et `bas=0, moyen=1, élevé=2`.

Pour une maison `[100, 3, 1]` (100m², 3 pièces, avec jardin) :

a) Calculez les distances euclidiennes avec chaque maison du dataset  
b) Trouvez les 3 plus proches voisins  
c) Quelle est la classe prédite avec k=3 ?  
d) Vérifiez avec votre implémentation Python

---

### Exercice 3 — Implémentation (✦✦)

Complétez le code suivant pour implémenter une fonction `knn_regression` qui prédit une **valeur numérique** (au lieu d'une classe) en faisant la **moyenne** des k voisins.

```python
def knn_regression(nouvelle_obs, train, k):
    """
    Prédit une valeur numérique par k-NN.
    
    train : liste de (attributs, valeur_numerique)
    Retourne : la moyenne des k valeurs les plus proches
    """
    # À compléter !
    distances = []
    for attributs, valeur in train:
        d = distance_euclidienne(nouvelle_obs, attributs)
        distances.append((d, valeur))
    
    # ... trier et calculer la moyenne
    pass

# Test : prédire la note d'un élève selon ses heures de travail
travail_notes = [
    ([2], 8),    # 2h de travail → note 8
    ([5], 12),   # 5h de travail → note 12
    ([8], 15),   # 8h de travail → note 15
    ([1], 5),    # 1h de travail → note 5
    ([10], 18),  # 10h de travail → note 18
    ([3], 9),    # 3h de travail → note 9
]

# Prédire pour un élève qui a travaillé 6h
prediction = knn_regression([6], travail_notes, k=3)
print(f"Note prédite : {prediction:.1f}")  # devrait être ~13-14
```

---

### Exercice 4 — Évaluation (✦✦✦)

Reprenez le dataset Iris simplifié fourni dans le cours.

a) Divisez-le aléatoirement en 70% train et 30% test  
b) Testez k = 1, 3, 5, 7, 9  
c) Pour chaque k, calculez la précision sur le test set  
d) Quel k donne les meilleurs résultats ? Recommencez 5 fois avec `random.shuffle` — les résultats sont-ils stables ?  
e) Que peut-on conclure sur l'influence du choix de k ?

---

### Exercice 5 — Biais et données (✦✦✦)

```python
# Dataset de reconnaissance de chiffres TRÈS simplifié
# Chaque chiffre est représenté par une grille 2x2 aplatie [hg, hd, bg, bd]
# hg=haut-gauche, hd=haut-droite, bg=bas-gauche, bd=bas-droite

chiffres_train = [
    # "1" : colonne droite allumée
    ([0, 1, 0, 1], "1"),
    ([0, 1, 0, 1], "1"),
    # "7" : barre du haut + colonne droite
    ([1, 1, 0, 1], "7"),
    ([1, 1, 0, 1], "7"),
    # "0" : tout allumé sauf centre (ici : tout allumé)
    ([1, 1, 1, 1], "0"),
    ([1, 1, 1, 1], "0"),
    # "L" : colonne gauche + barre du bas
    ([1, 0, 1, 1], "L"),
]

# À classer
test = [0, 1, 0, 1]
print(knn_classer(test, chiffres_train, k=1))
print(knn_classer(test, chiffres_train, k=3))
```

a) Pourquoi k=1 et k=3 peuvent donner des résultats différents ici ?  
b) Quelle est la limite de cette représentation 2x2 ?  
c) Comment amélioreriez-vous la représentation des chiffres ?

---

### Exercice 6 — Projet (✦✦✦✦)

Téléchargez le dataset Iris complet et réalisez une étude complète :

```python
from sklearn.datasets import load_iris
import pandas as pd

iris = load_iris()
df = pd.DataFrame(iris.data, columns=iris.feature_names)
df['espece'] = [iris.target_names[i] for i in iris.target]

print(df.head())
print(df.describe())
print(df['espece'].value_counts())
```

1. **Exploration** : affichez les statistiques descriptives et comptez les exemples par classe
2. **Normalisation** : normalisez les données avec la fonction `normaliser`
3. **Entraînement** : implémentez la recherche du meilleur k (de 1 à 15)
4. **Évaluation** : affichez la matrice de confusion pour le meilleur k
5. **Analyse** : quelles paires d'espèces sont le plus souvent confondues ? Pourquoi ?

---

## Résumé

```
┌─────────────────────────────────────────────────────────┐
│               RÉSUMÉ — k plus proches voisins           │
├─────────────────────────────────────────────────────────┤
│                                                         │
│  Principe : "Un point ressemble à ses voisins"          │
│                                                         │
│  Algorithme :                                           │
│    1. Calculer la distance à tous les points connus     │
│    2. Trier par distance croissante                     │
│    3. Garder les k plus proches                         │
│    4. Vote majoritaire → classe prédite                 │
│                                                         │
│  Distance euclidienne :                                 │
│    d(A,B) = √Σ(bᵢ - aᵢ)²                              │
│                                                         │
│  Paramètre clé : k                                      │
│    k petit → précis mais sensible aux outliers          │
│    k grand → robuste mais moins précis                  │
│    → Tester plusieurs valeurs sur un test set !         │
│                                                         │
│  Points d'attention :                                   │
│    ✓ Normaliser les données                             │
│    ✓ Séparer train et test                              │
│    ✓ Méfiance : les biais des données se reproduisent   │
│    ✗ Coûteux sur grands datasets                        │
│    ✗ Difficile en haute dimension                       │
│                                                         │
└─────────────────────────────────────────────────────────┘
```

---

*Cours NSI — Terminale — Algorithmique et Machine Learning*  
*Licence : Creative Commons BY-SA 4.0*
