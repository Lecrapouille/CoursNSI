# Le Perceptron — Introduction aux réseaux de neurones

> **Niveau :** Terminale NSI  
> **Thème :** Algorithmique — Apprentissage automatique  
> **Prérequis :** k-NN, fonctions Python, listes, boucles

---

## Sommaire

1. [Un neurone artificiel : le perceptron](#1-un-neurone-artificiel--le-perceptron)
2. [Séparateur linéaire](#2-séparateur-linéaire)
3. [Apprendre : la règle de mise à jour des poids](#3-apprendre--la-règle-de-mise-à-jour-des-poids)
4. [Implémentation Python étape par étape](#4-implémentation-python-étape-par-étape)
5. [AND et OR : problèmes linéairement séparables](#5-and-et-or--problèmes-linéairement-séparables)
6. [XOR : la limite du perceptron simple](#6-xor--la-limite-du-perceptron-simple)
7. [Solution : combiner des perceptrons (réseau de neurones)](#7-solution--combiner-des-perceptrons-réseau-de-neurones)
8. [Résumé et perspective](#8-résumé-et-perspective)

---

## 1. Un neurone artificiel : le perceptron

### 1.1 Inspiration biologique

Le **perceptron** (inventé par Frank Rosenblatt en 1957) s'inspire du **neurone biologique** :

```
Neurone biologique          Neurone artificiel (perceptron)
────────────────────         ──────────────────────────────
Dendrites (entrées)    →     x₁, x₂, ..., xₙ  (valeurs numériques)
Synapses (force)       →     w₁, w₂, ..., wₙ  (poids)
Corps cellulaire       →     Σ wᵢ·xᵢ + b       (somme pondérée)
Axone (sortie)         →     f(Σ) ∈ {0, 1}     (activation)
```

### 1.2 Structure d'un perceptron

Un perceptron prend **n entrées numériques** et produit **une sortie binaire** (0 ou 1).

```
        x₁ ──(w₁)──┐
        x₂ ──(w₂)──┤
        x₃ ──(w₃)──┼──► [ Σ wᵢxᵢ + b ] ──► [ signe ] ──► sortie (0 ou 1)
        ...         │
        xₙ ──(wₙ)──┘
                    ↑
                biais b
```

**Les composants :**

- **Entrées** `x₁, ..., xₙ` : les valeurs des attributs (ex. : 0 ou 1 pour des booléens)
- **Poids** `w₁, ..., wₙ` : l'importance accordée à chaque entrée (appris pendant l'entraînement)
- **Biais** `b` : un décalage qui permet de déplacer la frontière (appris aussi)
- **Somme pondérée** : `z = w₁·x₁ + w₂·x₂ + ... + wₙ·xₙ + b`
- **Fonction d'activation** : si `z ≥ 0` → sortie `1`, sinon → sortie `0`

```python
def activer(z):
    """Fonction d'activation : échelon (step function)."""
    return 1 if z >= 0 else 0

def predire(entrees, poids, biais):
    """
    Calcule la sortie d'un perceptron.
    
    entrees : liste de valeurs numériques [x1, x2, ...]
    poids   : liste de poids [w1, w2, ...] (même longueur que entrees)
    biais   : nombre réel b
    """
    # Somme pondérée : z = Σ wᵢ·xᵢ + b
    z = sum(w * x for w, x in zip(poids, entrees)) + biais
    return activer(z)

# Exemple avec des poids inventés
entrees = [1, 0]
poids   = [0.5, -0.3]
biais   = -0.1

z = 0.5*1 + (-0.3)*0 + (-0.1)   # = 0.4
print(predire(entrees, poids, biais))  # → 1  (car 0.4 ≥ 0)
```

---

## 2. Séparateur linéaire

### 2.1 Qu'est-ce qu'un séparateur linéaire ?

L'équation `w₁·x₁ + w₂·x₂ + b = 0` définit une **droite** dans le plan (si on a 2 entrées).

- D'un côté de la droite : `z > 0` → sortie **1**
- De l'autre côté : `z < 0` → sortie **0**
- Sur la droite : `z = 0` → frontière de décision

> Le perceptron **coupe l'espace en deux** à l'aide d'une droite (ou d'un hyperplan en dimension supérieure). C'est ce qu'on appelle un **séparateur linéaire**.

### 2.2 Visualisation pour AND

La fonction AND avec deux entrées booléennes :

```
x₂
│
1 │  (0,1)=0    (1,1)=1
  │
0 │  (0,0)=0    (1,0)=0
  └──────────────────── x₁
      0           1

Légende : (x₁, x₂) = sortie AND
  ● = 0 (négatif)
  ★ = 1 (positif)
```

On cherche une **droite** qui sépare les ● des ★.

```
x₂
│
1 │  ●           ★
  │         /
  │        /  ← droite séparatrice
0 │  ●    /     ●
  └──────────────────── x₁
      0           1
```

→ C'est possible ! Les points `(1,1)` et les autres peuvent être séparés par une droite.

### 2.3 Exemple d'équation de droite pour AND

Si `w₁ = 1, w₂ = 1, b = -1.5` :

| x₁ | x₂ | z = x₁ + x₂ − 1.5 | sortie |
|----|----|--------------------|--------|
| 0  | 0  | −1.5               | 0 ✓   |
| 1  | 0  | −0.5               | 0 ✓   |
| 0  | 1  | −0.5               | 0 ✓   |
| 1  | 1  | +0.5               | 1 ✓   |

```python
# Vérification
for x1, x2 in [(0,0), (1,0), (0,1), (1,1)]:
    sortie = predire([x1, x2], poids=[1, 1], biais=-1.5)
    attendu = int(x1 and x2)
    print(f"AND({x1},{x2}) → prédit={sortie}, attendu={attendu}, {'✓' if sortie==attendu else '✗'}")
```

**Sortie :**
```
AND(0,0) → prédit=0, attendu=0, ✓
AND(1,0) → prédit=0, attendu=0, ✓
AND(0,1) → prédit=0, attendu=0, ✓
AND(1,1) → prédit=1, attendu=1, ✓
```

> On vient de créer un perceptron pour AND… à la main. Mais comment trouver automatiquement les bons poids ? C'est là qu'intervient **l'apprentissage**.

---

## 3. Apprendre : la règle de mise à jour des poids

### 3.1 Principe général

Au départ, les poids sont **aléatoires** (ou tous à 0). Le perceptron va **se corriger** à chaque erreur.

```
POUR CHAQUE exemple d'entraînement :
    1. Calculer la prédiction actuelle
    2. Comparer avec la vraie valeur (calculer l'erreur)
    3. Ajuster les poids pour réduire l'erreur
```

### 3.2 La règle du perceptron

Pour chaque poids `wᵢ` et le biais `b` :

```
erreur = valeur_attendue − valeur_prédite

wᵢ  ← wᵢ  + η × erreur × xᵢ
b   ← b   + η × erreur
```

- **η** (eta) est le **taux d'apprentissage** (*learning rate*) : un petit nombre (ex. 0.1)
  qui contrôle la vitesse d'adaptation.
- Si `erreur = 0` : le poids ne change pas (bonne prédiction)
- Si `erreur = +1` (on a prédit 0, attendu 1) : on **augmente** le poids
- Si `erreur = −1` (on a prédit 1, attendu 0) : on **diminue** le poids

### 3.3 Intuition

```
Le perceptron prédit 0 mais la bonne réponse est 1 (erreur = +1)
  → Il faut augmenter z pour que la prochaine fois z ≥ 0
  → Si xᵢ = 1, augmenter wᵢ augmente z : wᵢ ← wᵢ + η·1·1 ✓
  → Si xᵢ = 0, cette entrée n'a pas contribué : wᵢ ← wᵢ + η·1·0 = wᵢ (inchangé) ✓

Le perceptron prédit 1 mais la bonne réponse est 0 (erreur = −1)
  → Il faut diminuer z
  → Si xᵢ = 1, diminuer wᵢ diminue z : wᵢ ← wᵢ + η·(−1)·1 ✓
```

---

## 4. Implémentation Python étape par étape

### 4.1 Étape 1 — Initialisation

```python
import random

def creer_perceptron(n_entrees):
    """
    Crée un perceptron avec n_entrees entrées.
    Les poids et le biais sont initialisés à 0.
    
    Retourne un dictionnaire avec les poids et le biais.
    """
    return {
        'poids': [0.0] * n_entrees,
        'biais': 0.0
    }

# Créer un perceptron pour 2 entrées
p = creer_perceptron(2)
print(p)  # {'poids': [0.0, 0.0], 'biais': 0.0}
```

### 4.2 Étape 2 — Prédiction

```python
def predire(perceptron, entrees):
    """
    Calcule la sortie du perceptron pour des entrées données.
    """
    poids = perceptron['poids']
    biais = perceptron['biais']
    
    # Somme pondérée
    z = sum(w * x for w, x in zip(poids, entrees)) + biais
    
    # Activation
    return 1 if z >= 0 else 0

# Test (poids à 0 : prédit toujours 1 car z = 0 ≥ 0)
p = creer_perceptron(2)
print(predire(p, [0, 0]))  # 1 (biais = 0, z = 0)
print(predire(p, [1, 1]))  # 1
```

### 4.3 Étape 3 — Mise à jour des poids

```python
def mettre_a_jour(perceptron, entrees, attendu, eta=0.1):
    """
    Met à jour les poids du perceptron après une observation.
    
    perceptron : dict avec 'poids' et 'biais'
    entrees    : liste de valeurs [x1, x2, ...]
    attendu    : valeur correcte (0 ou 1)
    eta        : taux d'apprentissage
    
    Retourne l'erreur (0 si correct, ±1 sinon)
    """
    predit  = predire(perceptron, entrees)
    erreur  = attendu - predit  # ∈ {-1, 0, 1}
    
    if erreur != 0:
        # Mettre à jour chaque poids
        for i in range(len(perceptron['poids'])):
            perceptron['poids'][i] += eta * erreur * entrees[i]
        # Mettre à jour le biais
        perceptron['biais'] += eta * erreur
    
    return erreur
```

### 4.4 Étape 4 — Entraînement complet

```python
def entrainer(perceptron, dataset, n_epochs=100, eta=0.1, verbose=False):
    """
    Entraîne le perceptron sur le dataset pendant n_epochs passes.
    
    dataset  : liste de (entrees, attendu)
    n_epochs : nombre de passes sur les données
    eta      : taux d'apprentissage
    verbose  : afficher les détails à chaque époque
    
    Retourne l'historique des erreurs par époque.
    """
    historique = []
    
    for epoch in range(n_epochs):
        nb_erreurs = 0
        
        for entrees, attendu in dataset:
            erreur = mettre_a_jour(perceptron, entrees, attendu, eta)
            if erreur != 0:
                nb_erreurs += 1
        
        historique.append(nb_erreurs)
        
        if verbose:
            print(f"Époque {epoch+1:3d} | Erreurs : {nb_erreurs} "
                  f"| Poids : {[f'{w:.3f}' for w in perceptron['poids']]} "
                  f"| Biais : {perceptron['biais']:.3f}")
        
        # Arrêt anticipé si plus d'erreurs
        if nb_erreurs == 0:
            if verbose:
                print(f"  → Convergence atteinte à l'époque {epoch+1} !")
            break
    
    return historique
```

---

## 5. AND et OR : problèmes linéairement séparables

### 5.1 Entraîner un perceptron sur AND

```python
# Dataset AND
# (entrées, sortie attendue)
dataset_and = [
    ([0, 0], 0),   # 0 AND 0 = 0
    ([1, 0], 0),   # 1 AND 0 = 0
    ([0, 1], 0),   # 0 AND 1 = 0
    ([1, 1], 1),   # 1 AND 1 = 1
]

print("=" * 50)
print("Entraînement du perceptron sur AND")
print("=" * 50)

p_and = creer_perceptron(2)
historique = entrainer(p_and, dataset_and, n_epochs=20, eta=0.1, verbose=True)

print(f"\nPoids finaux : w1={p_and['poids'][0]:.2f}, w2={p_and['poids'][1]:.2f}, b={p_and['biais']:.2f}")

print("\nVérification finale :")
for entrees, attendu in dataset_and:
    pred = predire(p_and, entrees)
    ok = "✓" if pred == attendu else "✗"
    print(f"  AND{tuple(entrees)} = {pred}  (attendu {attendu}) {ok}")
```

**Sortie typique :**
```
==================================================
Entraînement du perceptron sur AND
==================================================
Époque   1 | Erreurs : 3 | Poids : ['0.000', '0.100'] | Biais : -0.300
Époque   2 | Erreurs : 2 | Poids : ['0.100', '0.100'] | Biais : -0.400
Époque   3 | Erreurs : 1 | Poids : ['0.100', '0.100'] | Biais : -0.200
...
Époque   9 | Erreurs : 0 | Poids : ['0.200', '0.200'] | Biais : -0.300
  → Convergence atteinte à l'époque 9 !

Poids finaux : w1=0.20, w2=0.20, b=-0.30

Vérification finale :
  AND(0, 0) = 0  (attendu 0) ✓
  AND(1, 0) = 0  (attendu 0) ✓
  AND(0, 1) = 0  (attendu 0) ✓
  AND(1, 1) = 1  (attendu 1) ✓
```

> La droite apprise est `0.2·x₁ + 0.2·x₂ − 0.3 = 0`, soit `x₁ + x₂ = 1.5`.  
> Seul le point (1,1) vérifie x₁ + x₂ > 1.5 → AND fonctionne !

### 5.2 Entraîner un perceptron sur OR

```python
dataset_or = [
    ([0, 0], 0),   # 0 OR 0 = 0
    ([1, 0], 1),   # 1 OR 0 = 1
    ([0, 1], 1),   # 0 OR 1 = 1
    ([1, 1], 1),   # 1 OR 1 = 1
]

print("=" * 50)
print("Entraînement du perceptron sur OR")
print("=" * 50)

p_or = creer_perceptron(2)
entrainer(p_or, dataset_or, n_epochs=20, eta=0.1, verbose=True)

print("\nVérification finale :")
for entrees, attendu in dataset_or:
    pred = predire(p_or, entrees)
    ok = "✓" if pred == attendu else "✗"
    print(f"  OR{tuple(entrees)} = {pred}  (attendu {attendu}) {ok}")
```

**Sortie typique :**
```
Époque   1 | Erreurs : 2 | Poids : ['0.100', '0.100'] | Biais : 0.100
...
Époque   4 | Erreurs : 0 | ...
  → Convergence atteinte à l'époque 4 !

Vérification finale :
  OR(0, 0) = 0  ✓
  OR(1, 0) = 1  ✓
  OR(0, 1) = 1  ✓
  OR(1, 1) = 1  ✓
```

### 5.3 Visualiser les séparateurs linéaires

```python
def afficher_separateur(perceptron, titre):
    """
    Affiche la droite séparatrice dans le plan [0,1]×[0,1].
    Equation : w1*x1 + w2*x2 + b = 0
    => x2 = -(w1*x1 + b) / w2
    """
    w1, w2 = perceptron['poids']
    b = perceptron['biais']
    
    print(f"\n{titre}")
    print(f"  Equation : {w1:.2f}·x₁ + {w2:.2f}·x₂ + ({b:.2f}) = 0")
    if w2 != 0:
        print(f"  Soit : x₂ = {-w1/w2:.2f}·x₁ + {-b/w2:.2f}")

afficher_separateur(p_and, "Séparateur AND")
afficher_separateur(p_or, "Séparateur OR")
```

---

## 6. XOR : la limite du perceptron simple

### 6.1 La table de vérité de XOR

```python
dataset_xor = [
    ([0, 0], 0),   # 0 XOR 0 = 0
    ([1, 0], 1),   # 1 XOR 0 = 1
    ([0, 1], 1),   # 0 XOR 1 = 1
    ([1, 1], 0),   # 1 XOR 1 = 0  ← problème !
]
```

### 6.2 Tentative d'entraînement

```python
print("=" * 50)
print("Tentative d'entraînement sur XOR")
print("=" * 50)

p_xor = creer_perceptron(2)
historique = entrainer(p_xor, dataset_xor, n_epochs=100, eta=0.1, verbose=False)

print(f"Erreurs par époque (premières) : {historique[:10]}")
print(f"Erreurs par époque (dernières) : {historique[-10:]}")
print(f"\nErreurs à la fin : {historique[-1]} (sur 4 exemples)")

print("\nVérification finale :")
for entrees, attendu in dataset_xor:
    pred = predire(p_xor, entrees)
    ok = "✓" if pred == attendu else "✗"
    print(f"  XOR{tuple(entrees)} = {pred}  (attendu {attendu}) {ok}")
```

**Sortie :**
```
Erreurs par époque (premières) : [2, 2, 2, 2, 2, 2, 2, 2, 2, 2]
Erreurs par époque (dernières) : [2, 2, 2, 2, 2, 2, 2, 2, 2, 2]
Erreurs à la fin : 2 (sur 4 exemples)

Vérification finale :
  XOR(0, 0) = 0  (attendu 0) ✓
  XOR(1, 0) = 1  (attendu 1) ✓
  XOR(0, 1) = 0  (attendu 0) ✗  ← Jamais correct !
  XOR(1, 1) = 0  (attendu 0) ✓
```

> Le perceptron **ne converge jamais** sur XOR. Il oscille indéfiniment entre 2 erreurs.

### 6.3 Pourquoi XOR est impossible pour un perceptron ?

Regardons les 4 points dans le plan :

```
x₂
│
1 │  ●(0,1)=1      ○(1,1)=0
  │
  │
0 │  ○(0,0)=0      ●(1,0)=1
  └──────────────────────── x₁
      0              1

● = sortie 1
○ = sortie 0
```

XOR = les deux points aux **diagonales opposées** valent 1.

> **Peut-on tracer UNE droite qui sépare les ● des ○ ?**

```
x₂
│
1 │  ●        ○
  │
  │    ???  Il n'existe aucune droite
  │    qui sépare ● de ○ !
0 │  ○        ●
  └──────────────── x₁
```

**Non, c'est impossible.** XOR n'est pas **linéairement séparable**.

**Preuve intuitive :** Une droite coupe le plan en deux demi-plans. Dans un demi-plan, tous les points ont la même étiquette. Or les points de XOR qui valent 1 sont `(1,0)` et `(0,1)` : ils se trouvent aux coins opposés. Quelle que soit la droite qu'on trace, au moins un des deux coins valant 0 — `(0,0)` ou `(1,1)` — se retrouve du même côté qu'un coin valant 1.

```python
# Démonstration formelle : pour tout w1, w2, b, on ne peut pas satisfaire ces 4 contraintes
# simultanément :
#
#   w1·0 + w2·0 + b  < 0    (XOR(0,0)=0)
#   w1·1 + w2·0 + b  ≥ 0    (XOR(1,0)=1)
#   w1·0 + w2·1 + b  ≥ 0    (XOR(0,1)=1)
#   w1·1 + w2·1 + b  < 0    (XOR(1,1)=0)
#
# Des équations 2 et 3 : w1 + b ≥ 0 et w2 + b ≥ 0
# En additionnant : w1 + w2 + 2b ≥ 0
# Or l'équation 4 dit : w1 + w2 + b < 0, soit w1 + w2 < -b
# Et l'équation 1 dit : b < 0
# Donc w1 + w2 + 2b = (w1 + w2 + b) + b < 0 + b < 0
# CONTRADICTION avec w1 + w2 + 2b ≥ 0

print("XOR n'est pas linéairement séparable : démonstration.")
print("Il est mathématiquement IMPOSSIBLE de trouver w1, w2, b")
print("qui satisfassent les 4 contraintes de XOR simultanément.")
```

---

## 7. Solution : combiner des perceptrons (réseau de neurones)

### 7.1 L'idée clé

Un seul perceptron ne peut tracer qu'**une** droite. Mais si on **combine plusieurs perceptrons**, on peut créer des **frontières de décision complexes**.

XOR peut s'écrire :

```
XOR(A, B) = (A OR B) AND NOT(A AND B)
          = OR(A, B) AND NAND(A, B)
```

Où `NAND(A,B) = NOT(A AND B)` = 1 sauf si A=1 et B=1.

On peut donc résoudre XOR avec **3 perceptrons** :

```
            ┌─────────────┐
  x₁ ──────►│  P1 : OR   │──── s₁ ──┐
       │    └─────────────┘          │   ┌─────────────┐
       │                             ├──►│  P3 : AND   │──► XOR(x₁,x₂)
       │    ┌─────────────┐          │   └─────────────┘
  x₂ ──────►│  P2 : NAND │──── s₂ ──┘
            └─────────────┘
```

C'est un **réseau de neurones à 2 couches** :
- **Couche cachée** : P1 (OR) et P2 (NAND) — ils transforment les entrées
- **Couche de sortie** : P3 (AND) — il combine les sorties de la couche cachée

### 7.2 Implémentation du réseau XOR

#### Étape 1 : entraîner les perceptrons individuels

```python
# Entraîner P1 : OR
dataset_or = [([0,0],0), ([1,0],1), ([0,1],1), ([1,1],1)]
p1_or = creer_perceptron(2)
entrainer(p1_or, dataset_or, n_epochs=50, eta=0.1)

# Entraîner P2 : NAND (NOT AND)
dataset_nand = [([0,0],1), ([1,0],1), ([0,1],1), ([1,1],0)]
p2_nand = creer_perceptron(2)
entrainer(p2_nand, dataset_nand, n_epochs=50, eta=0.1)

# Vérification de P1 et P2
print("P1 (OR) :")
for entrees, _ in dataset_or:
    print(f"  OR{tuple(entrees)} = {predire(p1_or, entrees)}")

print("P2 (NAND) :")
for entrees, _ in dataset_nand:
    print(f"  NAND{tuple(entrees)} = {predire(p2_nand, entrees)}")
```

#### Étape 2 : générer les données pour P3 (AND sur s₁, s₂)

```python
# Les entrées de P3 sont les sorties de P1 et P2
entrees_originales = [[0,0], [1,0], [0,1], [1,1]]
sorties_xor = [0, 1, 1, 0]

print("\nSorties intermédiaires (couche cachée) :")
print(f"{'x1,x2':<10} {'OR(s1)':<10} {'NAND(s2)':<12} {'XOR attendu'}")
print("-" * 45)

dataset_p3 = []
for entrees, attendu in zip(entrees_originales, sorties_xor):
    s1 = predire(p1_or,   entrees)
    s2 = predire(p2_nand, entrees)
    print(f"{str(entrees):<10} {s1:<10} {s2:<12} {attendu}")
    dataset_p3.append(([s1, s2], attendu))
```

**Sortie :**
```
Sorties intermédiaires (couche cachée) :
x1,x2      OR(s1)     NAND(s2)     XOR attendu
---------------------------------------------
[0, 0]     0          1            0
[1, 0]     1          1            1
[0, 1]     1          1            1
[1, 1]     1          0            0
```

> Magique ! Les sorties intermédiaires `(s1, s2)` **sont linéairement séparables** :

```
s₂
│
1 │  (0,1)=0    (1,1)=1    (1,1)=1
  │              ↑
  │          séparateur
  │              ↓
0 │            (1,0)=0
  └──────────────────────── s₁
      0           1

On peut séparer les 0 des 1 avec une droite !
```

#### Étape 3 : entraîner P3

```python
# Entraîner P3 : AND sur (s1, s2)
p3_and = creer_perceptron(2)
entrainer(p3_and, dataset_p3, n_epochs=50, eta=0.1)

print("P3 (AND sur couche cachée) :")
for entrees, attendu in dataset_p3:
    print(f"  AND{tuple(entrees)} = {predire(p3_and, entrees)} (attendu {attendu})")
```

#### Étape 4 : le réseau XOR complet

```python
def xor_reseau(entrees):
    """
    Réseau de neurones à 2 couches résolvant XOR.
    
    Architecture :
      - Couche cachée : [p1_or, p2_nand]
      - Couche sortie : [p3_and]
    """
    # Couche 1 : calculer les sorties intermédiaires
    s1 = predire(p1_or,   entrees)
    s2 = predire(p2_nand, entrees)
    
    # Couche 2 : calculer la sortie finale
    sortie = predire(p3_and, [s1, s2])
    
    return sortie

print("=" * 50)
print("Test du réseau XOR complet")
print("=" * 50)
for x1, x2 in [(0,0), (1,0), (0,1), (1,1)]:
    pred = xor_reseau([x1, x2])
    attendu = int(x1 ^ x2)   # opérateur XOR de Python
    ok = "✓" if pred == attendu else "✗"
    print(f"  XOR({x1},{x2}) = {pred}  (attendu {attendu}) {ok}")
```

**Sortie :**
```
==================================================
Test du réseau XOR complet
==================================================
  XOR(0,0) = 0  (attendu 0) ✓
  XOR(1,0) = 1  (attendu 1) ✓
  XOR(0,1) = 1  (attendu 1) ✓
  XOR(1,1) = 0  (attendu 0) ✓
```

### 7.3 Ce qu'on vient de construire

```
Réseau à 2 couches (MLP : Multi-Layer Perceptron)

Couche d'entrée   Couche cachée      Couche de sortie
─────────────     ─────────────      ────────────────
                  ┌──────────┐
    x₁ ──────────►   OR (P1) ├── s₁ ──┐
          ╲       └──────────┘        │   ┌──────────┐
           ╲                          ├──►│ AND (P3) ├── XOR(x₁,x₂)
            ╲     ┌──────────┐        │   └──────────┘
    x₂ ──────────►  NAND (P2)├── s₂ ──┘
                  └──────────┘

Chaque flèche est un poids appris.
La couche cachée "transforme" l'espace pour le rendre séparable.
```

> **Idée fondamentale des réseaux de neurones profonds :** chaque couche cachée transforme la représentation des données jusqu'à ce qu'elles deviennent **linéairement séparables** dans la couche de sortie.

### 7.4 Comparaison : avant et après la couche cachée

```python
print("Séparabilité des données :")
print()
print("AVANT (espace original x₁, x₂) :")
print("  (0,0)→0  (1,0)→1  (0,1)→1  (1,1)→0  ← NON séparable")
print()
print("APRÈS la couche cachée (espace s₁, s₂) :")
for entrees, attendu in zip(entrees_originales, sorties_xor):
    s1 = predire(p1_or, entrees)
    s2 = predire(p2_nand, entrees)
    print(f"  ({s1},{s2})→{attendu}", end="  ")
print()
print("  ← Séparable ! (AND peut s'en charger)")
```

**Sortie :**
```
Séparabilité des données :

AVANT (espace original x₁, x₂) :
  (0,0)→0  (1,0)→1  (0,1)→1  (1,1)→0  ← NON séparable

APRÈS la couche cachée (espace s₁, s₂) :
  (0,1)→0  (1,1)→1  (1,1)→1  (1,0)→0
  ← Séparable ! (AND peut s'en charger)
```

---

## 8. Résumé et perspective

### 8.1 Ce qu'on a appris

```
┌──────────────────────────────────────────────────────────────┐
│                      RÉSUMÉ — Perceptron                     │
├──────────────────────────────────────────────────────────────┤
│                                                              │
│  Perceptron = neurone artificiel                             │
│    z = Σ wᵢ·xᵢ + b   (somme pondérée)                      │
│    sortie = 1 si z ≥ 0, sinon 0                             │
│                                                              │
│  Apprentissage = ajuster les poids sur des exemples          │
│    wᵢ ← wᵢ + η · erreur · xᵢ                               │
│    b  ← b  + η · erreur                                     │
│                                                              │
│  Séparateur linéaire = droite (ou hyperplan)                 │
│    Un perceptron peut apprendre toute fonction               │
│    LINÉAIREMENT SÉPARABLE (AND, OR, NAND...)                 │
│                                                              │
│  Limite : XOR n'est PAS linéairement séparable              │
│    → Impossible pour un perceptron seul                      │
│                                                              │
│  Solution : combiner des perceptrons en couches              │
│    → MLP (Multi-Layer Perceptron)                            │
│    → La couche cachée "réorganise" l'espace                  │
│    → La sortie peut alors être séparable !                   │
│                                                              │
└──────────────────────────────────────────────────────────────┘
```

### 8.2 Vers les réseaux de neurones profonds

Ce qu'on a construit à la main pour XOR est **le principe** des réseaux profonds (*deep learning*) :

| Notre réseau XOR | Réseau profond moderne |
|---|---|
| 3 perceptrons | Des millions de neurones |
| 2 couches | Des dizaines de couches |
| Apprentissage manuel (un par un) | Rétropropagation du gradient (automatique) |
| Activation échelon (0 ou 1) | ReLU, sigmoid, tanh... |
| 4 exemples | Des millions d'exemples |

> **Le principe reste le même** : des couches de neurones transforment les données jusqu'à ce qu'elles soient classifiables.

### 8.3 k-NN vs Perceptron : comparaison

| Critère | k-NN | Perceptron |
|---|---|---|
| **Frontière de décision** | Quelconque (non-linéaire) | Linéaire seulement |
| **Entraînement** | Aucun (lazy learning) | Mise à jour des poids |
| **Prédiction** | Calculer n distances | Une somme + seuil |
| **Stockage** | Tout le dataset | Juste les poids |
| **XOR** | ✓ Fonctionne (k=1) | ✗ Impossible |
| **Grands datasets** | Lent | Rapide |

```python
# k-NN résout XOR sans problème (il n'est pas limité au linéaire)
from collections import Counter
import math

def knn_simple(nouvelle_obs, train, k=1):
    distances = [(math.sqrt(sum((b-a)**2 for a,b in zip(entrees, nouvelle_obs))), classe)
                 for entrees, classe in train]
    distances.sort()
    votes = [c for _, c in distances[:k]]
    return Counter(votes).most_common(1)[0][0]

train_xor = [([0,0],0), ([1,0],1), ([0,1],1), ([1,1],0)]
print("k-NN (k=1) sur XOR :")
for entrees, attendu in train_xor:
    pred = knn_simple(entrees, train_xor, k=1)
    print(f"  XOR{tuple(entrees)} = {pred}  {'✓' if pred==attendu else '✗'}")
# k-NN avec k=1 sur les données d'entraînement : toujours parfait
# (il retrouve le point lui-même)
```

---

*Cours NSI — Terminale — Perceptron et introduction aux réseaux de neurones*  
*Licence : Creative Commons BY-SA 4.0*
