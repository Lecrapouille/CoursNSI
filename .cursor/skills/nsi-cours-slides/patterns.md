# Patterns slides NSI

Extraits types calqués sur `sql_introduction.html` et `decorateurs_et_function_calling.html`.

## Diapo objectifs (début de cours)

```html
<section>
    <section>
        <h3>🎯 Ce que tu vas apprendre</h3>
        <div style="text-align: left;">
            <div class="grid-container">
                <div class="card color1">
                    <p><strong>📌 Thème du jour</strong></p>
                    <ul>
                        <li>🔑 Notion 1 en <strong>gras</strong></li>
                        <li>🔍 Notion 2</li>
                    </ul>
                </div>
                <div class="card color4">
                    <p><strong>💡 À la fin :</strong></p>
                    <ul>
                        <li>✅ Compétence observable 1</li>
                        <li>✅ Compétence observable 2</li>
                    </ul>
                </div>
            </div>
            <div class="card color3">
                <p><strong>❓ Questions pour la classe :</strong></p>
                <ul>
                    <li>🤔 Question ouverte liée au quotidien ?</li>
                </ul>
            </div>
        </div>
    </section>
</section>
```

## Tableau anti-débordement (comparaison / problèmes)

Préférer un tableau plutôt qu'une liste de 6+ puces.

```html
<div class="card color1">
    <table>
        <tr>
            <th scope="col">Concept</th>
            <th scope="col">Explication</th>
            <th scope="col">Exemple</th>
        </tr>
        <tr>
            <td>🏷️ <strong>Terme</strong></td>
            <td>Phrase courte</td>
            <td>Cas concret lycée ou pro</td>
        </tr>
    </table>
</div>
```

## Analogie + code (grille 2 col.)

```html
<div class="grid-container">
    <div class="card color2">
        <p><strong>💡 Analogie : [métaphore ado]</strong></p>
        <ul>
            <li>📱 Élément A = …</li>
            <li>🔗 Élément B = …</li>
        </ul>
    </div>
    <div class="card color2">
        <p><strong>🐍 En Python</strong></p>
        <pre><code data-trim class="language-python">def exemple():
    return "court et clair"</code></pre>
    </div>
</div>
```

## Question en classe (color3)

```html
<div class="card color3">
    <p><strong>❓ Pose-toi la question :</strong> [question ouverte, pas oui/non]</p>
</div>
```

## Exercice → correction (2 diapos verticales)

**Diapo 1 — énoncé :**
```html
<div class="card color3">
    <p><strong>✏️ À toi :</strong></p>
    <ul>
        <li>📝 Consigne 1</li>
        <li>⏱️ 3 minutes en binôme</li>
    </ul>
</div>
```

**Diapo 2 — correction :**
```html
<div class="card color2">
    <p><strong>✅ Correction</strong></p>
    <pre><code data-trim class="language-python"># solution commentée</code></pre>
</div>
<div class="card color4">
    <p>💡 <strong>Piège fréquent :</strong> …</p>
</div>
```

## Code + résultat console (éviter débordement)

```html
<div class="grid-container">
    <div class="card color2">
        <p><strong>📝 Code</strong></p>
        <pre><code data-trim class="language-python">print("hello")</code></pre>
    </div>
    <div class="card color2">
        <p><strong>🖥️ Console</strong></p>
        <pre><code data-trim class="language-python">hello</code></pre>
    </div>
</div>
```

## Synthèse fin de chapitre

```html
<div class="card color4">
    <p><strong>📌 À retenir</strong></p>
    <ul>
        <li>✨ Idée clé 1</li>
        <li>⚠️ Piège à éviter</li>
    </ul>
</div>
```

## Notes prof (optionnel)

```html
<aside class="notes">
    Timing : 5 min. Demander un exemple oral avant d'afficher la correction.
</aside>
```

## Checklist densité avant livraison

- [ ] ≤ 3 cartes denses par diapo
- [ ] Liste > 5 items → tableau ou grille
- [ ] Code > 12 lignes → scinder
- [ ] Au moins 1 question ❓ par chapitre
- [ ] Au moins 1 exemple Python si le thème le permet
- [ ] Métaphore ado + mention contexte pro
