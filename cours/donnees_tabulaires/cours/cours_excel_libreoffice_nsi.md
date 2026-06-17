# Tableurs : Excel et LibreOffice Calc

> **Niveau :** Seconde NSI (et au-delà)  
> **Prérequis :** savoir ce qu'est un fichier, notions de base en arithmétique  
> **Lien avec la suite :** ce cours précède les cours sur Python/Pandas et SQL — les mêmes opérations y seront retrouvées

---

## 1. À quoi sert un tableur dans la vraie vie ?

Avant d'apprendre à utiliser un tableur, posons une question simple : **pourquoi en a-t-on besoin ?**

### 1.1 Des situations du quotidien

**Gérer un budget personnel ou familial**

Chaque mois, les revenus et les dépenses s'accumulent. Un tableur permet de les saisir une fois et d'obtenir automatiquement le solde, la somme dépensée par catégorie (loyer, alimentation, loisirs…), et une projection sur l'année. Quand le loyer augmente, il suffit de changer une cellule : tout le reste se recalcule.

**Organiser un événement**

Préparer un voyage en groupe, une fête d'anniversaire, un tournoi sportif : qui amène quoi, combien chacun doit payer, comment équilibrer les dépenses entre participants ? Des applications comme *Tricount* sont elles-mêmes fondées sur la logique d'un tableur.

**Suivre des résultats sportifs**

Un entraîneur note les performances de ses athlètes semaine après semaine. Le tableur calcule automatiquement les moyennes, repère les progressions, classe les participants.

**Piloter une petite entreprise**

Un artisan, un auto-entrepreneur, un commerçant suit ses factures, ses stocks, ses marges. Le tableur remplace une comptabilité coûteuse pour des besoins simples.

**Analyser des données scientifiques ou scolaires**

Un enseignant calcule les moyennes de ses élèves. Un lycéen traite les résultats d'une expérience de physique. Un médecin suit l'évolution du poids de ses patients.

### 1.2 Pourquoi pas une calculatrice ?

Une calculatrice fait un calcul à la fois et n'en garde pas la trace. Un tableur :

- stocke toutes les données dans des cellules nommées
- **recalcule automatiquement** dès qu'une valeur change
- permet d'appliquer le même calcul à des centaines de lignes en un geste
- visualise les données sous forme de graphiques
- exporte en CSV pour être lu par d'autres outils (Python, SQL…)

> **Idée clé :** un tableur est une **calculatrice avec mémoire et logique**. Il ne remplace pas un programme Python pour traiter un million de lignes, mais il est imbattable pour de l'analyse interactive et rapide sur des données de taille raisonnable.

### 1.3 Excel ou LibreOffice Calc ?

| | Microsoft Excel | LibreOffice Calc |
|---|---|---|
| Licence | Payant (Microsoft 365) | **Gratuit et open source** |
| Format natif | `.xlsx` | `.ods` (mais lit/écrit `.xlsx`) |
| Compatibilité | Référence professionnelle | Excellent sur Linux |
| Fonctions | Identiques pour l'essentiel | Identiques pour l'essentiel |

En NSI, on utilisera **LibreOffice Calc** (disponible sur toutes les distributions Linux). Les formules sont identiques entre les deux logiciels.

---

## 2. Les bases du tableur

### 2.1 La grille : colonnes, lignes, cellules

Un tableur est organisé en **colonnes** (A, B, C…) et **lignes** (1, 2, 3…). Une **cellule** est l'intersection d'une colonne et d'une ligne, identifiée par sa **référence** : `A1`, `B3`, `C12`…

```
     A          B       C      D
1    Nom        Prénom  Âge    Ville
2    Dupont     Alice   17     Lyon
3    Martin     Bob     18     Bordeaux
4    Leroy      Clara   17     Lyon
```

- La ligne 1 est l'**en-tête** (noms des colonnes)
- Les lignes 2, 3, 4 sont les **enregistrements**
- `C2` contient la valeur `17`
- `D3` contient la valeur `Bordeaux`

### 2.2 Types de données dans une cellule

Une cellule peut contenir :

| Type | Exemple | Alignement par défaut |
|---|---|---|
| Texte (chaîne) | `Dupont` | Gauche |
| Nombre entier | `17` | Droite |
| Nombre décimal | `3,14` | Droite |
| Date | `18/06/2025` | Droite |
| Formule | `=C2+1` | Droite (affiche le résultat) |

> ⚠️ En français, le séparateur décimal est la **virgule** (`,`), pas le point. `3.14` sera interprété comme du texte dans un tableur français.

### 2.3 Saisir une formule

Une formule commence **toujours** par le signe `=`.

```
=C2+C3          → additionne les cellules C2 et C3
=SOMME(C2:C4)   → somme de C2 jusqu'à C4
=MOYENNE(C2:C4) → moyenne de C2 à C4
```

Le résultat s'affiche dans la cellule ; la formule reste visible dans la barre de formule en haut.

### 2.4 Références absolues et relatives

C'est un concept fondamental pour **recopier** des formules.

**Référence relative** : `C2` — quand on copie la formule vers le bas, `C2` devient `C3`, puis `C4`…

**Référence absolue** : `$C$2` — quand on copie la formule, `$C$2` reste fixe.

```
=C2/$C$6        → divise chaque valeur par C6 (fixe)
```

On crée une référence absolue en appuyant sur **F4** après avoir cliqué sur la cellule.

---

## 3. Les opérations fondamentales

Nous allons retrouver exactement les mêmes opérations que celles vues avec Pandas. On utilisera ce tableau d'élèves comme fil conducteur :

| A | B | C | D | E |
|---|---|---|---|---|
| **Nom** | **Prénom** | **Âge** | **Ville** | **Note** |
| Dupont | Alice | 17 | Lyon | 14 |
| Martin | Bob | 18 | Bordeaux | 11 |
| Leroy | Clara | 17 | Lyon | 16 |
| Petit | David | 18 | Lyon | 9 |
| Roux | Emma | 17 | Bordeaux | 13 |

### 3.1 Sélection de colonnes (projection)

En Pandas : `df[["nom", "ville"]]`

Dans un tableur, il n'existe pas de commande "cacher les autres colonnes" comme en SQL. On procède différemment :

**Option 1 — Masquer des colonnes :** clic droit sur l'en-tête de colonne → *Masquer*. Les données sont toujours là mais invisibles.

**Option 2 — Copier-coller en valeurs :** sélectionner uniquement les colonnes souhaitées, copier, coller ailleurs avec *Collage spécial → Valeurs uniquement*.

**Option 3 — La fonction `SI` ou `CHOISIR`** pour extraire dynamiquement certains champs (avancé).

> Dans un tableur, on travaille généralement sur **toutes les colonnes** et on choisit ce qu'on affiche via la mise en forme ou le filtrage.

### 3.2 Filtrage de lignes

**Équivalent Pandas :** `df[df["ville"] == "Lyon"]`

#### Méthode 1 — Filtre automatique (le plus courant)

1. Cliquer sur une cellule de l'en-tête
2. Menu **Données → AutoFiltre**
3. Des menus déroulants apparaissent sur chaque colonne
4. Cliquer sur la flèche de la colonne *Ville* → décocher tout → cocher *Lyon*

Seules les lignes correspondantes s'affichent. Les autres sont **masquées** (pas supprimées).

Pour afficher à nouveau tout : cliquer sur la flèche → *Tout*.

#### Méthode 2 — La fonction `SI` pour créer une colonne calculée

On peut créer une colonne F avec une formule de test :

```
F2 : =SI(D2="Lyon";"Oui";"Non")
```

Recopier vers le bas jusqu'à F6. On obtient une colonne qui indique si chaque élève est de Lyon.

#### Méthode 3 — Filtre élaboré (critères multiples)

Menu **Données → Filtre élaboré** : permet de définir des critères complexes dans une zone de la feuille, puis de copier le résultat filtré dans une autre zone. Équivalent d'un `WHERE ville="Lyon" AND age=17`.

### 3.3 Tri

**Équivalent Pandas :** `df.sort_values("note")`

1. Cliquer dans la plage de données
2. Menu **Données → Trier**
3. Choisir la colonne de tri (*Note*), l'ordre (*Croissant* ou *Décroissant*)
4. On peut ajouter un deuxième critère de tri (ex. : par *Nom* si deux notes sont égales)

> ⚠️ Toujours sélectionner la plage **entière** (toutes les colonnes) avant de trier, sinon les valeurs des autres colonnes ne suivront pas.

**Raccourci rapide :** clic droit sur une cellule de la colonne à trier → *Trier → Croissant / Décroissant*.

### 3.4 Agrégation (calculs sur une colonne)

**Équivalent Pandas :** `df["note"].mean()`, `df["note"].max()`…

Ces fonctions se placent généralement sous ou à côté du tableau, dans une cellule vide.

```
=SOMME(E2:E6)       → somme des notes           = 63
=MOYENNE(E2:E6)     → moyenne                   = 12,6
=MAX(E2:E6)         → note maximum               = 16
=MIN(E2:E6)         → note minimum               = 9
=NB(E2:E6)          → nombre de valeurs numériques = 5
=NBVAL(A2:A6)       → nombre de cellules non vides = 5
=ECARTYPE(E2:E6)    → écart-type                = 2,42…
```

#### Agrégation conditionnelle — `SOMME.SI` et `MOYENNE.SI`

**Équivalent Pandas :** `df.groupby("ville")["note"].mean()`

Ces fonctions calculent une agrégation **uniquement sur les lignes qui vérifient une condition**.

```
=MOYENNE.SI(D2:D6;"Lyon";E2:E6)
```

Syntaxe : `=MOYENNE.SI(plage_critère ; critère ; plage_valeurs)`

- `D2:D6` : la colonne où chercher la condition (Ville)
- `"Lyon"` : la valeur à chercher
- `E2:E6` : la colonne sur laquelle calculer la moyenne (Note)

Exemples complets :

| Formule | Résultat | Signification |
|---|---|---|
| `=MOYENNE.SI(D2:D6;"Lyon";E2:E6)` | 13 | Moyenne des notes des élèves de Lyon |
| `=NB.SI(D2:D6;"Lyon")` | 3 | Nombre d'élèves de Lyon |
| `=SOMME.SI(C2:C6;17;E2:E6)` | 43 | Somme des notes des élèves de 17 ans |
| `=MAX.SI.ENS(E2:E6;D2:D6;"Lyon")` | 16 | Meilleure note parmi les Lyonnais |

### 3.5 Grouper par catégorie — le tableau croisé dynamique

**Équivalent Pandas :** `df.groupby("ville").agg({"note": "mean", "âge": "count"})`

Le **tableau croisé dynamique** (TCD) est l'outil le plus puissant du tableur pour l'agrégation par groupe.

#### Créer un TCD

1. Cliquer dans le tableau de données
2. Menu **Insertion → Table dynamique** (LibreOffice) ou **Insertion → Tableau croisé dynamique** (Excel)
3. Une interface apparaît avec quatre zones :

| Zone | Rôle | Exemple |
|---|---|---|
| **Lignes** | Groupement (les catégories) | *Ville* |
| **Colonnes** | Sous-groupement (optionnel) | *Âge* |
| **Valeurs** | Ce qu'on calcule | *Note (Moyenne)* |
| **Filtres** | Filtrer les données sources | — |

4. Glisser *Ville* dans **Lignes**, *Note* dans **Valeurs**
5. Dans Valeurs, choisir l'opération : Somme, Moyenne, Nombre…

Résultat automatique :

| Ville | Moyenne Note |
|---|---|
| Bordeaux | 12 |
| Lyon | 13 |
| Total général | 12,6 |

> Un TCD se **met à jour automatiquement** quand les données changent (clic droit → *Actualiser*).

### 3.6 Ajouter une colonne calculée

**Équivalent Pandas :** `df["mention"] = df["note"].apply(...)`

On ajoute une colonne F *Mention* avec une formule `SI` :

```
=SI(E2>=16;"Très bien";SI(E2>=14;"Bien";SI(E2>=12;"Assez bien";"Passable")))
```

On recopie cette formule vers le bas : LibreOffice adapte automatiquement `E2` en `E3`, `E4`…

**Recopier vers le bas :** sélectionner F2:F6, puis **Ctrl+B** (LibreOffice) ou tirer la poignée de recopie (petit carré en bas à droite de la cellule).

### 3.7 Jointure entre deux tableaux — `RECHERCHEV`

**Équivalent Pandas :** `df.merge(villes_df, on="ville")`

Supposons une deuxième feuille *Villes* :

| A | B |
|---|---|
| **Ville** | **Code postal** |
| Lyon | 69000 |
| Bordeaux | 33000 |

Dans la feuille *Élèves*, on veut ajouter le code postal de chaque élève :

```
=RECHERCHEV(D2;Villes.$A$2:$B$3;2;0)
```

Syntaxe : `=RECHERCHEV(valeur_cherchée ; table ; numéro_colonne ; correspondance_exacte)`

- `D2` : la ville de l'élève (ce qu'on cherche)
- `Villes.$A$2:$B$3` : la plage de la table de référence (en absolu avec `$`)
- `2` : on veut récupérer la **2e colonne** de cette table (le code postal)
- `0` : correspondance exacte (toujours mettre `0`)

> ⚠️ `RECHERCHEV` ne cherche que **vers la droite**. La colonne clé doit être la **première** de la table de référence. Pour une jointure plus flexible, utiliser `INDEX/EQUIV` (avancé) ou LibreOffice 7.4+ avec `XLOOKUP`.

### 3.8 Valeurs manquantes

**Équivalent Pandas :** `df.isnull()`, `df.fillna()`

Dans un tableur, une cellule vide est une valeur manquante. Les formules réagissent différemment :

```
=SOMME(E2:E6)     → ignore les cellules vides (correct)
=MOYENNE(E2:E6)   → ignore les cellules vides (correct)
=E2+E3            → si E3 est vide, traité comme 0
```

**Détecter les cellules vides :**

```
=SI(ESTVIDE(E2);"Manquante";E2)
```

**Compter les valeurs manquantes :**

```
=NB.VIDE(E2:E6)
```

**Remplacer les vides par une valeur par défaut :**

```
=SI(ESTVIDE(E2);0;E2)
```

---

## 4. Visualisation — les graphiques

Un avantage majeur du tableur sur Python pur : créer un graphique prend **30 secondes**.

### 4.1 Créer un graphique simple

1. Sélectionner les données à représenter (ex. : colonnes Ville et Note)
2. Menu **Insertion → Diagramme**
3. Choisir le type :

| Type | Quand l'utiliser |
|---|---|
| Barres / Colonnes | Comparer des catégories |
| Courbes | Évolution dans le temps |
| Secteurs (camembert) | Répartition en pourcentages |
| Nuage de points | Corrélation entre deux variables numériques |
| Histogramme | Distribution d'une variable numérique |

4. Définir les axes, le titre, la légende
5. Cliquer hors du graphique pour terminer

### 4.2 Graphique lié aux données

Le graphique est **lié dynamiquement** au tableau : si une note change, le graphique se met à jour automatiquement. C'est l'un des grands avantages du tableur pour l'exploration interactive.

---

## 5. Exporter en CSV

Pour partager les données avec Python, une base de données, ou un autre outil :

1. **Fichier → Enregistrer une copie sous…**
2. Choisir le format **CSV (*.csv)**
3. Sélectionner le délimiteur (point-virgule pour le français)
4. Confirmer qu'on n'enregistre qu'une feuille

> Le fichier CSV ne contient que les **données brutes** : pas les formules, pas les mises en forme, pas les graphiques. C'est voulu — c'est la force du CSV pour l'interopérabilité.

---

## 6. Tableau de correspondance : Tableur ↔ Pandas ↔ SQL

| Opération | LibreOffice Calc | Pandas | SQL |
|---|---|---|---|
| Lire les données | Ouvrir le fichier | `pd.read_csv()` | `SELECT * FROM table` |
| Filtrer des lignes | AutoFiltre | `df[df["col"]==val]` | `WHERE col = val` |
| Trier | Données → Trier | `df.sort_values()` | `ORDER BY` |
| Moyenne | `=MOYENNE(...)` | `df["col"].mean()` | `AVG(col)` |
| Somme conditionnelle | `=SOMME.SI(...)` | `df.groupby().sum()` | `GROUP BY` + `SUM` |
| Grouper + agréger | Tableau croisé dynamique | `df.groupby().agg()` | `GROUP BY` + agrégats |
| Colonne calculée | Formule dans une colonne | `df["col"] = ...` | colonne calculée / vue |
| Jointure | `RECHERCHEV` | `df.merge()` | `JOIN … ON` |
| Valeurs manquantes | `ESTVIDE`, `NB.VIDE` | `df.isnull()`, `fillna()` | `IS NULL` |
| Graphique | Insertion → Diagramme | `df.plot()` | — |

---

## 7. Limites du tableur

Le tableur est puissant pour des données de taille modeste et une utilisation interactive. Il atteint ses limites quand :

- le fichier dépasse **~100 000 lignes** (lenteur, mémoire)
- plusieurs personnes doivent modifier les données **simultanément** (pas de gestion des conflits)
- les calculs doivent être **reproductibles et automatisés** (un script Python ou SQL est préférable)
- les données viennent de **sources multiples** qui évoluent (une base de données est préférable)
- on a besoin d'une **piste d'audit** des modifications (qui a changé quoi, quand)

> **Retenir :** le tableur est un excellent outil d'**exploration et de prototypage**. Quand les données grossissent ou que le traitement doit être automatisé, on passe à Python/Pandas ou à SQL.

---

## 8. Exercices

### Niveau débutant

**Exercice 1 — Budget mensuel**

Créer un tableur avec trois colonnes : *Catégorie*, *Dépense prévue*, *Dépense réelle*.
Saisir 8 catégories (loyer, alimentation, transport, loisirs…).
Ajouter une colonne *Écart* = réel − prévu, et une ligne *Total* avec `SOMME`.
Mettre en rouge les cellules où l'écart est positif (dépense dépassée) avec une mise en forme conditionnelle.

**Exercice 2 — Notes de classe**

À partir du tableau d'élèves du cours, calculer dans des cellules séparées :
- la moyenne générale de la classe
- la note maximale et minimale
- le nombre d'élèves ayant une note ≥ 12

**Exercice 3 — Tri et filtrage**

Trier le tableau par note décroissante. Puis utiliser l'AutoFiltre pour n'afficher que les élèves de Lyon. Que remarque-t-on sur les numéros de lignes ?

### Niveau intermédiaire

**Exercice 4 — MOYENNE.SI et NB.SI**

Créer un tableau récapitulatif des villes (Lyon, Bordeaux) avec :
- le nombre d'élèves par ville (`NB.SI`)
- la moyenne des notes par ville (`MOYENNE.SI`)
- la meilleure note par ville (`MAX.SI.ENS`)

**Exercice 5 — Tableau croisé dynamique**

Avec un fichier de commandes d'une boutique (colonnes : date, produit, catégorie, quantité, prix unitaire) :
- créer un TCD qui affiche le **chiffre d'affaires total par catégorie**
- ajouter une colonne dans le TCD pour voir le **nombre de commandes** par catégorie

**Exercice 6 — RECHERCHEV**

À partir du tableau d'élèves et d'une deuxième table associant chaque ville à sa région, ajouter une colonne *Région* dans le tableau d'élèves en utilisant `RECHERCHEV`.

### Niveau avancé

**Exercice 7 — Comparaison avec Pandas**

Ouvrir `pokemon.csv` dans LibreOffice Calc. Reproduire avec des formules tableur les résultats suivants (préalablement calculés avec Pandas) :
- moyenne de l'attribut *Attack* pour les Pokémon de type *Fire*
- liste des 5 Pokémon avec le plus haut *Total* (utiliser le tri)
- nombre de Pokémon par génération (TCD)

Comparer le nombre d'étapes nécessaires dans chaque outil.

---

## 9. Points clés à retenir

1. Un tableur est une **calculatrice avec mémoire** : les données sont stockées dans des cellules, les formules se recalculent automatiquement.

2. Les **quatre opérations fondamentales** — filtrer, trier, agréger, joindre — existent dans un tableur exactement comme dans Pandas et SQL ; seule la syntaxe change.

3. `SOMME.SI` et `MOYENNE.SI` permettent de faire des **agrégations conditionnelles** sans passer par un TCD.

4. Le **tableau croisé dynamique** est l'outil du tableur pour `GROUP BY` : il regroupe les données par catégorie et calcule des statistiques en quelques clics.

5. `RECHERCHEV` est la **jointure** du tableur : elle retrouve une valeur dans une autre table à partir d'une clé commune.

6. Le tableur est idéal pour **explorer et visualiser** des données ; Python/Pandas prend le relais quand le volume ou la complexité augmente.

---

*Séquence : Tableur (ce cours) → Données tabulaires et Python → Pandas → Bases de données et SQL*
