# Réseaux de neurones convolutifs (CNN)

> **Niveau :** Terminale NSI — approfondissement  
> **Thème :** Apprentissage automatique — Vision par ordinateur  
> **Prérequis :** Perceptron, MLP, tableaux 2D Python, notions de matrices

---

## Sommaire

1. [Pourquoi pas un simple réseau dense ?](#1-pourquoi-pas-un-simple-réseau-dense-)
2. [L'opération de convolution](#2-lopération-de-convolution)
3. [Architecture d'un CNN](#3-architecture-dun-cnn)
4. [Exemple complet avec Keras sur MNIST](#4-exemple-complet-avec-keras-sur-mnist)
5. [Comprendre ce que le réseau a appris](#5-comprendre-ce-que-le-réseau-a-appris)
6. [Résumé et perspectives](#6-résumé-et-perspectives)

---

## 1. Pourquoi pas un simple réseau dense ?

### 1.1 Le problème des images

Une image est un tableau 2D (ou 3D pour la couleur) de pixels. Prenons une petite image en niveaux de gris de **28×28** pixels — c'est la taille des chiffres manuscrits du dataset MNIST.

```
Image 28×28 pixels
┌─────────────────────────────┐
│ 0  0  0  0  0  0  0  0 ... │  ← ligne 0
│ 0  0  0 128 255 200  0 ... │  ← ligne 1
│ 0  0 200 255 255 255  0 ... │  ← ligne 2
│ ...                         │
└─────────────────────────────┘
  28 colonnes × 28 lignes = 784 pixels
```

```python
# En Python, une image = un tableau numpy 2D
import numpy as np

# Image fictive 4x4
image = np.array([
    [0,   0,   0,   0  ],
    [0,   255, 255, 0  ],
    [0,   255, 255, 0  ],
    [0,   0,   0,   0  ],
])
print(image.shape)  # (4, 4)
```

### 1.2 Le problème du réseau dense (fully connected)

Si on "aplatit" une image 28×28 en un vecteur de 784 valeurs et qu'on la passe dans un réseau dense :

```
784 entrées × 128 neurones cachés = 100 352 paramètres
                                      rien que pour la 1ère couche !
```

Pour une image couleur HD (1920×1080×3) : **6 220 800 entrées** → des milliards de paramètres. Impossible.

**Mais surtout**, un réseau dense ignore la **structure spatiale** de l'image :
- Il ne sait pas que deux pixels voisins sont liés
- Il ne reconnaît pas un "2" si l'image est décalée de 3 pixels
- Il traite pixel (0,0) et pixel (27,27) comme également importants

### 1.3 L'intuition des CNN

Un réseau **convolutif** (CNN, *Convolutional Neural Network*) exploite trois propriétés des images :

| Propriété | Signification | Solution CNN |
|---|---|---|
| **Localité** | Un pixel est surtout lié à ses voisins proches | Filtres locaux (petites fenêtres) |
| **Translation** | Un "2" reste un "2" décalé | Partage des poids (même filtre partout) |
| **Hiérarchie** | Bords → formes → objets | Couches successives |

---

## 2. L'opération de convolution

### 2.1 Principe : glisser un filtre sur l'image

Un **filtre** (ou *kernel*) est une petite matrice de poids (ex. 3×3) qu'on fait **glisser** sur l'image. À chaque position, on calcule le **produit scalaire** entre le filtre et la région de l'image.

```
Image 5×5                Filtre 3×3              
┌──────────────┐          ┌───────────┐           
│ 1  0  1  0  1│          │ 1  0 -1  │           
│ 0  1  1  0  0│    ★     │ 1  0 -1  │    =   Carte d'activation 3×3
│ 1  1  1  1  0│          │ 1  0 -1  │           
│ 0  0  1  1  1│          └───────────┘           
│ 1  0  0  1  0│          
└──────────────┘          

★ = opération de convolution (glissement + produit scalaire)
```

### 2.2 Calcul manuel

```python
import numpy as np

def convoluer(image, filtre):
    """
    Applique un filtre (convolution) sur une image 2D.
    Retourne la carte d'activation (feature map).
    
    On ne gère pas les bords ici (pas de padding).
    """
    h_img, w_img = image.shape
    h_fil, w_fil = filtre.shape
    
    # Taille de la sortie
    h_out = h_img - h_fil + 1
    w_out = w_img - w_fil + 1
    
    carte = np.zeros((h_out, w_out))
    
    for i in range(h_out):
        for j in range(w_out):
            # Extraire la fenêtre de l'image
            fenetre = image[i:i+h_fil, j:j+w_fil]
            # Produit scalaire avec le filtre
            carte[i, j] = np.sum(fenetre * filtre)
    
    return carte

# ─── Exemple 1 : détection de contours verticaux ───
image = np.array([
    [10, 10, 10, 80, 80],
    [10, 10, 10, 80, 80],
    [10, 10, 10, 80, 80],
    [10, 10, 10, 80, 80],
    [10, 10, 10, 80, 80],
], dtype=float)

filtre_vertical = np.array([
    [-1, 0, 1],
    [-1, 0, 1],
    [-1, 0, 1],
])

carte = convoluer(image, filtre_vertical)
print("Image originale :")
print(image)
print("\nCarte d'activation (contours verticaux) :")
print(carte)
```

**Sortie :**
```
Image originale :
[[10. 10. 10. 80. 80.]
 ...

Carte d'activation (contours verticaux) :
[[  0.  210.    0.]
 [  0.  210.    0.]
 [  0.  210.    0.]]
```

> Le filtre détecte la **frontière verticale** entre les zones sombres (10) et claires (80). Les valeurs élevées indiquent un contour !

```python
# ─── Exemple 2 : différents filtres, différentes détections ───

# Détection de contours horizontaux
filtre_horizontal = np.array([
    [-1, -1, -1],
    [ 0,  0,  0],
    [ 1,  1,  1],
])

# Filtre de flou (moyenne)
filtre_flou = np.ones((3, 3)) / 9

# Détection de points (Laplacien)
filtre_laplacien = np.array([
    [ 0, -1,  0],
    [-1,  4, -1],
    [ 0, -1,  0],
])

image2 = np.array([
    [0,  0,  0,  0,  0],
    [0,  0,  0,  0,  0],
    [0,  0, 255, 0,  0],   # un seul point blanc au centre
    [0,  0,  0,  0,  0],
    [0,  0,  0,  0,  0],
], dtype=float)

print("Détection de point isolé :")
print(convoluer(image2, filtre_laplacien))
# → Valeur élevée au centre, 0 ailleurs
```

### 2.3 Ce que le CNN apprend

Dans un CNN, **les poids des filtres sont appris automatiquement** pendant l'entraînement (par rétropropagation). Le réseau découvre lui-même quels filtres sont utiles :

- **Couche 1** : détecte des bords (horizontal, vertical, diagonal)
- **Couche 2** : combine les bords en coins, courbes
- **Couche 3** : combine en formes (cercles, rectangles)
- **Couche profonde** : détecte des objets entiers (visage, chiffre, voiture...)

```
Niveau d'abstraction croissant :
Pixels → Bords → Formes → Parties → Objets
```

---

## 3. Architecture d'un CNN

### 3.1 Les couches d'un CNN

Un CNN typique enchaîne plusieurs types de couches :

```
Image d'entrée
     │
     ▼
┌─────────────────────────────────────────────────┐
│  BLOC CONVOLUTIF (répété plusieurs fois)        │
│                                                 │
│  Conv2D → ReLU → MaxPooling2D                   │
│                                                 │
│  Conv2D     : applique N filtres → N cartes    │
│  ReLU       : activation (met les négatifs à 0)│
│  MaxPooling : réduit la taille (÷2)             │
└─────────────────────────────────────────────────┘
     │
     ▼
  Flatten (aplatir en vecteur 1D)
     │
     ▼
┌─────────────────────────────────────────────────┐
│  TÊTE DE CLASSIFICATION (réseau dense)          │
│                                                 │
│  Dense (128 neurones, ReLU)                     │
│  Dropout (régularisation)                       │
│  Dense (10 neurones, Softmax) → probabilités   │
└─────────────────────────────────────────────────┘
     │
     ▼
  Classe prédite (0 à 9 pour MNIST)
```

### 3.2 MaxPooling : réduire la résolution

Le **MaxPooling** prend la valeur **maximale** dans une petite fenêtre (ex. 2×2) et réduit la taille de moitié.

```python
def max_pooling(carte, taille=2):
    """Applique un max pooling de taille×taille."""
    h, w = carte.shape
    h_out = h // taille
    w_out = w // taille
    
    resultat = np.zeros((h_out, w_out))
    for i in range(h_out):
        for j in range(w_out):
            fenetre = carte[i*taille:(i+1)*taille, j*taille:(j+1)*taille]
            resultat[i, j] = np.max(fenetre)
    return resultat

# Exemple
carte = np.array([
    [1, 3, 2, 4],
    [5, 6, 7, 8],
    [3, 2, 1, 0],
    [1, 2, 3, 4],
])
print("Avant MaxPooling 2×2 :")
print(carte)
print("\nAprès MaxPooling 2×2 :")
print(max_pooling(carte))
```

**Sortie :**
```
Avant MaxPooling 2×2 :
[[1 3 2 4]
 [5 6 7 8]
 [3 2 1 0]
 [1 2 3 4]]

Après MaxPooling 2×2 :
[[6. 8.]
 [3. 4.]]
```

> MaxPooling garde l'information la plus saillante et rend le réseau **invariant aux petits décalages**.

### 3.3 ReLU : la fonction d'activation

```python
def relu(x):
    """Rectified Linear Unit : max(0, x)"""
    return np.maximum(0, x)

# ReLU est simple mais très efficace :
valeurs = np.array([-3, -1, 0, 1, 4, 7])
print(relu(valeurs))  # [0, 0, 0, 1, 4, 7]

# Effet : supprime les activations négatives (non-pertinentes)
```

### 3.4 La conception d'un CNN est empirique

> ⚠️ **Point essentiel, souvent surprenant pour les élèves.**

Quand on construit un CNN, on doit choisir de nombreux **hyperparamètres** :

- Combien de couches convolutives ?
- Combien de filtres par couche (32 ? 64 ? 128 ?) ?
- Quelle taille de filtre (3×3 ? 5×5 ?) ?
- Combien de neurones dans la couche dense ?
- Quel taux de dropout ?
- Quel taux d'apprentissage ?

**Il n'existe aucune formule mathématique pour répondre à ces questions.**

Ces choix se font par **tâtonnement expérimental** — c'est ce qu'on appelle une démarche **empirique** : on essaie, on mesure, on ajuste.

```python
# Ces deux architectures sont toutes les deux "valides" a priori.
# Laquelle est la meilleure sur MNIST ? On ne peut pas le savoir sans tester.

# Architecture A (celle du cours)
modele_A = keras.Sequential([
    layers.Conv2D(32, (3,3), activation="relu", input_shape=(28,28,1)),
    layers.MaxPooling2D((2,2)),
    layers.Conv2D(64, (3,3), activation="relu"),
    layers.MaxPooling2D((2,2)),
    layers.Flatten(),
    layers.Dense(128, activation="relu"),
    layers.Dropout(0.5),
    layers.Dense(10, activation="softmax"),
])

# Architecture B : plus de filtres, couche dense plus petite
modele_B = keras.Sequential([
    layers.Conv2D(64, (3,3), activation="relu", input_shape=(28,28,1)),
    layers.MaxPooling2D((2,2)),
    layers.Conv2D(128, (3,3), activation="relu"),
    layers.MaxPooling2D((2,2)),
    layers.Flatten(),
    layers.Dense(64, activation="relu"),
    layers.Dropout(0.3),
    layers.Dense(10, activation="softmax"),
])

# Architecture C : plus profonde, filtres 5×5
modele_C = keras.Sequential([
    layers.Conv2D(32, (5,5), activation="relu", input_shape=(28,28,1)),
    layers.Conv2D(32, (3,3), activation="relu"),
    layers.MaxPooling2D((2,2)),
    layers.Conv2D(64, (3,3), activation="relu"),
    layers.Flatten(),
    layers.Dense(256, activation="relu"),
    layers.Dropout(0.4),
    layers.Dense(10, activation="softmax"),
])

# → Il faut entraîner les trois et comparer leur précision sur le test set.
```

#### Pourquoi c'est empirique et pas mathématique ?

Le problème vient de ce qu'on cherche : **minimiser une fonction de coût** dans un espace de milliards de paramètres. Cet espace est :

- **Non convexe** : il y a de nombreux minima locaux, pas un seul optimum global atteignable par formule
- **Très haute dimension** : un CNN avec 225 000 paramètres vit dans un espace à 225 000 dimensions — notre intuition géométrique ne s'y applique pas
- **Dépendant des données** : la meilleure architecture pour MNIST n'est pas la meilleure pour des photos de chats

```
Ce qu'on peut prouver mathématiquement :
  ✓ Si le réseau est assez grand, il peut approximer n'importe quelle fonction
    (théorème d'approximation universelle — Cybenko, 1989)
  ✓ La descente de gradient converge sous certaines conditions

Ce qu'on NE peut PAS prouver :
  ✗ Quelle architecture précise choisir
  ✗ Que telle valeur de dropout est optimale
  ✗ Qu'on a trouvé le meilleur modèle possible
```

#### Comment les praticiens font-ils en vrai ?

```python
# Méthode 1 : recherche manuelle (grid search)
# On teste toutes les combinaisons d'une grille de valeurs

configurations = [
    {"filtres": 32, "dense": 64,  "dropout": 0.3},
    {"filtres": 32, "dense": 128, "dropout": 0.5},
    {"filtres": 64, "dense": 64,  "dropout": 0.3},
    {"filtres": 64, "dense": 128, "dropout": 0.5},
]

resultats = []
for config in configurations:
    # construire, entraîner, évaluer...
    # precision = entrainer_et_evaluer(config)
    # resultats.append((config, precision))
    pass

# → Coûteux en temps de calcul !
```

```python
# Méthode 2 : recherche aléatoire (random search)
# Souvent plus efficace que la grille : on tire au hasard dans l'espace

import random

def config_aleatoire():
    return {
        "n_filtres_1"  : random.choice([16, 32, 64]),
        "n_filtres_2"  : random.choice([32, 64, 128]),
        "taille_filtre": random.choice([3, 5]),
        "n_dense"      : random.choice([64, 128, 256]),
        "dropout"      : random.uniform(0.2, 0.6),
        "learning_rate": random.choice([0.001, 0.0005, 0.0001]),
    }

# On tire 20 configurations au hasard et on garde la meilleure
for _ in range(20):
    config = config_aleatoire()
    # entrainer_et_evaluer(config)...
```

```python
# Méthode 3 : heuristiques de la communauté
# Les praticiens ont accumulé des "règles du pouce" par expérience collective :

heuristiques = {
    "taille_filtre"   : "3×3 fonctionne bien dans la plupart des cas (LeCun, 1998)",
    "nb_filtres"      : "Doubler le nombre de filtres à chaque couche (32→64→128)",
    "activation"      : "ReLU par défaut, sauf couche de sortie (softmax ou sigmoid)",
    "dropout"         : "0.5 en couche dense, 0.25 après les convolutions",
    "batch_size"      : "32 ou 64 : bon compromis vitesse/stabilité",
    "optimizer"       : "Adam par défaut, SGD+momentum pour peaufiner",
    "nb_epochs"       : "Utiliser EarlyStopping plutôt qu'un nombre fixe",
}

# Ces règles viennent de milliers d'expériences publiées,
# pas d'une démonstration mathématique.
```

#### Ce que ça implique concrètement

| Question | En algorithmique classique | En deep learning |
|---|---|---|
| "Mon algorithme est-il correct ?" | On peut le prouver | On mesure sur des données |
| "Est-ce la meilleure architecture ?" | N/A | On ne peut pas le savoir |
| "Pourquoi ça marche ?" | On peut l'expliquer | Souvent, on ne sait pas |
| "Comment l'améliorer ?" | Analyse de complexité | Essai-erreur guidé par l'expérience |

> **Conclusion :** Choisir une architecture de CNN ressemble plus à de la **cuisine** qu'à des mathématiques : on part d'une recette qui a marché pour d'autres, on l'adapte à son problème, on goûte (= on évalue), on ajuste. L'intuition et l'expérience comptent autant que la théorie.
>
> C'est pour cette raison que les grandes architectures (AlexNet, VGG, ResNet, Inception...) sont des **contributions scientifiques majeures** : elles représentent des années d'expérimentation de chercheurs qui ont trouvé ce qui fonctionne.

---

## 4. Exemple complet avec Keras sur MNIST

### 4.1 Le dataset MNIST

**MNIST** (*Modified National Institute of Standards and Technology*) est le "Hello World" du deep learning : 70 000 images de chiffres manuscrits (0 à 9), en 28×28 pixels, niveaux de gris.

```
Exemples de chiffres MNIST :
  ___     _     ___
 /   \   |_|   /   \
|     |   _|  |     |
 \___/   |_    \___/
   0      2       3
```

### 4.2 Installation

```bash
pip install tensorflow
# ou, plus léger :
pip install tensorflow-cpu
```

### 4.3 Code complet commenté

```python
# ══════════════════════════════════════════════════════
#  CNN pour reconnaître des chiffres manuscrits (MNIST)
# ══════════════════════════════════════════════════════

import numpy as np
import tensorflow as tf
from tensorflow import keras
from tensorflow.keras import layers

# ─── 1. Charger et préparer les données ───────────────

print("Chargement de MNIST...")
(X_train, y_train), (X_test, y_test) = keras.datasets.mnist.load_data()

print(f"Données d'entraînement : {X_train.shape}")  # (60000, 28, 28)
print(f"Données de test        : {X_test.shape}")   # (10000, 28, 28)
print(f"Classes                : {np.unique(y_train)}")  # 0 à 9

# Normaliser les pixels : [0, 255] → [0.0, 1.0]
X_train = X_train.astype("float32") / 255.0
X_test  = X_test.astype("float32")  / 255.0

# Ajouter la dimension "canal" (niveaux de gris = 1 canal)
# (60000, 28, 28) → (60000, 28, 28, 1)
X_train = X_train[..., np.newaxis]
X_test  = X_test[..., np.newaxis]

print(f"Forme après reshape : {X_train.shape}")  # (60000, 28, 28, 1)

# ─── 2. Visualiser quelques exemples ──────────────────

print("\nQuelques exemples du dataset :")
for i in range(5):
    print(f"  Image {i} : chiffre '{y_train[i]}'")
```

```python
# ─── 3. Construire le modèle CNN ──────────────────────

modele = keras.Sequential([
    # ── Bloc convolutif 1 ──
    # 32 filtres de taille 3×3, activation ReLU
    # input_shape = (hauteur, largeur, canaux)
    layers.Conv2D(32, kernel_size=(3, 3), activation="relu",
                  input_shape=(28, 28, 1)),
    # Réduire la résolution de moitié : 26×26 → 13×13
    layers.MaxPooling2D(pool_size=(2, 2)),

    # ── Bloc convolutif 2 ──
    # 64 filtres : détecte des motifs plus complexes
    layers.Conv2D(64, kernel_size=(3, 3), activation="relu"),
    layers.MaxPooling2D(pool_size=(2, 2)),

    # ── Aplatir en vecteur 1D ──
    layers.Flatten(),

    # ── Couche dense de classification ──
    layers.Dense(128, activation="relu"),

    # Dropout : désactive aléatoirement 50% des neurones
    # pendant l'entraînement → évite le surapprentissage
    layers.Dropout(0.5),

    # ── Couche de sortie ──
    # 10 neurones (un par chiffre 0-9)
    # Softmax : convertit en probabilités (somme = 1)
    layers.Dense(10, activation="softmax"),
])

modele.summary()
```

**Sortie de `summary()` :**
```
Model: "sequential"
_________________________________________________________________
 Layer (type)            Output Shape          Param #   
=================================================================
 conv2d (Conv2D)         (None, 26, 26, 32)    320       
 max_pooling2d           (None, 13, 13, 32)    0         
 conv2d_1 (Conv2D)       (None, 11, 11, 64)    18496     
 max_pooling2d_1         (None, 5, 5, 64)      0         
 flatten (Flatten)       (None, 1600)           0         
 dense (Dense)           (None, 128)            204928    
 dropout (Dropout)       (None, 128)            0         
 dense_1 (Dense)         (None, 10)             1290      
=================================================================
Total params: 225,034  (~225 000 paramètres seulement !)
```

> Pour comparaison, un réseau dense sur 28×28 = 784 entrées avec une couche de 128 neurones aurait déjà **100 352** paramètres rien que pour cette couche, **sans** la structure spatiale.

```python
# ─── 4. Compiler le modèle ────────────────────────────

modele.compile(
    optimizer="adam",           # Algorithme d'optimisation
    loss="sparse_categorical_crossentropy",  # Fonction de coût
    metrics=["accuracy"]        # Métrique à suivre
)
```

```python
# ─── 5. Entraîner le modèle ───────────────────────────

print("\nEntraînement...")
historique = modele.fit(
    X_train, y_train,
    batch_size=128,    # Traiter 128 images à la fois
    epochs=5,          # 5 passes sur tout le dataset
    validation_split=0.1  # 10% du train pour la validation
)
```

**Sortie pendant l'entraînement :**
```
Epoch 1/5
422/422 ━━━━━━━━━━━━━━━━━━━━ 12s  - accuracy: 0.9418 - val_accuracy: 0.9850
Epoch 2/5
422/422 ━━━━━━━━━━━━━━━━━━━━  8s  - accuracy: 0.9826 - val_accuracy: 0.9903
Epoch 3/5
422/422 ━━━━━━━━━━━━━━━━━━━━  8s  - accuracy: 0.9862 - val_accuracy: 0.9910
Epoch 4/5
422/422 ━━━━━━━━━━━━━━━━━━━━  8s  - accuracy: 0.9884 - val_accuracy: 0.9920
Epoch 5/5
422/422 ━━━━━━━━━━━━━━━━━━━━  8s  - accuracy: 0.9896 - val_accuracy: 0.9930
```

```python
# ─── 6. Évaluer sur les données de test ───────────────

perte, precision = modele.evaluate(X_test, y_test, verbose=0)
print(f"\nPrécision sur le test set : {precision:.2%}")
# → ~99% de précision sur 10 000 images jamais vues !
```

```python
# ─── 7. Faire des prédictions ─────────────────────────

# Prédire sur les 5 premières images de test
predictions = modele.predict(X_test[:5])

print("\nPrédictions :")
for i in range(5):
    # predictions[i] = tableau de 10 probabilités (une par classe)
    proba_max = np.max(predictions[i])
    classe    = np.argmax(predictions[i])
    vraie     = y_test[i]
    ok = "✓" if classe == vraie else "✗"
    print(f"  Image {i} : prédit={classe} ({proba_max:.1%}) | vrai={vraie} {ok}")
```

**Sortie :**
```
Prédictions :
  Image 0 : prédit=7 (100.0%) | vrai=7 ✓
  Image 1 : prédit=2 (100.0%) | vrai=2 ✓
  Image 2 : prédit=1 (100.0%) | vrai=1 ✓
  Image 3 : prédit=0 (99.9%)  | vrai=0 ✓
  Image 4 : prédit=4 (100.0%) | vrai=4 ✓
```

### 4.4 Analyser les erreurs

```python
# Trouver les images mal classées
y_pred = np.argmax(modele.predict(X_test), axis=1)
erreurs = np.where(y_pred != y_test)[0]

print(f"Nombre d'erreurs : {len(erreurs)} / {len(y_test)}")
print(f"Précision : {1 - len(erreurs)/len(y_test):.2%}")

print("\nQuelques erreurs :")
for idx in erreurs[:5]:
    print(f"  Image {idx:5d} : prédit={y_pred[idx]}, vrai={y_test[idx]}")
```

### 4.5 Sauvegarder et réutiliser le modèle

```python
# Sauvegarder
modele.save("mnist_cnn.keras")
print("Modèle sauvegardé !")

# Charger plus tard
modele_charge = keras.models.load_model("mnist_cnn.keras")

# Utiliser sur une image quelconque
def predire_chiffre(image_28x28):
    """
    Prédit le chiffre dans une image 28×28 pixels.
    image_28x28 : tableau numpy (28, 28) avec valeurs 0-255
    """
    img = image_28x28.astype("float32") / 255.0
    img = img.reshape(1, 28, 28, 1)  # Ajouter dimensions batch et canal
    probas = modele_charge.predict(img, verbose=0)[0]
    return np.argmax(probas), probas

# Exemple avec la première image de test
chiffre, probas = predire_chiffre(X_test[0].squeeze() * 255)
print(f"Chiffre prédit : {chiffre}")
print(f"Probabilités : {[f'{p:.2%}' for p in probas]}")
```

---

## 5. Comprendre ce que le réseau a appris

### 5.1 Visualiser les filtres de la première couche

```python
# Récupérer les poids de la première couche Conv2D
premiere_conv = modele.layers[0]
filtres, biais = premiere_conv.get_weights()

print(f"Forme des filtres : {filtres.shape}")
# (3, 3, 1, 32) → 32 filtres de taille 3×3 avec 1 canal

print("\nFiltre n°0 (un des 32 filtres appris) :")
print(filtres[:, :, 0, 0].round(2))

print("\nFiltre n°1 :")
print(filtres[:, :, 0, 1].round(2))
```

**Sortie typique :**
```
Filtre n°0 :
[[-0.06  0.12 -0.08]
 [-0.27  0.54 -0.31]
 [-0.05  0.14 -0.07]]
# ↑ ressemble à un détecteur de lignes verticales

Filtre n°1 :
[[-0.08 -0.28 -0.06]
 [ 0.11  0.52  0.14]
 [-0.09 -0.25 -0.07]]
# ↑ ressemble à un détecteur de lignes horizontales
```

### 5.2 Visualiser les cartes d'activation

```python
import tensorflow as tf

# Créer un modèle intermédiaire qui retourne les sorties après Conv2D
modele_activation = keras.Model(
    inputs=modele.inputs,
    outputs=modele.layers[0].output  # sortie de la 1ère couche
)

# Passer une image et récupérer les activations
image_test = X_test[0:1]  # le "7" du dataset de test
activations = modele_activation.predict(image_test, verbose=0)

print(f"Forme des activations : {activations.shape}")
# (1, 26, 26, 32) → 32 cartes 26×26

print("\nActivation maximale par filtre :")
for i in range(8):  # Afficher les 8 premiers filtres
    max_act = np.max(activations[0, :, :, i])
    print(f"  Filtre {i:2d} : activation max = {max_act:.2f}")
```

### 5.3 Tester avec une image dessinée à la main

```python
# Créer une image "3" artisanale en 28×28
def creer_chiffre_3():
    """Crée un '3' grossier en 28×28 pixels."""
    img = np.zeros((28, 28))
    # Barre du haut
    img[5, 8:20] = 255
    # Barre du milieu
    img[14, 8:20] = 255
    # Barre du bas
    img[22, 8:20] = 255
    # Branche droite haute
    img[5:14, 19] = 255
    # Branche droite bas
    img[14:23, 19] = 255
    return img

img_3 = creer_chiffre_3()
chiffre, probas = predire_chiffre(img_3)
print(f"Chiffre prédit : {chiffre}")
print("Probabilités par classe :")
for c, p in enumerate(probas):
    barre = "█" * int(p * 30)
    print(f"  {c} : {barre} {p:.1%}")
```

---

## 6. Résumé et perspectives

### 6.1 Ce qu'on a vu

```
┌──────────────────────────────────────────────────────────────┐
│                      RÉSUMÉ — CNN                            │
├──────────────────────────────────────────────────────────────┤
│                                                              │
│  Problème : les images sont grandes et structurées           │
│  → Un réseau dense est trop lourd et ignore la spatialité    │
│                                                              │
│  Solution CNN :                                              │
│    Conv2D     → filtre glissant, détecte des motifs locaux   │
│    ReLU       → activation non-linéaire (max(0,x))           │
│    MaxPooling → sous-échantillonnage, invariance au décalage │
│    Flatten    → aplatir pour la classification finale        │
│    Dense      → classification                               │
│    Softmax    → probabilités par classe                      │
│                                                              │
│  Propriétés clés :                                           │
│    ✓ Partage des poids (même filtre partout)                 │
│    ✓ Hiérarchie de représentations                           │
│    ✓ Beaucoup moins de paramètres qu'un réseau dense         │
│    ✓ ~99% sur MNIST avec seulement 225 000 paramètres        │
│                                                              │
└──────────────────────────────────────────────────────────────┘
```

### 6.2 Au-delà de MNIST

Les mêmes principes s'appliquent à des problèmes bien plus complexes :

| Application | Dataset | Architecture | Précision |
|---|---|---|---|
| Chiffres manuscrits | MNIST | CNN simple | ~99% |
| Objets courants | CIFAR-10 | CNN + augmentation | ~95% |
| 1000 catégories | ImageNet | ResNet, VGG | ~96% |
| Visages | LFW | FaceNet | ~99.6% |
| Détection d'objets | COCO | YOLO, Faster-RCNN | — |

### 6.3 Comparaison des approches vues en cours

| | k-NN | Perceptron / MLP | CNN |
|---|---|---|---|
| **Type de données** | Quelconque | Vecteurs | Images, séries |
| **Entraînement** | Aucun | Rapide | Long (GPU utile) |
| **Paramètres** | 0 | Peu | Beaucoup |
| **Images** | Naïf | Perd la structure | Parfait |
| **Interprétabilité** | Bonne | Moyenne | Faible |

### 6.4 Pour aller plus loin

```python
# Tester un vrai dataset couleur : CIFAR-10
(X_train, y_train), (X_test, y_test) = keras.datasets.cifar10.load_data()
# 10 classes : avion, voiture, oiseau, chat, cerf,
#              chien, grenouille, cheval, bateau, camion
# Images 32×32 pixels en couleur (3 canaux RGB)
print(X_train.shape)  # (50000, 32, 32, 3)

classes = ['avion','voiture','oiseau','chat','cerf',
           'chien','grenouille','cheval','bateau','camion']
```

---

*Cours NSI — Terminale — Réseaux de neurones convolutifs*  
*Licence : Creative Commons BY-SA 4.0*
