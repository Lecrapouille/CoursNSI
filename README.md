# CoursNSI

Cours d'informatique **Numérique et Sciences Informatiques** (1ère et Terminale) — slides Reveal.js.

## Kit de style

Le style visuel et pédagogique (HTML, cartes colorées, thème Dracula) est dans **[style-kit/](style-kit/)** :

| Fichier | Usage |
|---------|--------|
| [COURS_STYLE.md](style-kit/COURS_STYLE.md) | Guide HTML, palette, pédagogie |
| [PROMPT_COURS.md](style-kit/PROMPT_COURS.md) | Prompt Cursor |
| [templates/](style-kit/templates/) | Snippets HTML de référence |
| [cours.css](style-kit/cours.css) | Styles des cartes (copie build : [css/cours.css](css/cours.css)) |

Règle Cursor : **`.cursor/rules/cours-nsi-slides.mdc`** (fichiers `cours/**/cours/*.html`).

### Phrases types pour l’IA

> En suivant `style-kit/`, rédige le fragment HTML sur **[SUJET]** pour la **[1ère|Terminale]**, fichier `cours/<theme>/cours/<module>.html`.

## Structure prévue des cours

```
cours/
  <theme>/
    cours/          # fragments HTML (.html)
    solutions/      # corrections (optionnel)
    pics/           # images (optionnel)
css/
  cours.css         # lié au build Reveal
style-kit/          # guide + templates (ce dépôt)
```

## Référence historique

Le golden sample provient du module `ecriture_entier_positif` (ancien dépôt `_Cours`) ; le fichier complet reste disponible sous `style-kit/templates/01_diapo_definitions.html`.
