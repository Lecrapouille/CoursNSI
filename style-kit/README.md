# Kit de style — slides NSI (Reveal.js)

Kit pour créer des **fragments HTML** de cours NSI (1ère / Terminale) : thème Dracula, cartes colorées, mise en page pédagogique.

## Contenu

| Fichier | Description |
|---------|-------------|
| [COURS_STYLE.md](COURS_STYLE.md) | Guide complet : HTML, palette, layouts, pédagogie |
| [PROMPT_COURS.md](PROMPT_COURS.md) | Prompt à coller dans Cursor |
| [cours.css](cours.css) | Feuille de style des cartes et grilles |
| [templates/](templates/) | Snippets HTML (golden sample inclus) |

## Utilisation dans CoursNSI

1. Lire [COURS_STYLE.md](COURS_STYLE.md) et `templates/`.
2. Créer un fragment : `cours/<theme>/cours/<module>.html`.
3. Lier **`css/cours.css`** dans votre build Reveal (`<link href="./css/cours.css">`).
4. La règle **`.cursor/rules/cours-nsi-slides.mdc`** s’active sur `cours/**/cours/*.html`.

## CSS : deux emplacements

| Fichier | Rôle |
|---------|------|
| `style-kit/cours.css` | Source documentée du kit |
| `css/cours.css` | Copie servie par le build |

Mettre à jour les deux en cas de modification des styles.

## Dépendances Reveal

Le fragment seul ne contient **pas** l’enveloppe HTML. Le build doit ajouter :

- Reveal.js + thème **dracula.css**
- `./css/cours.css`
- Plugins : **Notes**, **KaTeX**, **Highlight** (`css/highlight-dracula.css`)
- Viewport : 1920×1080, `margin: 0.04`

## Exporter vers un autre dépôt

1. Copier **`style-kit/`** et **`.cursor/rules/cours-nsi-slides.mdc`** (adapter les chemins dans la règle).
2. Copier **`css/cours.css`** (ou uniquement `style-kit/cours.css`).

## Référence

Golden sample : [templates/01_diapo_definitions.html](templates/01_diapo_definitions.html) (extrait de `ecriture_entier_positif`, ancien dépôt `_Cours`).
