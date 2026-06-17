# Histoire de l'intelligence artificielle : connectionnisme et logique symbolique

> **Niveau :** Terminale NSI — culture numérique et histoire de l'informatique  
> **Thème :** Histoire et enjeux de l'IA  
> **Prérequis :** Notions d'algorithme, de perceptron, de base de données

---

## Sommaire

1. [Deux grandes visions de l'intelligence artificielle](#1-deux-grandes-visions-de-lintelligence-artificielle)
2. [L'approche symbolique : raisonner avec des règles](#2-lapproche-symbolique--raisonner-avec-des-règles)
3. [Prolog : programmer avec la logique](#3-prolog--programmer-avec-la-logique)
4. [L'approche connexionniste : apprendre par l'exemple](#4-lapproche-connexionniste--apprendre-par-lexemple)
5. [La guerre des paradigmes et les hivers de l'IA](#5-la-guerre-des-paradigmes-et-les-hivers-de-lia)
6. [Le renouveau du connectionnisme (2006–aujourd'hui)](#6-le-renouveau-du-connectionnisme-2006aujourdhui)
7. [Neurosymbolique : vers une synthèse ?](#7-neurosymbolique--vers-une-synthèse-)
8. [Frise chronologique](#8-frise-chronologique)

---

## 1. Deux grandes visions de l'intelligence artificielle

Depuis les années 1950, les chercheurs en IA se sont divisés en deux camps radicalement opposés sur une question fondamentale :

> **Comment reproduire l'intelligence ?**

```
┌─────────────────────────────────┬────────────────────────────────┐
│     APPROCHE SYMBOLIQUE         │    APPROCHE CONNEXIONNISTE     │
│       (GOFAI / logique)         │       (réseaux de neurones)    │
├─────────────────────────────────┼────────────────────────────────┤
│ L'intelligence = manipulation   │ L'intelligence = émergence     │
│ de symboles selon des règles    │ de connexions massives         │
│                                 │                                │
│ "Un cerveau est une machine     │ "L'intelligence n'est pas      │
│  à raisonner sur des faits."    │  dans les règles, elle naît    │
│                                 │  des connexions entre neurones"│
│ → Prolog, arbres de décision,   │ → Perceptrons, réseaux de      │
│   systèmes experts, LISP        │   neurones, deep learning      │
│                                 │                                │
│ 📖 Représentation explicite     │ 🧠 Représentation distribuée   │
│ ✓ Logique, vérifiable           │ ✓ Apprend des données          │
│ ✗ Fragile hors du domaine       │ ✗ Boîte noire, peu explicable  │
└─────────────────────────────────┴────────────────────────────────┘
```

Ces deux visions ont alterné domination et disgrâce au fil des décennies. Comprendre leur histoire, c'est comprendre pourquoi l'IA d'aujourd'hui est ce qu'elle est.

---

## 2. L'approche symbolique : raisonner avec des règles

### 2.1 Les fondements : logique et langage

L'approche symbolique repose sur une idée philosophique ancienne : penser, c'est **manipuler des symboles selon des règles**. Cette idée remonte à Leibniz (XVIIe siècle) qui rêvait d'une *calculus ratiocinator* — une machine à calculer les raisonnements.

Au XIXe siècle, **George Boole** (1815–1864) formalise la logique en algèbre, posant les bases de toute l'informatique. En 1936, **Alan Turing** montre qu'une machine universelle peut simuler tout raisonnement formel.

### 2.2 Naissance de l'IA symbolique (1956)

Le terme "Intelligence Artificielle" est inventé lors de la **conférence de Dartmouth** en 1956, organisée par **John McCarthy**, **Marvin Minsky**, **Claude Shannon** et d'autres. Leur hypothèse de travail :

> *"Every aspect of learning or any other feature of intelligence can in principle be so precisely described that a machine can be made to simulate it."*

McCarthy invente **LISP** (1958), premier langage de l'IA symbolique, toujours utilisé aujourd'hui. Newell et Simon créent le **General Problem Solver** (GPS, 1957), censé résoudre tout problème formulable en termes de moyens et de buts.

### 2.3 Les systèmes experts (années 1970–1980)

Un **système expert** encode la connaissance d'un domaine sous forme de règles `SI ... ALORS ...` et d'une **base de faits**.

```
Base de faits :
  fièvre(patient_jean).
  toux(patient_jean).
  difficultés_respiration(patient_jean).

Règles :
  SI fièvre ET toux ET difficultés_respiration
  ALORS grippe_probable.

Moteur d'inférence :
  jean a de la fièvre ✓
  jean a de la toux ✓
  jean a des difficultés respiratoires ✓
  → CONCLUSION : jean a probablement la grippe.
```

**Exemples historiques :**
- **MYCIN** (Stanford, 1976) : diagnostic de maladies infectieuses du sang. Performances équivalentes à des médecins experts sur son domaine.
- **DENDRAL** (Stanford, 1965) : identification de molécules chimiques.
- **XCON** (DEC, 1980) : configuration de commandes d'ordinateurs. Économise 40 millions de dollars par an à Digital Equipment Corporation.

### 2.4 Forces et limites de l'approche symbolique

**Points forts :**
- Raisonnement **vérifiable** et **explicable** pas à pas
- Fonctionne très bien dans des **domaines bornés et formalisés** (chess, jeux, chimie)
- Pas besoin de données massives

**Limites fondamentales :**
- **Acquisition des connaissances** (*knowledge bottleneck*) : il faut des experts humains pour encoder chaque règle. C'est coûteux, lent et incomplet.
- **Fragilité** : une règle non prévue fait échouer le système. Le monde réel est plein d'exceptions.
- **Sens commun** impossible à encoder : on ne peut pas mettre en règles le fait que "l'eau mouille" ou que "les voitures ne volent pas".
- **Apprentissage** : ces systèmes n'apprennent pas. Il faut les reprogrammer.

> **Le problème du cadre** (*frame problem*, McCarthy & Hayes, 1969) : comment représenter ce qui *ne change pas* quand quelque chose se passe ? Si je déplace une table, le café dessus bouge aussi. L'IA symbolique doit le spécifier explicitement. Pour un humain, c'est évident. Ce problème n'a jamais été vraiment résolu.

---

## 3. Prolog : programmer avec la logique

### 3.1 Présentation

**Prolog** (*PROgramming in LOGic*, 1972) est inventé par Alain Colmerauer à Marseille et Robert Kowalski à Édimbourg. C'est un langage de programmation logique dans lequel on déclare des **faits** et des **règles**, et le moteur **cherche automatiquement** si une conclusion est vraie.

En Prolog, on ne dit pas *comment* calculer. On dit *ce qui est vrai*.

### 3.2 Syntaxe de base

```prolog
% ── FAITS ──────────────────────────────────────────
% Syntaxe : prédicat(arguments).

humain(socrate).
humain(platon).
mortel(zeus).     % Zeus est mortel selon le mythe

parent(tom, bob).    % tom est parent de bob
parent(tom, liz).
parent(bob, ann).
parent(bob, pat).

% ── RÈGLES ──────────────────────────────────────────
% Syntaxe : tete :- corps.  ("tete si corps")

% Tout humain est mortel
mortel(X) :- humain(X).

% X est grand-parent de Z si X est parent de Y et Y est parent de Z
grand_parent(X, Z) :- parent(X, Y), parent(Y, Z).

% X est ancêtre de Y si X est parent de Y (cas de base)
ancetre(X, Y) :- parent(X, Y).
% X est ancêtre de Y si X est parent de quelqu'un qui est ancêtre de Y (récursion)
ancetre(X, Y) :- parent(X, Z), ancetre(Z, Y).
```

```prolog
% ── REQUÊTES ────────────────────────────────────────
% On pose des questions avec ?-

?- mortel(socrate).
% → true.   (car humain(socrate) et mortel(X) :- humain(X))

?- mortel(X).
% → X = socrate ;
%   X = platon ;
%   X = zeus.

?- grand_parent(tom, ann).
% → true.   (tom→bob→ann)

?- grand_parent(tom, X).
% → X = ann ;
%   X = pat.

?- ancetre(tom, X).
% → X = bob ; X = liz ; X = ann ; X = pat.
```

### 3.3 Un exemple plus élaboré : base de connaissances médicale

```prolog
% ── Symptômes ──
symptome(jean, fièvre).
symptome(jean, toux).
symptome(jean, courbatures).
symptome(marie, gorge_rouge).
symptome(marie, fièvre).
symptome(pierre, nez_qui_coule).
symptome(pierre, yeux_rouges).

% ── Règles de diagnostic ──
grippe(Patient) :-
    symptome(Patient, fièvre),
    symptome(Patient, toux),
    symptome(Patient, courbatures).

angine(Patient) :-
    symptome(Patient, gorge_rouge),
    symptome(Patient, fièvre).

rhume(Patient) :-
    symptome(Patient, nez_qui_coule),
    \+ symptome(Patient, fièvre).    % \+ = NON logique

allergie(Patient) :-
    symptome(Patient, nez_qui_coule),
    symptome(Patient, yeux_rouges),
    \+ symptome(Patient, fièvre).

% ── Requêtes ──
?- grippe(jean).      % → true
?- grippe(marie).     % → false
?- angine(marie).     % → true
?- allergie(pierre).  % → true

?- grippe(X).         % → X = jean
?- diagnostic(X) :- grippe(X) ; angine(X) ; allergie(X) ; rhume(X).
?- diagnostic(jean).  % → true (grippe)
```

### 3.4 Simulation de Prolog en Python

Pour comprendre comment fonctionne un moteur d'inférence, on peut en simuler un simple en Python :

```python
# ── Simulation d'un moteur d'inférence en Python ──

class BaseDeConnaissances:
    """
    Un mini-Prolog en Python.
    Supporte les faits simples et les règles SI→ALORS.
    """
    
    def __init__(self):
        self.faits = set()   # ensemble de tuples (prédicat, *args)
        self.regles = []     # liste de (conclusion, [conditions])
    
    def ajouter_fait(self, predicat, *args):
        """Ajoute un fait à la base."""
        self.faits.add((predicat,) + args)
    
    def ajouter_regle(self, conclusion, conditions):
        """
        Ajoute une règle : conclusion ← conditions.
        conclusion  : tuple (prédicat, *args)
        conditions  : liste de tuples
        """
        self.regles.append((conclusion, conditions))
    
    def est_vrai(self, predicat, *args):
        """Vérifie si un fait est vrai (directement ou par règle)."""
        fait = (predicat,) + args
        
        # Vérification directe
        if fait in self.faits:
            return True
        
        # Application des règles
        for conclusion, conditions in self.regles:
            if conclusion[0] == predicat and len(conclusion) == len(fait):
                # Tenter une correspondance (matching simplifié)
                correspondance = {}
                if self._matcher(conclusion, fait, correspondance):
                    # Vérifier toutes les conditions avec la substitution
                    if all(self.est_vrai(
                        cond[0],
                        *[correspondance.get(a, a) for a in cond[1:]]
                    ) for cond in conditions):
                        return True
        return False
    
    def _matcher(self, patron, fait, env):
        """Fait correspondre un patron à un fait (variables en majuscule)."""
        if len(patron) != len(fait):
            return False
        for p, f in zip(patron, fait):
            if isinstance(p, str) and p[0].isupper():  # variable
                if p in env and env[p] != f:
                    return False
                env[p] = f
            elif p != f:
                return False
        return True


# ── Exemple : parenté ──
bc = BaseDeConnaissances()

# Faits
bc.ajouter_fait("humain", "socrate")
bc.ajouter_fait("humain", "platon")
bc.ajouter_fait("parent", "tom", "bob")
bc.ajouter_fait("parent", "tom", "liz")
bc.ajouter_fait("parent", "bob", "ann")

# Règles
bc.ajouter_regle(
    ("mortel", "X"),          # conclusion
    [("humain", "X")]         # conditions
)

# Requêtes
print(bc.est_vrai("mortel", "socrate"))   # True
print(bc.est_vrai("mortel", "zeus"))      # False
print(bc.est_vrai("parent", "tom", "bob"))  # True
```

### 3.5 Pourquoi Prolog est fascinant (et pourquoi il a échoué à dominer)

**Fascinant :**
- Le moteur cherche **automatiquement** comment prouver quelque chose — c'est de la résolution de problèmes automatique
- On peut faire de la **programmation par contraintes**, des **bases de données logiques**, des **parseurs de langage naturel**
- Il est toujours utilisé dans des domaines spécialisés (traitement du langage, vérification formelle, planification en robotique)

**Limites :**
- Difficile à passer à l'échelle (la recherche explose en combinatoire)
- Toujours besoin d'écrire les règles à la main
- Mauvais sur les tâches perceptuelles (images, sons)
- **Premier hiver de l'IA** : en 1987, l'effondrement du marché des systèmes experts met fin à une décennie d'euphorie

---

## 4. L'approche connexionniste : apprendre par l'exemple

### 4.1 L'inspiration biologique

Parallèlement aux symbolistes, une autre école pensait que l'intelligence ne vient pas de règles explicites, mais de l'**organisation de millions de connexions simples**, comme dans le cerveau.

En 1943, **Warren McCulloch** (neurophysiologiste) et **Walter Pitts** (mathématicien) publient *"A Logical Calculus of Ideas Immanent in Nervous Activity"* : le premier modèle formel du neurone artificiel.

### 4.2 Chronologie du connectionnisme

#### 1957 — Le perceptron de Rosenblatt

**Frank Rosenblatt** (psychologue, Cornell) invente le **Perceptron** : le premier algorithme d'apprentissage automatique qui *converge prouvablement* si les données sont linéairement séparables.

L'enthousiasme est immense. Le New York Times titre :
> *"New Navy Device Learns by Doing — Psychologist Shows Embryo of Computer Designed to Read and Grow Wiser"* (1958)

```python
# Le perceptron original de Rosenblatt (simplifié)
# Voir le cours dédié pour l'implémentation complète
import random

def perceptron_rosenblatt(donnees, n_iter=100, eta=0.1):
    """Algorithme d'apprentissage du perceptron (Rosenblatt, 1957)."""
    n = len(donnees[0][0])
    poids = [0.0] * n
    biais = 0.0
    
    for _ in range(n_iter):
        for x, y in donnees:
            z = sum(w*xi for w, xi in zip(poids, x)) + biais
            pred = 1 if z >= 0 else 0
            err = y - pred
            poids = [w + eta*err*xi for w, xi in zip(poids, x)]
            biais += eta * err
    
    return poids, biais
```

#### 1969 — Le coup fatal de Minsky et Papert

**Marvin Minsky** et **Seymour Papert** publient *"Perceptrons"* (MIT Press), un livre qui démontre mathématiquement que le perceptron **ne peut pas résoudre XOR** (et plus généralement aucun problème non linéairement séparable). Ils en concluent — à tort, rétrospectivement — que les réseaux de neurones sont une voie sans issue.

Ce livre **coupe les financements** de la recherche en réseaux de neurones pendant plus d'une décennie. Premier **hiver du connexionnisme**.

#### 1986 — La rétropropagation relance tout

**David Rumelhart**, **Geoffrey Hinton** et **Ronald Williams** popularisent la **rétropropagation du gradient** (*backpropagation*), qui permet d'entraîner des réseaux à **plusieurs couches** (les fameux MLP, Multi-Layer Perceptrons).

```
Idée clé de la rétropropagation :
Pour ajuster les poids de la 1ère couche,
il faut savoir comment chaque poids contribue
à l'erreur finale.

→ On calcule l'erreur à la sortie
→ On la "propage" vers l'arrière couche par couche
→ On utilise la règle de la chaîne (dérivées)

C'est la même règle wᵢ ← wᵢ + η·∂L/∂wᵢ
mais ∂L/∂wᵢ est calculé automatiquement.
```

L'enthousiasme revient. Mais à la fin des années 1990, les **Support Vector Machines** (SVM) et d'autres méthodes statistiques donnent de meilleurs résultats avec moins de données. Deuxième hiver pour les réseaux de neurones.

---

## 5. La guerre des paradigmes et les hivers de l'IA

### 5.1 Chronologie des alternances

```
1956 ─── Conférence de Dartmouth : naissance de l'IA symbolique
          Optimisme total ("L'IA va tout résoudre en 20 ans")
    │
1957 ─── Perceptron de Rosenblatt (connexionnisme)
    │
1966 ─── Rapport ALPAC : les traductions automatiques sont mauvaises
1969 ─── Minsky & Papert : critique du perceptron
    │
1974 ─── ████ PREMIER HIVER DE L'IA ████
          Coupes drastiques des financements (USA, UK)
    │
1980 ─── Renaissance des systèmes experts (XCON, MYCIN...)
          Marché de l'IA : 400 millions de dollars en 1984
    │
1987 ─── Effondrement du marché des systèmes experts
    │
1987 ─── ████ DEUXIÈME HIVER DE L'IA ████
    │
1986 ─── Backpropagation (Rumelhart, Hinton, Williams)
1989 ─── LeCun : CNN pour la reconnaissance de chiffres (Bell Labs)
    │
1997 ─── Deep Blue bat Kasparov aux échecs (IBM) — IA symbolique
1998 ─── LeCun : LeNet-5, premier CNN pratique
    │
2000 ─── Domination des SVM et méthodes à noyaux
    │
2006 ─── Hinton : "Deep Belief Networks" — renaissance du deep learning
    │
2012 ─── AlexNet remporte ImageNet avec 26% d'écart sur le 2ème
          → Rupture technologique. Le deep learning domine tout.
    │
2016 ─── AlphaGo bat Lee Sedol au Go (DeepMind) — hybride
2017 ─── Transformers ("Attention is All You Need")
2022 ─── ChatGPT : les LLM deviennent grand public
    │
Aujourd'hui
```

### 5.2 Pourquoi ces "hivers" ?

Les hivers de l'IA suivent un schéma récurrent :

```
1. Percée technique remarquable
         ↓
2. Promesses extravagantes ("l'IA va dépasser l'humain dans 5 ans")
         ↓
3. Les financeurs attendent des résultats
         ↓
4. Les limites techniques émergent
         ↓
5. Désillusion → coupes de financements → hiver
         ↓
6. Recherche discrète dans les universités
         ↓
7. Nouvelle percée → retour à l'étape 1
```

**Premier hiver (1974–1980) :** Les promesses de traduction automatique et de compréhension du langage ne se réalisent pas. La puissance de calcul est trop faible.

**Deuxième hiver (1987–1993) :** Les systèmes experts sont trop coûteux à maintenir, trop fragiles hors de leur domaine. Les ordinateurs Lisp (matériel spécialisé) s'effondrent face aux PC. La backpropagation n'est pas encore assez puissante (données insuffisantes, calcul trop lent).

### 5.3 Le débat intellectuel sous-jacent

Au cœur de la querelle symbolique/connexionniste se trouve une question philosophique profonde :

> **Qu'est-ce que penser ?**

**Côté symbolique (Fodor, Pylyshyn, Newell, Simon) :**
> La pensée est **formelle** : opérer sur des représentations structurées (comme des phrases). C'est ce que fait le cerveau, ce que font les ordinateurs, et c'est pourquoi on peut les programmer pour penser.
> 
> → *"Cognition as computation"*

**Côté connexionniste (Rumelhart, McClelland, Hinton) :**
> La pensée est **émergente** : elle naît de millions de connexions faibles, pas de règles explicites. Vous ne pensez pas en manipulant des symboles — vous pensez parce que des milliards de neurones s'activent ensemble.
>
> → *"Le tout est plus que la somme de ses parties"*

```python
# Cette opposition se retrouve dans les types de problèmes :

# SYMBOLIQUE : facile pour les humains, difficile pour les machines
# (mais Prolog s'en sort bien !)
regles_syllogisme = {
    "Tout humain est mortel" : ("humain", "mortel"),
    "Socrate est humain"     : ("socrate", "humain"),
}
# → Donc Socrate est mortel : trivial en Prolog, trivial pour nous.

# CONNEXIONNISTE : difficile pour les humains à formaliser,
# facile pour les CNN !
# "Reconnais un chat dans une photo"
# → Impossible à mettre en règles.
# → Un CNN le fait avec 99% de précision.

# PROBLÈME INVERSE : les machines symboliques échouent sur
# ce qui est trivial pour nous ("c'est un chat")
# et les humains échouent à formaliser ce qu'ils savent faire
# ("comment reconnais-tu un chat ?")
```

---

## 6. Le renouveau du connectionnisme (2006–aujourd'hui)

### 6.1 Hinton et les "Deep Belief Networks" (2006)

En 2006, **Geoffrey Hinton** publie un article dans *Science* montrant qu'on peut entraîner des réseaux profonds (nombreuses couches) à l'aide d'une technique de pré-entraînement non supervisé. C'est le début du **deep learning**.

Hinton rebaptise le domaine pour lui donner une nouvelle image : au lieu de "réseaux de neurones", on dit désormais **"apprentissage profond"** (*deep learning*).

### 6.2 AlexNet et la rupture d'ImageNet (2012)

En 2012, **Alex Krizhevsky**, **Ilya Sutskever** et **Geoffrey Hinton** présentent **AlexNet** au concours ImageNet (classification de 1,2 million d'images en 1000 catégories).

```
Résultats du concours ImageNet 2012 :
  2ème place (méthodes classiques) : 26.2% d'erreur
  1ère place (AlexNet, CNN)        : 15.3% d'erreur
                                     ─────────────────
                                     Écart de 10.9 points !
```

**Ce qui a rendu AlexNet possible :**
1. **GPU** : Krizhevsky entraîne son réseau sur deux GTX 580 (jeux vidéo !)
2. **Big Data** : ImageNet, 1,2 million d'images étiquetées
3. **ReLU** : fonction d'activation simple et efficace
4. **Dropout** : régularisation qui évite le surapprentissage

```python
# La révolution AlexNet en quelques chiffres :
alexnet = {
    "annee": 2012,
    "couches": 8,
    "parametres": 60_000_000,
    "donnees_entrainement": 1_200_000,
    "gpu": "2x NVIDIA GTX 580",
    "temps_entrainement": "5-6 jours",
    "erreur_top5": 0.153,   # 15.3%
}
```

### 6.3 Les grandes étapes depuis 2012

| Année | Événement | Signification |
|---|---|---|
| 2013 | Word2Vec (Google) | Les mots = vecteurs dans un espace sémantique |
| 2014 | GAN (Goodfellow) | Générer des images réalistes |
| 2015 | ResNet (152 couches, Microsoft) | Réseaux très profonds |
| 2016 | AlphaGo bat Lee Sedol | Le jeu de Go résolu (combinaison DL + Monte Carlo) |
| 2017 | Transformers (Google) | Révolution en NLP |
| 2018 | BERT, GPT-1 | Compréhension du langage à grande échelle |
| 2020 | GPT-3 (175 milliards de paramètres) | Génération de texte bluffante |
| 2022 | ChatGPT, Stable Diffusion | IA grand public |
| 2023 | GPT-4, Gemini, Claude | Modèles multimodaux |

### 6.4 Geoffrey Hinton, Yann LeCun, Yoshua Bengio

Les trois "parrains du deep learning" ont reçu le **Prix Turing 2018** (l'équivalent du Nobel en informatique) pour leurs travaux :

- **Geoffrey Hinton** (Toronto/Google Brain) : backprop, RBM, deep belief networks
- **Yann LeCun** (NYU/Meta) : CNN, LeNet, MNIST
- **Yoshua Bengio** (Montréal) : RNN, attention, GANs

```
"Nous avons tous les trois cru aux réseaux de neurones quand
personne n'y croyait. Nous avons continué à travailler pendant
les hivers de l'IA. Et nous avons eu raison d'attendre."
— Yoshua Bengio, 2018
```

---

## 7. Neurosymbolique : vers une synthèse ?

### 7.1 Les limites actuelles du deep learning

Malgré ses succès spectaculaires, le deep learning souffre de limites que l'approche symbolique n'a pas :

```python
# Exemple 1 : Robustesse
# Un CNN entraîné sur MNIST peut être trompé par un bruit imperceptible
# (attaque adversariale)

import numpy as np

def attaque_adversariale_simple(image, epsilon=0.1):
    """
    Ajoute un bruit minimal qui trompe le réseau.
    L'image résultante est visuellement identique pour un humain.
    (Goodfellow et al., 2014 — FGSM)
    """
    # En pratique, on calcule le gradient de la perte par rapport à l'image
    # et on ajoute un tout petit bruit dans cette direction
    bruit = epsilon * np.sign(np.random.randn(*image.shape))
    image_perturbee = np.clip(image + bruit, 0, 1)
    return image_perturbee

# Un humain voit toujours un "7"
# Mais le CNN peut voir un "3" avec 99% de confiance !
```

```python
# Exemple 2 : Généralisation hors distribution
# Un CNN entraîné sur des photos de chats normaux
# peut échouer sur un dessin de chat ou une photo de nuit

# Un humain : "c'est clairement un chat, même mal dessiné"
# CNN     : "je ne reconnais pas ce pattern dans mes données"

# Exemple 3 : Raisonnement
# GPT-4 peut écrire de la poésie mais parfois
# échoue sur des questions logiques simples :
question = "Si tous les blurks sont des flurps, et Joe est un blurk, Joe est-il un flurp ?"
# → Un système Prolog répond instantanément : OUI
# → Un LLM peut se tromper si le mot est inhabituel
```

### 7.2 Vers une IA hybride

De nombreux chercheurs pensent que l'avenir de l'IA est **neurosymbolique** : combiner la puissance de représentation des réseaux de neurones avec la rigueur logique des systèmes symboliques.

```
Neurosymbolique = Perception connexionniste + Raisonnement symbolique

Exemple : AlphaGo (DeepMind, 2016)
  → CNN pour évaluer les positions (comme un joueur expert perçoit l'échiquier)
  → Monte Carlo Tree Search pour raisonner sur les coups futurs
  → Apprentissage par renforcement pour s'améliorer
```

**Quelques approches actuelles :**

```python
# ── Neuro-Symbolic Concept Learner (MIT, 2019) ──
# Utilise un CNN pour percevoir les objets dans une scène
# et un module logique pour raisonner dessus
# "Est-ce qu'il y a un cube rouge à gauche d'une sphère bleue ?"
# → CNN : identifie les objets et leurs propriétés
# → Prolog : exécute la requête logique

# ── Logic Tensor Networks ──
# Encode des contraintes logiques comme des opérations
# différentiables dans un réseau de neurones
# → On peut entraîner un réseau à respecter des règles

# ── LLM + outils symboliques ──
# ChatGPT/Claude + calculatrice, interpréteur Python, moteur de règles
# → Le LLM raisonne en langage naturel et délègue les calculs exacts
#    à des outils symboliques fiables
exemple = {
    "question": "Calcule l'intégrale de x² de 0 à 3",
    "LLM": "comprend la question, formule le calcul à effectuer",
    "Python": "effectue le calcul exact : sympy.integrate(x**2, (x, 0, 3)) = 9",
    "LLM": "explique le résultat en langage naturel",
}
```

### 7.3 Le débat philosophique continue

```
Gary Marcus (psychologue cognitif, sceptique du DL pur) :
  "Le deep learning ne comprend pas. Il reconnaît des patterns.
   Pour une vraie IA, il faut intégrer du raisonnement symbolique."

Yann LeCun (Meta AI, défenseur du DL) :
  "Les réseaux du futur intégreront le raisonnement de manière
   différente des vieux systèmes symboliques. Pas besoin de Prolog."

Yoshua Bengio :
  "On a besoin d'apprentissage de représentations de haut niveau,
   de causalité, de raisonnement systématique. C'est une synthèse
   que nous devons construire."
```

---

## 8. Frise chronologique

```
━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━

1843  Ada Lovelace : premier algorithme (machine d'Analytical Engine de Babbage)
1854  Boole : algèbre de la logique
1936  Turing : machine universelle, calculabilité
1943  McCulloch & Pitts : premier neurone formel
1950  Turing : "Computing Machinery and Intelligence" — test de Turing
━━━━━━━━━━━━━━━━━━━━━━━━━ 1956 — Naissance de l'IA (Dartmouth) ━━━━━━━━━
1957  Rosenblatt : Perceptron                    [CONNEXIONNISTE]
1958  McCarthy : LISP                            [SYMBOLIQUE]
1965  DENDRAL (Stanford)                         [SYMBOLIQUE]
━━━━━━━━━━━━━━━━━━━━━━━━━ 1969 — Minsky & Papert ━━━━━━━━━━━━━━━━━━━━━━━
1972  Prolog (Colmerauer, Marseille)             [SYMBOLIQUE]
━━━━━━━━━━━━━━━━━━━━━━━━━ 1974 — 1er HIVER DE L'IA ━━━━━━━━━━━━━━━━━━━━
1976  MYCIN (Stanford)                           [SYMBOLIQUE]
1980  XCON (DEC)                                 [SYMBOLIQUE]
1982  Réseau de Hopfield                         [CONNEXIONNISTE]
1986  Backpropagation (Rumelhart, Hinton)        [CONNEXIONNISTE]
━━━━━━━━━━━━━━━━━━━━━━━━━ 1987 — 2ème HIVER DE L'IA ━━━━━━━━━━━━━━━━━━━
1989  LeNet (LeCun, Bell Labs)                  [CONNEXIONNISTE]
1997  Deep Blue bat Kasparov (IBM)              [SYMBOLIQUE]
1998  LeNet-5, base MNIST                       [CONNEXIONNISTE]
2006  Deep Belief Networks (Hinton)             [CONNEXIONNISTE]
━━━━━━━━━━━━━━━━━━━━━━━━━ 2012 — RÉVOLUTION ALEXNET ━━━━━━━━━━━━━━━━━━━
2014  GAN (Goodfellow)                          [CONNEXIONNISTE]
2016  AlphaGo (DeepMind)                        [HYBRIDE]
2017  Transformers (Vaswani et al.)             [CONNEXIONNISTE]
2018  Prix Turing → Hinton, LeCun, Bengio
2022  ChatGPT                                   [CONNEXIONNISTE+outils]
2024  AlphaFold 3 (protéines)                  [HYBRIDE]
━━━━━━━━━━━━━━━━━━━━━━━━━ Aujourd'hui ━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━━
      LLM + outils symboliques                 [NEUROSYMBOLIQUE ?]
```

---

## Conclusion

L'histoire de l'IA est une histoire de **tensions fructueuses** :

- Chaque camp a eu **raison sur quelque chose** : les symbolistes sur la nécessité du raisonnement structuré, les connexionnistes sur la puissance de l'apprentissage à partir de données.
- Les **hivers de l'IA** ont sanctionné les excès d'optimisme, pas la recherche elle-même.
- Le **deep learning actuel** est une revanche éclatante du connexionnisme — mais ses limites (robustesse, raisonnement, interprétabilité) rappellent les points forts de l'approche symbolique.
- L'avenir sera probablement **neurosymbolique** : des systèmes qui perçoivent et représentent comme les réseaux de neurones, et raisonnent comme les systèmes logiques.

> En NSI, nous avons étudié **les deux familles** :
> - k-NN et réseaux de neurones → connectionnisme
> - Prolog et systèmes à règles → symbolique
> 
> Ces outils ne s'opposent pas. Ils répondent à des problèmes différents, et les combiner est l'un des grands chantiers de l'IA contemporaine.

---

*Cours NSI — Terminale — Histoire de l'IA : connectionnisme et logique*  
*Licence : Creative Commons BY-SA 4.0*
