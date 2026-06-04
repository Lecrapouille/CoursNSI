# Prompt — génération de slides NSI

Copier-coller ce bloc en début de conversation Cursor (ou s’appuyer sur la règle `.cursor/rules/cours-nsi-slides.mdc`).

---

Tu rédiges des **fragments HTML** pour des slides NSI (lycée, 1ère ou Terminale), Reveal.js, thème Dracula.

**Avant d’écrire**, lis et applique :

1. `style-kit/COURS_STYLE.md` — structure, palette, pédagogie, anti-patterns.
2. `style-kit/templates/` — en particulier `01_diapo_definitions.html` (golden sample).

**Livrable** : un seul fichier fragment, par ex. `cours/<theme>/cours/<module>.html`.

**Contraintes techniques** :

- Fragment uniquement : blocs `<section>` imbriqués, **sans** `<!DOCTYPE>`, `<html>`, ni `Reveal.initialize`.
- Conteneur de diapo : `<div style="text-align: left;">`.
- Cartes : `<div class="card colorN">` avec N = 1 (définitions), 2 (exemples), 3 (méthode / exo), 4 (synthèse / astuce).
- Grille 2 colonnes : `.grid-container` ; code : `<pre><code class="language-...">` ; maths : `\(…\)`, `\[…\]`, `\color{#FFB86C}` pour les bases.
- Max **3 cartes denses** par diapo ; scinder sinon en diapos verticales.
- Titres `<h3>` courts + **un emoji** ; puces avec emoji ; termes définis en **gras**.

**Ton** : accessible pour 15–18 ans, rigoureux NSI, analogies lycée possibles.

**Phrase type pour l’utilisateur** :

> En suivant `style-kit/`, rédige le fragment HTML sur **[SUJET]** pour la **[1ère|Terminale]**, fichier `cours/<theme>/cours/<module>.html`.
