# Gérez vos états 🎮

> **Cours hors-programme NSI** — Seconde → Terminale  
> *Parce que comprendre comment un programme "se souvient" de ce qu'il fait, c'est comprendre comment raisonner sur le temps.*

---

## Avant-propos : qu'est-ce qu'un état ?

Quand vous jouez à un jeu vidéo, le personnage peut être : *en train de marcher*, *en train de sauter*, *mort*, *en train d'attaquer*... À chaque instant, il est dans **un état précis**, et certains événements le font **changer d'état** : appuyer sur espace → il saute ; tomber dans le vide → il meurt.

Ce concept d'**état** est fondamental en informatique, en électronique, en robotique, et même en biologie. Ce cours vous emmène d'un outil mathématique très général — les **réseaux de Petri** — jusqu'aux langages de planification utilisés dans l'intelligence artificielle moderne.

---

## Partie 1 — Les Réseaux de Petri

### 1.1 Rappel : les graphes

Vous connaissez déjà les **graphes** : des *nœuds* (ou sommets) reliés par des *arcs* (ou arêtes). On peut les utiliser pour modéliser des routes, des réseaux sociaux, des dépendances entre tâches...

```
    A ──→ B ──→ D
    │         ↑
    └──→ C ───┘
```

Un graphe **orienté** (ou dirigé) a des arcs avec un sens (des flèches). Un graphe **pondéré** associe un poids à chaque arc (une distance, un coût...).

> Les réseaux de Petri sont une extension des graphes. On va y ajouter deux ingrédients supplémentaires.

---

### 1.2 Structure d'un réseau de Petri

Un réseau de Petri est composé de :

- **Places** (cercles ○) : représentent des *conditions* ou des *ressources*
- **Transitions** (rectangles □) : représentent des *événements* ou des *actions*
- **Arcs** : relient toujours une place à une transition, ou une transition à une place (jamais place→place ou transition→transition)
- **Jetons** (tokens, ●) : marquent les places actives — c'est ce qui représente l'**état courant** du système

```
    ●          
    ○ P1 ──→ □ T1 ──→ ○ P2
```

Ici : P1 contient un jeton. La transition T1 peut **tirer** (fire) car sa place d'entrée est marquée. Après tir : P1 perd son jeton, P2 en gagne un.

#### Règle de tir

Une transition **peut tirer** quand *toutes* ses places d'entrée contiennent au moins autant de jetons que le poids de l'arc entrant (souvent 1). Elle **doit** tirer dès qu'elle peut (en général — cela dépend de la sémantique choisie).

---

### 1.3 Un exemple concret : un feu de circulation

```
Places   : Vert, Orange, Rouge
Transitions : t_go (vert → orange), t_slow (orange → rouge), t_stop (rouge → vert)

État initial : ● dans Vert

●○ Vert ──→ □ t_go ──→ ○ Orange ──→ □ t_slow ──→ ○ Rouge ──→ □ t_stop ──→ (retour à Vert)
```

Le jeton tourne en boucle. Le système est **vivant** : il ne se bloque jamais.

---

### 1.4 Quelques notions importantes

**Marquage** : la distribution de jetons à un instant donné. C'est l'état du réseau.

**Accessibilité** : peut-on atteindre un marquage M' depuis M ? (Question difficile en général — c'est un problème algorithmiquement coûteux.)

**Vivacité** : une transition est *vivante* si, depuis tout état accessible, il existe une séquence de tirs qui l'activera. Un réseau est vivant si toutes ses transitions le sont. → Un système vivant ne se bloque pas définitivement.

**Blocage (deadlock)** : état où aucune transition ne peut tirer. Un réseau de Petri permet de *prouver* mathématiquement l'absence de deadlock.

**Bornitude** : le nombre de jetons dans une place reste-t-il toujours inférieur à une borne fixée ? → Utile pour prouver qu'un tampon ne déborde pas.

> **Pourquoi c'est puissant ?** Les réseaux de Petri permettent de modéliser la *concurrence* : deux transitions peuvent tirer *en même temps*, ce qu'un graphe d'états classique ne représente pas facilement.

---

### 1.5 Sous-classes de réseaux de Petri

Il existe de nombreuses variantes. En voici les principales :

| Sous-classe | Particularité |
|---|---|
| **Réseau de Petri coloré** | Les jetons ont une *couleur* (une valeur, un type). On peut distinguer des ressources identiques. |
| **Réseau de Petri temporisé** | Chaque transition a une durée d'exécution. Permet de modéliser le temps réel. |
| **Réseau de Petri stochastique** | Les durées sont aléatoires (loi exponentielle). Utilisé en performance/fiabilité. |
| **Graphe d'événements** | Chaque place a exactement 1 arc entrant et 1 arc sortant. Très étudié mathématiquement. |
| **Machine à états** | Chaque transition a exactement 1 place entrante et 1 place sortante. C'est le plus simple. |

Nous allons nous intéresser en particulier aux deux derniers.

---

### 1.6 Les graphes d'événements — brève note mathématique

Dans un graphe d'événements, la structure permet une analyse algébrique élégante. En utilisant l'**algèbre (max, +)** — aussi appelée algèbre tropicale — on peut calculer des cadences, des délais, et des propriétés de stabilité avec des équations linéaires... mais avec `max` à la place de `+` et `+` à la place de `×`.

```
L'état futur = max(arrivée des jetons précédents) + durée de la transition
```

C'est très beau mathématiquement, mais en pratique, le monde réel est fait de **choix** (OU) : "si la porte est ouverte OU si le bouton est pressé". Et les graphes d'événements ne savent pas modéliser les choix. C'est pour ça qu'on utilise plutôt les **machines à états**.

---

## Partie 2 — Les Machines à États

### 2.1 Principe

Une **machine à états finis** (Finite State Machine, FSM) est un modèle où :

- Le système est dans **un seul état à la fois**
- Des **événements** déclenchent des **transitions** vers d'autres états
- On peut associer des **actions** aux états ou aux transitions

C'est le cas particulier de réseau de Petri où il y a toujours exactement **un seul jeton** qui se déplace d'état en état.

---

### 2.2 Moore vs Mealy

Deux variantes classiques :

**Machine de Moore** : les actions sont attachées aux *états*.  
→ "Quand je suis dans l'état VEILLE, j'affiche une LED orange."

**Machine de Mealy** : les actions sont attachées aux *transitions*.  
→ "Quand je reçois l'événement APPUI_BOUTON depuis l'état VEILLE, j'allume le moteur."

En pratique, les deux sont équivalentes (on peut convertir l'une en l'autre). Moore est souvent plus lisible pour des systèmes à sorties continues ; Mealy est plus compacte.

---

### 2.3 Les Statecharts UML

Les FSM classiques ont un défaut : le nombre d'états explose vite. Si un personnage a 5 comportements et 4 niveaux de vie, il faut 20 états... Et si on ajoute un paramètre de plus, ça double encore.

**David Harel** propose en 1987 les **Statecharts**, adoptés ensuite par UML. Ils ajoutent trois idées essentielles :

#### 1. États hiérarchiques (imbrication)

Un état peut *contenir* d'autres états. Si on est dans un état parent "En Combat", les sous-états "Attaque" et "Défense" héritent des transitions de sortie du parent (ex: "mort → Game Over").

```
┌─────────────────────────────┐
│         EN_COMBAT           │
│  ┌──────────┐ ┌──────────┐  │
│  │ ATTAQUE  │ │ DEFENSE  │  │
│  └──────────┘ └──────────┘  │
└─────────────────────────────┘
         │ mort
         ▼
      GAME_OVER
```

#### 2. États orthogonaux (parallélisme)

Un état peut être divisé en *régions* qui s'exécutent en parallèle. Exemple : un personnage peut simultanément gérer son mouvement (marche / course / saut) ET son arme (chargée / en tir / vide).

```
┌───────────────────────────────────────┐
│ PERSONNAGE                            │
│  ┌──────────────┐  ┌───────────────┐  │
│  │ MOUVEMENT    │  │ ARME          │  │
│  │ ○ Marche     │  │ ○ Chargée     │  │
│  │ ○ Course     │  │ ○ En tir      │  │
│  │ ○ Saut       │  │ ○ Vide        │  │
│  └──────────────┘  └───────────────┘  │
└───────────────────────────────────────┘
```

#### 3. Historique

Une transition vers un état parent peut "se souvenir" du dernier sous-état actif (historique superficiel `H`) ou de tout l'état imbriqué (historique profond `H*`).

---

### 2.4 Exemple : la machine à états du G-Man dans Half-Life (simplifié en Python)

Voici une FSM simplifiée pour un PNJ (personnage non-joueur) inspiré des ennemis de Half-Life :

```python
# machine_etats_halflife.py

class Etat:
    PATROUILLE = "patrouille"
    ALERTE     = "alerte"
    POURSUITE  = "poursuite"
    ATTAQUE    = "attaque"
    MORT       = "mort"


class PNJ:
    def __init__(self, nom):
        self.nom = nom
        self.etat = Etat.PATROUILLE
        self.pv = 100

    def transition(self, evenement):
        ancien = self.etat

        match (self.etat, evenement):
            case (Etat.PATROUILLE, "ennemi_detecte"):
                self.etat = Etat.ALERTE
            case (Etat.ALERTE, "ennemi_proche"):
                self.etat = Etat.POURSUITE
            case (Etat.ALERTE, "ennemi_perdu"):
                self.etat = Etat.PATROUILLE
            case (Etat.POURSUITE, "ennemi_a_portee"):
                self.etat = Etat.ATTAQUE
            case (Etat.POURSUITE, "ennemi_perdu"):
                self.etat = Etat.ALERTE
            case (Etat.ATTAQUE, "ennemi_mort"):
                self.etat = Etat.PATROUILLE
            case (Etat.ATTAQUE, "ennemi_fuit"):
                self.etat = Etat.POURSUITE
            case (_, "touche"):
                self.pv -= 30
                if self.pv <= 0:
                    self.etat = Etat.MORT
            case _:
                pass  # Transition non définie : on reste dans l'état courant

        if self.etat != ancien:
            print(f"[{self.nom}] {ancien} → {self.etat}")

    def agir(self):
        match self.etat:
            case Etat.PATROUILLE: print(f"[{self.nom}] Je patrouille...")
            case Etat.ALERTE:     print(f"[{self.nom}] J'ai entendu quelque chose !")
            case Etat.POURSUITE:  print(f"[{self.nom}] Je cours vers l'ennemi !")
            case Etat.ATTAQUE:    print(f"[{self.nom}] *tir* *tir* *tir*")
            case Etat.MORT:       print(f"[{self.nom}] ... (mort)")


# Simulation
soldat = PNJ("Soldat_01")

evenements = [
    "agir",
    "ennemi_detecte",
    "agir",
    "ennemi_proche",
    "agir",
    "ennemi_a_portee",
    "agir",
    "touche",
    "touche",
    "touche",
    "agir",
]

for ev in evenements:
    if ev == "agir":
        soldat.agir()
    else:
        soldat.transition(ev)
```

**Sortie attendue :**
```
[Soldat_01] Je patrouille...
[Soldat_01] patrouille → alerte
[Soldat_01] J'ai entendu quelque chose !
[Soldat_01] alerte → poursuite
[Soldat_01] Je cours vers l'ennemi !
[Soldat_01] poursuite → attaque
[Soldat_01] *tir* *tir* *tir*
[Soldat_01] attaque → mort
[Soldat_01] ... (mort)
```

---

### 2.5 Le défaut de la FSM pure

Cette FSM est simple et fonctionne bien. Mais elle a un problème fondamental :

> **Un PNJ avec une FSM pure ne peut faire qu'une seule chose à la fois.**

Comment faire pour qu'il *patrouille* tout en *animant sa tête* pour regarder autour de lui, tout en *gérant sa vie* qui se régénère lentement ? Il faudrait un état pour chaque combinaison possible. Le nombre d'états explose.

Les Statecharts (régions orthogonales) répondent en partie à ce problème, mais dès que le comportement devient complexe et *conditionnel*, on cherche quelque chose de plus puissant.

---

## Partie 3 — Le GRAFCET

### 3.1 D'où vient le GRAFCET ?

Le **GRAFCET** (Graphe Fonctionnel de Commande Étape-Transition) est une évolution des réseaux de Petri conçue dans les années 1970 pour l'**automatisme industriel**. C'est une norme IEC (61131-3) utilisée dans les automates programmables (API/PLC).

Idée centrale : représenter une séquence d'opérations industrielles (une machine, une chaîne de montage) de manière claire et exécutable.

Un GRAFCET ressemble à un réseau de Petri simplifié :

- Les **étapes** (= places) sont des cases numérotées
- Les **transitions** sont des barres horizontales avec une *réceptivité* (condition booléenne)
- Les **actions** sont écrites à droite des étapes

```
    [Étape 1 : Repos]  ← étape initiale (marquée ●)
          |
    ──────── a (bouton pressé)
          |
    [Étape 2 : Montée du vérin]
    → Action : VERIN_MONTE = 1
          |
    ──────── capteur_haut
          |
    [Étape 3 : Maintien]
          |
    ──────── 5s (temporisation)
          |
    [Étape 4 : Descente]
    → Action : VERIN_MONTE = 0
          |
    ──────── capteur_bas
          |
    (retour à Étape 1)
```

**Différence clé avec une FSM** : plusieurs étapes peuvent être actives *simultanément* (comme les jetons dans un Petri). Le GRAFCET gère naturellement la parallélisation.

---

### 3.2 Le GEMMA / GEMA

Avant de programmer une machine, il faut penser à **tous ses modes de fonctionnement** : démarrage normal, arrêt d'urgence, mode de test, remise en route après panne...

Le **GEMMA** (Guide d'Étude des Modes de Marche et d'Arrêt) est un outil graphique standardisé qui liste les différents modes d'une machine industrielle et les transitions entre eux.

Il a évolué vers le **GEMA** (Graphe des États de Modes et d'Arrêts), qui est lui-même... un GRAFCET de GRAFCETS.

Les grandes familles de modes du GEMMA :

| Famille | Description | Exemples d'états |
|---|---|---|
| **F** — Fonctionnement | La machine produit normalement | F1 : Production normale, F2 : Marche de préparation |
| **A** — Arrêts | La machine est arrêtée | A1 : Arrêt dans état initial, A2 : Arrêt demandé en fin de cycle |
| **D** — Défaillances | Arrêt suite à un problème | D1 : Arrêt d'urgence, D3 : Diagnostic |

> **Pourquoi c'est important ?** Une machine bien conçue doit *toujours* savoir dans quel mode elle est, même après une coupure de courant ou une erreur. Le GEMMA oblige le concepteur à y réfléchir dès le départ.

---

### 3.3 Implémentation Python d'un GRAFCET

Voici un GRAFCET minimaliste simulé en Python avec de simples listes — la même logique pourrait tourner sur Arduino (avec des variables globales et une boucle `loop()`).

```python
# grafcet_simple.py
# GRAFCET : remplissage automatique d'une cuve
# Étapes : 0=Repos, 1=Remplissage, 2=Chauffage, 3=Vidange
# Ce code peut s'adapter facilement à un Arduino (C++) :
# remplacer les listes par des tableaux, digitalRead() pour les entrées

import time

# --- Définition du GRAFCET ---

# Actions associées à chaque étape (None = aucune action)
ACTIONS = {
    0: None,
    1: lambda: print("  → Vanne d'entrée OUVERTE"),
    2: lambda: print("  → Résistance chauffante ON"),
    3: lambda: print("  → Vanne de sortie OUVERTE"),
}

# Transitions : (étape_source, étape_destination, condition_fn)
TRANSITIONS = [
    (0, 1, lambda s: s["bouton_start"] and s["cuve_vide"]),
    (1, 2, lambda s: s["niveau_haut"]),
    (2, 3, lambda s: s["temperature"] >= 80),
    (3, 0, lambda s: s["cuve_vide"]),
]

# --- Moteur d'exécution ---

def grafcet_step(etapes_actives, capteurs):
    """Calcule le nouvel ensemble d'étapes actives."""
    nouvelles_etapes = set(etapes_actives)

    for (src, dst, condition) in TRANSITIONS:
        if src in etapes_actives and condition(capteurs):
            nouvelles_etapes.discard(src)
            nouvelles_etapes.add(dst)

    return nouvelles_etapes

def executer_actions(etapes_actives):
    for e in etapes_actives:
        if ACTIONS.get(e):
            ACTIONS[e]()

# --- Simulation ---

capteurs = {
    "bouton_start": False,
    "cuve_vide": True,
    "niveau_haut": False,
    "temperature": 20,
}

etapes_actives = {0}  # Étape initiale
print(f"Étapes actives : {etapes_actives}")

# Tick 1 : on appuie sur start
capteurs["bouton_start"] = True
etapes_actives = grafcet_step(etapes_actives, capteurs)
print(f"\nAprès bouton_start=True → Étapes : {etapes_actives}")
executer_actions(etapes_actives)

# Tick 2 : la cuve est pleine
capteurs["bouton_start"] = False
capteurs["cuve_vide"] = False
capteurs["niveau_haut"] = True
etapes_actives = grafcet_step(etapes_actives, capteurs)
print(f"\nAprès niveau_haut=True → Étapes : {etapes_actives}")
executer_actions(etapes_actives)

# Tick 3 : température atteinte
capteurs["niveau_haut"] = False
capteurs["temperature"] = 85
etapes_actives = grafcet_step(etapes_actives, capteurs)
print(f"\nAprès temperature=85 → Étapes : {etapes_actives}")
executer_actions(etapes_actives)

# Tick 4 : cuve vidée
capteurs["cuve_vide"] = True
etapes_actives = grafcet_step(etapes_actives, capteurs)
print(f"\nAprès cuve_vide=True → Étapes : {etapes_actives} (retour au repos)")
```

**Ce qui est remarquable** : la fonction `grafcet_step` est générique. On peut changer tout le GRAFCET (les listes `ACTIONS` et `TRANSITIONS`) sans toucher au moteur. C'est exactement ce qu'on ferait sur un Arduino ou un automate industriel.

---

## Partie 4 — Les Behavior Trees (Arbres de Comportement)

### 4.1 Le problème des FSM complexes

Quand un personnage de jeu a 50 comportements, la FSM devient un plat de spaghettis : des flèches partent dans tous les sens, c'est impossible à maintenir. Les **Behavior Trees** (BT) proposent une organisation *hiérarchique* et *modulaire*.

### 4.2 Structure d'un Behavior Tree

Un BT est un arbre dont :

- Les **feuilles** sont des actions ("Tirer", "Chercher un abri", "Recharger") ou des conditions ("L'ennemi est visible ?", "Munitions > 0 ?")
- Les **nœuds internes** sont des *contrôleurs* qui décident dans quel ordre ou comment exécuter les enfants

Chaque nœud retourne l'un de ces trois états : `SUCCÈS`, `ÉCHEC`, ou `EN_COURS`.

#### Les nœuds de contrôle principaux

| Nœud | Symbole | Comportement |
|---|---|---|
| **Séquence** | → | Execute les enfants de gauche à droite. S'arrête au premier ÉCHEC. Réussit si tous réussissent. (ET logique) |
| **Sélecteur** | ? | Execute les enfants de gauche à droite. S'arrête au premier SUCCÈS. Échoue si tous échouent. (OU logique) |
| **Décorateur** | ◆ | Modifie le résultat d'un seul enfant (inverser, répéter N fois, limiter en temps...) |
| **Parallèle** | ⇉ | Exécute tous les enfants simultanément |

#### Exemple : un soldat qui attaque ou cherche un abri

```
Sélecteur (?)
├── Séquence (→)          "Si ennemi visible ET munitions → tirer"
│   ├── [Cond] Ennemi visible ?
│   ├── [Cond] Munitions > 0 ?
│   └── [Action] Tirer
├── Séquence (→)          "Sinon si peu de vie → fuir"
│   ├── [Cond] Vie < 20% ?
│   └── [Action] Chercher abri
└── [Action] Patrouiller  "Sinon, patrouiller"
```

**Lecture** : le sélecteur essaie d'abord de tirer, si ça échoue (ennemi non visible ou pas de munitions), il tente de fuir, si ça échoue aussi, il patrouille.

### 4.3 Avantages des Behavior Trees

- **Modularité** : on peut réutiliser des sous-arbres
- **Lisibilité** : on "lit" le comportement de haut en bas
- **Débogage** : on peut visualiser en temps réel quel nœud est actif
- **Parallélisme naturel** : via les nœuds parallèles

Les BT sont massivement utilisés dans les jeux vidéo (Halo, The Last of Us, Alien: Isolation) et en robotique (ROS2/BehaviorTree.CPP).

### 4.4 La limite des BT

Les BT sont excellents pour des comportements *réactifs* : "Que faire *maintenant* face à cette situation ?". Mais ils ne savent pas *planifier* une séquence d'actions pour atteindre un but lointain. Pour ça, on a besoin de quelque chose de plus puissant.

---

## Partie 5 — Le GOAP (Goal-Oriented Action Planning)

### 5.1 Idée

Le **GOAP** (Goal-Oriented Action Planning) introduit un **planificateur** dans le PNJ. Au lieu de coder manuellement toutes les transitions, on donne au PNJ :

- Un **état du monde** : `{ a_une_arme: False, ennemi_mort: False, en_securite: True }`
- Un **but** : `{ ennemi_mort: True }`
- Une liste d'**actions disponibles**, chacune avec des *préconditions* et des *effets*

Le PNJ cherche alors *automatiquement* la séquence d'actions qui mène de l'état actuel au but.

### 5.2 Exemple

```
Actions disponibles :
  RamasserArme    : PRE { a_une_arme: False }  →  EFFET { a_une_arme: True }
  AttaquerEnnemi  : PRE { a_une_arme: True }   →  EFFET { ennemi_mort: True }
  FuirZone        : PRE { en_securite: False }  →  EFFET { en_securite: True }

But : { ennemi_mort: True }
État initial : { a_une_arme: False, ennemi_mort: False, en_securite: True }

Plan trouvé : RamasserArme → AttaquerEnnemi
```

Le planificateur utilise en général un algorithme de recherche (A*, BFS sur le graphe d'états) pour trouver le chemin le moins coûteux vers le but.

GOAP a été popularisé par le jeu **F.E.A.R.** (2005) et donne des ennemis qui semblent *vraiment* raisonner.

---

## Partie 6 — Introduction au PDDL

### 6.1 PDDL ≠ Solveur

C'est une confusion fréquente : **PDDL est un *langage***, pas un programme. C'est comme HTML pour le web : HTML décrit la structure d'une page, mais c'est le navigateur qui l'affiche. De même, PDDL décrit un problème de planification, et un **solveur** (ou planificateur) le résout.

PDDL = **Planning Domain Definition Language**, créé en 1998 pour standardiser les compétitions de planification en IA.

---

### 6.2 Structure d'un problème PDDL

Un problème PDDL se divise en **deux fichiers** :

#### Le fichier Domaine (domain.pddl) — "Les règles du jeu"

```pddl
(define (domain monde-simple)

  (:requirements :strips :typing)

  ;; Les types d'objets
  (:types
    personnage lieu objet - object
  )

  ;; Les prédicats : faits qui peuvent être vrais ou faux
  (:predicates
    (est-a ?p - personnage ?l - lieu)   ; p est au lieu l
    (possede ?p - personnage ?o - objet) ; p possède o
    (objet-a ?o - objet ?l - lieu)      ; o est au lieu l
    (connecte ?l1 ?l2 - lieu)           ; on peut aller de l1 à l2
  )

  ;; Les actions : ce qu'un personnage peut faire
  (:action se-deplacer
    :parameters (?p - personnage ?de - lieu ?vers - lieu)
    :precondition (and
      (est-a ?p ?de)
      (connecte ?de ?vers)
    )
    :effect (and
      (not (est-a ?p ?de))
      (est-a ?p ?vers)
    )
  )

  (:action ramasser
    :parameters (?p - personnage ?o - objet ?l - lieu)
    :precondition (and
      (est-a ?p ?l)
      (objet-a ?o ?l)
    )
    :effect (and
      (possede ?p ?o)
      (not (objet-a ?o ?l))
    )
  )
)
```

#### Le fichier Problème (problem.pddl) — "La situation concrète"

```pddl
(define (problem trouver-cle)
  (:domain monde-simple)

  ;; Les objets qui existent dans ce problème
  (:objects
    gordon - personnage
    couloir labo bureau - lieu
    cle-rouge - objet
  )

  ;; L'état initial (ce qui est vrai au départ)
  (:init
    (est-a gordon couloir)
    (objet-a cle-rouge bureau)
    (connecte couloir labo)
    (connecte labo bureau)
    (connecte bureau labo)
  )

  ;; Le but à atteindre
  (:goal
    (possede gordon cle-rouge)
  )
)
```

---

### 6.3 Ce que produit un solveur

Un solveur PDDL lit ces deux fichiers et produit un **plan** : une liste ordonnée d'actions instanciées.

```
; Plan trouvé en 0.003s
0.000: (se-deplacer gordon couloir labo)
0.001: (se-deplacer gordon labo bureau)
0.002: (ramasser gordon cle-rouge bureau)
; Plan de longueur 3
```

Le solveur a déduit *tout seul* que Gordon devait traverser deux salles avant de pouvoir ramasser la clé.

---

### 6.4 Les éléments clés de la syntaxe PDDL

| Élément | Rôle |
|---|---|
| `(:requirements ...)` | Déclare les fonctionnalités utilisées (`:strips`, `:typing`, `:durative-actions`...) |
| `(:types ...)` | Hiérarchie de types d'objets |
| `(:predicates ...)` | Faits du monde (variables booléennes) |
| `(:functions ...)` | Valeurs numériques (énergie, distance, coût) — avec `:numeric-fluents` |
| `(:action ...)` | Action instantanée avec préconditions et effets |
| `(:durative-action ...)` | Action avec une durée (PDDL 2.1) |
| `(:init ...)` | État initial du problème |
| `(:goal ...)` | Formule logique à satisfaire |
| `(:metric ...)` | Critère d'optimisation (minimiser le coût, la durée...) |

---

### 6.5 Les solveurs PDDL

| Solveur | Points forts |
|---|---|
| **Fast Downward** | Le plus utilisé en recherche ; excellent sur PDDL 2.x ; open-source (Python + C++) |
| **LAMA** | Variante de Fast Downward orientée plans courts et rapides |
| **Optic** | Gère les actions temporelles et les métriques numériques |
| **Tamer** | Solveur pour PDDL temporel, bon sur les problèmes industriels |
| **ENHSP** | Planification avec contraintes numériques complexes |
| **Pyperplan** | Entièrement en Python, parfait pour apprendre (mais lent) |
| **unified-planning** | Bibliothèque Python de AIPlan4EU — interface unifiée pour plusieurs solveurs |

> **Rappel** : Fast Downward ne "sait" pas ce qu'est PDDL. Il reçoit un problème formalisé en PDDL, applique des algorithmes de recherche heuristique (A*, landmarks, pattern databases...) et produit un plan. Changer de solveur peut donner un plan différent (mais tout aussi valide) pour le même problème.

---

## Conclusion — La carte du territoire

Voici comment tout ce qu'on a vu s'articule :

```
Réseaux de Petri          → modéliser la concurrence, prouver des propriétés
  ├── Machines à états     → modéliser les comportements séquentiels
  │     └── Statecharts    → avec hiérarchie et parallélisme
  ├── Graphes d'événements → analyse algébrique (max,+)
  └── GRAFCET              → Petri appliqué à l'automatisme industriel
        └── GEMMA/GEMA     → organiser tous les modes d'une machine

Behavior Trees            → comportements réactifs, modulaires, lisibles
GOAP                      → planification locale par recherche dans l'espace d'états
PDDL                      → planification symbolique expressive (+ solveurs dédiés)
```

**Quand utiliser quoi ?**

- Système simple, séquentiel → **FSM / GRAFCET**
- Comportement de PNJ réactif dans un jeu → **Behavior Tree**
- PNJ qui doit "raisonner" pour atteindre un but → **GOAP**
- Planification de robots, logistique, IA symbolique → **PDDL + solveur**
- Prouver qu'un système ne peut pas bloquer → **Réseau de Petri**

---

## Pour aller plus loin

- 📖 *Reactive Systems* — Harel & Pnueli (pour les Statecharts)
- 📖 *Artificial Intelligence for Games* — Ian Millington (BT, GOAP)
- 🌐 [editor.planning.domains](https://editor.planning.domains) — éditeur PDDL en ligne avec solveur intégré
- 🌐 [BehaviorTree.CPP](https://behaviortree.dev) — bibliothèque C++ de Behavior Trees utilisée en robotique
- 🐍 `pip install unified-planning` — pour utiliser PDDL depuis Python
- 🎮 Le code source de F.E.A.R. a inspiré des dizaines d'articles sur le GOAP
