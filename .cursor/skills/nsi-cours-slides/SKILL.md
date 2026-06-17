---
name: nsi-cours-slides
description: >-
  Rédige ou modifie des fragments HTML de slides NSI (Reveal.js, thème Dracula)
  pour lycéens Seconde à Terminale : style cartes colorées, emojis, exemples Python,
  questions en classe, métaphores ado/pro, tableaux anti-débordement. Utiliser
  quand l'utilisateur crée ou édite un cours NSI, des slides Reveal, un fragment
  sous cours/**/cours/*.html, ou mentionne style-kit, COURS_STYLE, pédagogie NSI.
---

# Slides NSI — génération de cours

## Avant d'écrire (obligatoire)

1. Lire [style-kit/COURS_STYLE.md](../../../style-kit/COURS_STYLE.md) — palette, layouts, anti-patterns.
2. Parcourir [style-kit/templates/](../../../style-kit/templates/) — surtout `01_diapo_definitions.html`.
3. S'inspirer de cours existants du dépôt :
   - `cours/sql/cours/sql_introduction.html` (tableaux, questions, progression)
   - `cours/ia_llm/cours/decorateurs_et_function_calling.html` (Python, grilles, analogies)
4. Si le niveau ou le thème est précisé, consulter [programme-nsi.md](programme-nsi.md).
5. Pour les patterns récurrents (densité, tableaux, questions), voir [patterns.md](patterns.md).

## Livrable

- **Fragment HTML uniquement** : `<section>` imbriqués (chapitre horizontal, diapo verticale).
- **Pas** de `<!DOCTYPE>`, `<html>`, `<head>`, ni `Reveal.initialize`.
- Fichier cible : `cours/<theme>/cours/<module>.html`.
- Commentaires repère : `<!-- Chapitre N : ... -->`, `<!-- Diapo : ... -->`.

## Structure type

```html
<section>
    <section>
        <h3>🔢 Titre court</h3>
        <div style="text-align: left;">
            <div class="card color1">...</div>
        </div>
    </section>
</section>
```

## Cartes (css/cours.css)

| Classe | Usage |
|--------|--------|
| `color1` | Définitions, théorie |
| `color2` | Exemples, démonstrations |
| `color3` | Méthode, exercices, questions |
| `color4` | Synthèse, astuces, « à retenir » |

Layouts : `.grid-container` (2 col.), `<table>` dans `.card`, `<pre><code data-trim class="language-python">`.

## Pédagogie NSI (Seconde → Terminale)

### Public et ton

- **15–18 ans** : phrases courtes mais complètes, tutoiement ou vouvoiement cohérent dans tout le fichier.
- **Emoji** en tête de chaque puce et dans chaque `<h3>`.
- Termes définis en **`<strong>`** ; jargon expliqué avant usage.
- **2–3 idées max par diapo** — scinder en diapos verticales si plus dense.

### Contenu obligatoire par module

- Diapo d'**objectifs** (ce qu'on apprend + fil rouge concret).
- **Métaphores** vie quotidienne ado (jeux, réseaux sociaux, école, sport) **et** contexte pro (dev, data, sysadmin).
- **Exemples Python** dès que le sujet le permet (même en SQL/bash : montrer le lien avec Python si pertinent).
- **Questions à la classe** en `.card.color3` : `❓`, `🤔`, `Pose-toi la question`.
- **Exercices** : énoncé color3 → correction ou piste diapo suivante (color2/color4).
- Diapo **synthèse / à retenir** en fin de chapitre.

### Anti-débordement (1920×1080)

- Max **3 cartes denses** par diapo ; jamais plus de 4.
- Listes longues → **tableau** (`<table>` dans `.card`) ou `.grid-container`.
- Code long → scinder : définition | utilisation | résultat console.
- Blocs `<pre>` courts (~8–12 lignes max) ; commentaires dans le code pour alléger.

### Progression d'un chapitre

1. Vocabulaire + intuition (métaphore)
2. Formalisation (définition color1)
3. Exemple guidé (color2 + code/tableau)
4. Question ou mini-exo (color3)
5. Synthèse ou piège à éviter (color4)

## Workflow création

```
- [ ] Thème + niveau (Seconde / 1ère / Terminale) + fichier cible
- [ ] Plan chapitres (1 section externe = 1 thème)
- [ ] Diapo objectifs + fil rouge
- [ ] Rédaction fragment (templates + patterns)
- [ ] Vérifier densité (≤3 cartes, tableaux si liste >5 lignes)
- [ ] Prévisualiser : npm run preview -- cours/<theme>/cours/<module>.html
```

## Workflow modification

1. Lire le fichier existant — conserver ton, emojis, structure chapitres.
2. Ne pas introduire `.content-box`, `rgba(...)` inline, ni page HTML complète.
3. Aligner les ajouts sur les cartes et couleurs déjà utilisées.

## Anti-patterns

| Éviter | Faire |
|--------|-------|
| Mur de texte | Tableau ou grille 2 col. |
| >4 cartes pleines | Diapos verticales supplémentaires |
| Jargon sans définition | color1 + `<strong>` |
| Code >15 lignes sur une diapo | Grille ou diapo suivante |
| `.content-box`, styles inline de fond | `.card.colorN` |

## Ressources

- [programme-nsi.md](programme-nsi.md) — repères officiels par niveau
- [patterns.md](patterns.md) — snippets réutilisables
- Règle projet : `.cursor/rules/cours-nsi-slides.mdc`
