# Guide de style — slides NSI (HTML)

Guide pour rédiger des **fragments HTML** Reveal.js destinés au lycée (NSI, 1ère / Terminale). Référence visuelle : `style-kit/templates/01_diapo_definitions.html` (extrait de `ecriture_entier_positif`).

## 1. Livrable attendu

- **Un fragment HTML** : blocs `<section>` uniquement.
- **Pas** de `<!DOCTYPE>`, `<html>`, `<head>`, ni script `Reveal.initialize` — fournis par `build_course.py`.
- **Un fichier par module** : `cours/<theme>/cours/<nom_module>.html` (listé dans votre JSON de séances si vous utilisez un assembleur).

## 2. Enveloppe technique (ne pas dupliquer)

| Élément | Valeur |
|---------|--------|
| Framework | Reveal.js |
| Thème | `dracula.css` |
| Coloration code | `css/highlight-dracula.css` + plugin Highlight |
| CSS custom | `css/cours.css` (classes `.card`, `.colorN`, `.grid-container`) |
| Résolution | 1920×1080, `margin: 0.04` |
| Maths | KaTeX : `\(…\)` inline, `\[…\]` display |
| Code | `<pre><code data-trim class="language-python">` (plugin highlight Reveal.js) |
| Notes prof | `<aside class="notes">` (optionnel) |

## 3. Structure Reveal

### Chapitre et diapos

- **`<section>` externe** = chapitre (navigation horizontale, flèche droite).
- **`<section>` interne** = diapo (navigation verticale, flèche bas).
- Chaque diapo : `<h3>` + `<div style="text-align: left;">` + cartes.

```html
<!-- Chapitre : thème regroupé -->
<section>
    <section>
        <h3>🔢 Titre de la diapo</h3>
        <div style="text-align: left;">
            <div class="card color1">...</div>
        </div>
    </section>
</section>
```

### Commentaires de repère

Utiliser `<!-- Diapo ... -->` entre les diapos pour faciliter la relecture et l’édition assistée.

## 4. Palette et sémantique des couleurs

Thème **Dracula** + fonds semi-transparents dans `cours.css`.

| Classe | Hex Dracula | Rôle pédagogique |
|--------|-------------|------------------|
| `.card.color1` | `#bd93f9` violet | Définitions, concepts, cadre théorique |
| `.card.color2` | `#50fa7b` vert | Exemples, démonstrations, « comment ça marche » |
| `.card.color3` | `#ffb86c` orange | Méthode, étapes, exercices, mises en garde |
| `.card.color4` | `#ff79c6` rose | Synthèse, astuces, « à retenir », culture |

**Règle** : une carte = un rôle. Sur une diapo, enchaîner color1 → color2 → color3 pour guider la lecture.

### Accents dans le contenu (tableaux, formules)

- **Rouge** (`color: red`) : rang, exposant.
- **Bleu** (`color: blue`) : poids, valeur numérique.
- **Vert** (`color: green`) : variante dans une décomposition.
- **KaTeX** : `\color{#FFB86C}` pour l’indice de base (orange Dracula), ex. `\(1234_{\color{#FFB86C}10}\)`.

## 5. Layouts HTML

| Pattern | Structure | Usage |
|---------|-----------|--------|
| Diapo simple | 1 à 3 `.card` empilées | Cours magistral |
| Grille 2 col. | `.grid-container` > 2× `.card` | Comparaison, conversions |
| Flex symboles | `display:flex; justify-content:space-around` dans une carte | Symboles 0️⃣–F alignés |
| Flex 2–3 col. | `display:flex` + `flex:1` sur cartes | Exercice multi-colonnes (max 3) |
| Tableau | `<table>` dans `.card` | Analyse positionnelle, exemples |
| Formule | `<p>\[...\]</p>` ou `.formula-container` | Lois, définitions |
| Code | `<pre><code data-trim class="language-...">` | Python, shell, etc. ; `data-trim` retire l'indentation HTML parasite |

### Blocs de code (Reveal.js highlight)

- Toujours **`data-trim`** sur `<code>` : le plugin highlight enlève l'indentation commune (indentation HTML du fichier source).
- Coloration : `class="language-python"` (ou `bash`, `sql`, `text`, etc.).
- Caractères `<` / `>` dans le code : `data-noescape` en plus de `data-trim`, ou entités HTML (`&lt;`, `&gt;`).
- Le code à l'intérieur de `<code>` ne doit porter **que l'indentation Python** (pas l'indentation des balises HTML parentes).

Voir les fichiers dans `templates/` pour chaque pattern.

## 6. Pédagogie (1ère / Terminale)

### Structure d’un module

1. **Chapitre** = un thème (ex. « Base 10 », « Encodage »).
2. **Diapos verticales** = une idée à la fois.
3. **Progression** : vocabulaire → intuition → formalisation → tableau / analyse → exercice → synthèse.

### Règles par diapo

- Titre `<h3>` : **court** + **un emoji** pertinent.
- **2 à 3 concepts maximum** par diapo.
- Puces avec **emoji en tête** ; terme défini en **`<strong>`**.
- Analogies lycée (quotidien, jeux, réseaux) sans sacrifier la rigueur NSI.
- **Exercice** : énoncé en `.color3` ; correction ou piste en `.color2` / `.color4` (diapo suivante).

### Types de diapos (checklist)

| Type | Classe | Exemple de contenu |
|------|--------|-------------------|
| Définition | color1 | « **Base** : nombre de symboles… » |
| Exemple | color2 | Tableau, démonstration chiffrée |
| Méthode / exercice | color3 | Étapes numérotées, énoncé |
| À retenir | color4 | Astuce, piège à éviter |

### Public

- Âge : 15–18 ans.
- Ton : accessible, engageant, précis.
- Éviter : jargon non défini, murs de texte, plus de 4 cartes denses sur une diapo.

## 7. Anti-patterns

| À éviter | À faire à la place |
|----------|-------------------|
| `background-color: rgba(...)` inline pour structurer le contenu | `.card.color1` … `.color4` |
| `.content-box`, `.explanation-box` (ancien PROMPT.txt) | Classes du kit |
| Page HTML complète avec Reveal | Fragment `<section>` seulement |
| Mélanger style « preface » (grilles inline sans `.card`) | Style `representation_nombres` |
| Plus de 4 cartes pleines sur une diapo | Scinder en diapos verticales |

**Exceptions inline autorisées** : `text-align: left` sur le conteneur de diapo ; flex pour symboles ou exercices multi-colonnes ; couleurs dans les cellules de tableaux.

## 8. Fichiers de référence

| Ressource | Chemin |
|-----------|--------|
| Golden sample | `templates/01_diapo_definitions.html` |
| Module complet (historique) | dépôt `_Cours` : `representation_nombres/cours/ecriture_entier_positif.html` |
| CSS actif (build) | `css/cours.css` |
| Prompt Cursor | `PROMPT_COURS.md` |
| Règle projet | `.cursor/rules/cours-nsi-slides.mdc` |
