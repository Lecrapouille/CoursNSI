# Processus Unix et ordonnancement du noyau

**Niveau :** Terminale NSI  
**Prérequis :** Bases du shell Linux, notions de système d'exploitation, bases de Python

---

## Introduction : plusieurs programmes à la fois ?

Quand vous utilisez votre ordinateur, vous avez souvent en même temps : un navigateur web, un éditeur de code, de la musique qui joue, des mises à jour en arrière-plan… Comment le processeur, qui ne peut exécuter qu'une seule instruction à la fois, donne-t-il l'illusion de tout faire simultanément ?

La réponse tient en un mot : **l'ordonnancement**. Le noyau du système d'exploitation (Linux, dans notre cas) décide en permanence quel programme a le droit d'utiliser le processeur, et pour combien de temps. Il passe d'un programme à l'autre si vite (des milliers de fois par seconde) que tout semble simultané.

Pour comprendre comment cela fonctionne, il faut d'abord comprendre ce qu'est un **processus**.

---

## 1. Programme et processus : quelle différence ?

### 1.1 Le programme : un fichier mort

Un **programme** est un fichier exécutable stocké sur le disque dur. C'est une suite d'instructions écrites dans un langage que le processeur comprend. Tout seul, ce fichier ne fait rien : il attend d'être lancé.

Exemples de programmes sur un système Linux :

```bash
/usr/bin/python3       # l'interpréteur Python
/bin/bash              # le shell
/usr/bin/firefox       # le navigateur
```

### 1.2 Le processus : un programme vivant

Un **processus** est un programme en cours d'exécution. Quand vous lancez `python3 script.py`, le noyau crée un processus : il charge le programme en mémoire, lui alloue des ressources, et commence à exécuter ses instructions.

Un même programme peut donner naissance à **plusieurs processus en même temps**. Si vous ouvrez trois terminaux et lancez `python3` dans chacun, vous avez trois processus distincts qui font tourner le même programme — mais chacun avec ses propres données, ses propres variables, sa propre mémoire.

### 1.3 Ce que contient un processus

Un processus n'est pas juste du code. Le noyau lui associe tout un ensemble d'informations :

- Le **code** à exécuter (les instructions du programme)
- La **mémoire** : variables, pile d'appels, tas (zone d'allocation dynamique)
- Les **fichiers ouverts** : le processus garde la liste des fichiers qu'il a ouverts
- L'**état du processeur** : les valeurs des registres au moment où le processus est interrompu
- Un identifiant unique : le **PID** (*Process IDentifier*)
- L'identifiant de son processus parent : le **PPID** (*Parent PID*)

> **Question pour la classe :** Pourquoi est-il important que chaque processus ait sa propre zone mémoire isolée ? Que se passerait-il si deux processus partageaient la même mémoire sans contrôle ?

---

## 2. Le PID et l'arbre des processus

### 2.1 Le PID

Chaque processus reçoit un numéro unique appelé **PID** (*Process IDentifier*). Ce numéro est attribué par le noyau à la création du processus, et libéré quand le processus se termine. Les PID sont attribués séquentiellement (1, 2, 3…), puis recyclés quand ils arrivent à leur maximum.

```bash
# Afficher les processus en cours d'exécution
$ ps aux

USER       PID  %CPU %MEM   COMMAND
root         1   0.0  0.1   /sbin/init
alice     1042   0.1  0.4   bash
alice     1337   4.2  1.2   python3 simulation.py
alice     1401   0.0  0.1   ps aux
```

Le processus `ps aux` lui-même apparaît dans la liste (PID 1401) : il s'est créé le temps de lire la liste des processus.

### 2.2 Le processus init (PID 1)

Quand Linux démarre, le tout premier processus créé est **`init`** (ou `systemd` sur les distributions modernes). Son PID est toujours **1**. C'est l'ancêtre de tous les autres processus : chaque processus que vous lancez est, directement ou indirectement, un descendant d'`init`.

### 2.3 L'arbre des processus

Les processus forment un **arbre hiérarchique** : chaque processus (sauf `init`) a un parent. On peut visualiser cet arbre avec `pstree` :

```bash
$ pstree -p

init(1)─┬─systemd-journal(245)
        ├─sshd(800)───sshd(1010)───bash(1042)─┬─python3(1337)
        │                                      └─pstree(1405)
        └─cron(850)
```

On voit ici que `bash` (PID 1042) a lancé `python3` (PID 1337) et `pstree` (PID 1405).

### 2.4 Créer un processus en Python : `os.fork()`

En Python, on peut créer un nouveau processus avec l'appel système `fork()`. Cette fonction **duplique** le processus courant : on se retrouve avec deux processus identiques qui continuent à partir du même point dans le code.

La seule différence : `fork()` retourne `0` dans le processus fils, et le PID du fils dans le processus père.

```python
import os
import time

print(f"Avant fork : PID = {os.getpid()}")

pid = os.fork()   # Le noyau crée un processus fils ici

if pid == 0:
    # Ce code est exécuté UNIQUEMENT par le fils
    print(f"Je suis le FILS  — mon PID = {os.getpid()}, mon père = {os.getppid()}")
    time.sleep(2)
    print("Le fils a terminé.")
else:
    # Ce code est exécuté UNIQUEMENT par le père
    print(f"Je suis le PÈRE  — mon PID = {os.getpid()}, j'ai créé le fils {pid}")
    os.wait()   # Le père attend que le fils se termine
    print("Le père a vu son fils terminer.")
```

Exécution possible :

```
Avant fork : PID = 1042
Je suis le PÈRE  — mon PID = 1042, j'ai créé le fils 1043
Je suis le FILS  — mon PID = 1043, mon père = 1042
Le fils a terminé.
Le père a vu son fils terminer.
```

> **Question pour la classe :** Dans ce programme, combien de fois la ligne `print(f"Avant fork...")` est-elle exécutée ? Et la ligne `pid = os.fork()` ?

---

## 3. Les états d'un processus

Un processus ne s'exécute pas en continu. Pendant sa vie, il passe par plusieurs **états**.

### 3.1 Les cinq états principaux

```
                     ┌──────────┐
          fork()     │  Créé    │
      ───────────────►  (new)   │
                     └────┬─────┘
                          │ admis par le noyau
                          ▼
┌──────────────┐     ┌──────────┐     élection      ┌──────────────┐
│   Bloqué     │     │  Prêt    │ ─────────────────► │  En cours    │
│  (waiting)   │     │ (ready)  │                    │  (running)   │
│              │◄────┤          │◄────────────────── │              │
└──────────────┘     └──────────┘   préemption /      └──────┬───────┘
     attend               ▲          fin de quantum          │
     une E/S              │                                   │ exit()
                          │                            ┌──────▼───────┐
                          │                            │   Zombie     │
                          └────────────────────────────│  (terminated)│
                              E/S terminée             └──────────────┘
```

**Prêt (ready) :** Le processus est chargé en mémoire et peut s'exécuter dès que le processeur est disponible. Il attend dans une **file d'attente** que l'ordonnanceur lui donne la main.

**En cours (running) :** Le processus est en train de s'exécuter sur le processeur. Sur un système à un seul cœur, un seul processus peut être dans cet état à la fois.

**Bloqué (waiting/sleeping) :** Le processus attend quelque chose d'externe : que des données arrivent du réseau, qu'une lecture disque se termine, qu'un utilisateur appuie sur une touche. Pendant ce temps, il ne consomme pas de temps processeur — ce serait du gaspillage.

**Zombie :** Le processus a terminé son exécution (`exit()`), mais son entrée dans la table des processus n'a pas encore été "récoltée" par son père. Le processus ne fait plus rien, mais existe encore dans les tables du noyau.

**Créé :** État transitoire juste après le `fork()`, avant que le processus soit admis dans la file des processus prêts.

### 3.2 Transitions importantes

- **Élection (dispatch) :** L'ordonnanceur choisit un processus prêt et lui donne le processeur.
- **Préemption :** Le noyau retire le processeur à un processus en cours (fin de quantum de temps, arrivée d'un processus plus prioritaire).
- **Blocage :** Le processus demande une opération d'entrée/sortie et doit attendre le résultat.
- **Réveil (wakeup) :** L'opération d'E/S est terminée, le processus retourne dans la file des prêts.

> **Question pour la classe :** Un processus bloqué en attente d'une frappe clavier consomme-t-il du temps processeur ? Pourquoi est-ce important ?

### 3.3 Observer les états avec `ps`

```bash
$ ps -eo pid,stat,comm

  PID STAT COMMAND
    1 Ss   systemd          # S = sleeping, s = leader de session
 1042 S    bash             # en attente d'une touche (bloqué)
 1337 R    python3          # R = running (en cours ou prêt)
 2001 T    vim              # T = stopped (suspendu par Ctrl+Z)
 2050 Z    defunct          # Z = zombie
```

Les codes d'état possibles dans la colonne `STAT` :

| Code | Signification |
|------|---------------|
| `R`  | Running — en cours d'exécution ou prêt |
| `S`  | Sleeping — bloqué en attente interruptible |
| `D`  | Uninterruptible sleep — attente disque (ne peut pas être tué) |
| `T`  | sTopped — suspendu (Ctrl+Z ou signal SIGSTOP) |
| `Z`  | Zombie — terminé, en attente de récolte par le père |

---

## 4. Les signaux : communiquer avec les processus

### 4.1 Qu'est-ce qu'un signal ?

Un **signal** est une notification asynchrone envoyée à un processus. C'est la façon dont le noyau (ou un autre processus) peut interrompre un processus et lui demander de faire quelque chose — ou le forcer à s'arrêter.

C'est l'équivalent logiciel d'une "tape sur l'épaule" : le processus s'arrête ce qu'il fait, exécute un gestionnaire de signal (*signal handler*), puis reprend (ou non).

### 4.2 Les signaux importants

| Signal    | Numéro | Description |
|-----------|--------|-------------|
| `SIGTERM` | 15     | Demande au processus de se terminer proprement. Le processus *peut* l'ignorer. |
| `SIGKILL` | 9      | Force l'arrêt immédiat. **Ne peut jamais être ignoré ni intercepté.** |
| `SIGINT`  | 2      | Interruption clavier (Ctrl+C). Peut être intercepté. |
| `SIGSTOP` | 19     | Suspend le processus. Ne peut pas être ignoré. |
| `SIGCONT` | 18     | Reprend un processus suspendu. |
| `SIGHUP`  | 1      | "Hang up" — déconnexion du terminal. Souvent utilisé pour recharger la config. |
| `SIGSEGV` | 11     | Segmentation fault — accès mémoire invalide. Provoque un crash. |

### 4.3 Envoyer des signaux avec `kill`

Malgré son nom, `kill` ne fait pas que tuer les processus — il envoie n'importe quel signal.

```bash
# Envoyer SIGTERM (terminaison propre) — signal par défaut
$ kill 1337

# Envoyer SIGKILL (mort forcée) — quand SIGTERM ne suffit pas
$ kill -9 1337
$ kill -SIGKILL 1337   # équivalent

# Suspendre un processus
$ kill -STOP 1337

# Le reprendre
$ kill -CONT 1337

# Tuer tous les processus d'un certain nom
$ killall firefox

# Tuer les processus d'un utilisateur
$ pkill -u alice
```

### 4.4 Intercepter un signal en Python

Un programme peut définir ce qui se passe quand il reçoit un signal :

```python
import signal
import time
import sys

def gestionnaire_sigterm(numero_signal, frame):
    print(f"\n[INFO] Signal {numero_signal} reçu. Nettoyage en cours...")
    # On pourrait fermer des fichiers, sauvegarder des données, etc.
    sys.exit(0)

def gestionnaire_sigint(numero_signal, frame):
    print("\n[INFO] Ctrl+C détecté ! Appuyez encore une fois pour quitter.")

# Enregistrer les gestionnaires
signal.signal(signal.SIGTERM, gestionnaire_sigterm)
signal.signal(signal.SIGINT, gestionnaire_sigint)

print(f"Programme démarré (PID = {os.getpid()}). Appuyez sur Ctrl+C ou envoyez SIGTERM.")

# Boucle infinie qui simule un travail
compteur = 0
while True:
    print(f"Travail en cours... {compteur}")
    compteur += 1
    time.sleep(1)
```

> **Question pour la classe :** Pourquoi `SIGKILL` ne peut-il jamais être intercepté ? Imaginez un programme qui ouvre un fichier et l'écrit. Quel problème pourrait survenir s'il était tué brutalement avec `SIGKILL` au milieu d'une écriture ?

---

## 5. Premier plan et arrière-plan

### 5.1 Le concept

Quand vous lancez une commande dans le terminal, elle s'exécute par défaut **au premier plan** (*foreground*) : votre terminal est bloqué, vous ne pouvez plus taper d'autres commandes tant que la commande n'est pas terminée.

Mais on peut aussi lancer des processus **en arrière-plan** (*background*) : ils s'exécutent, mais le terminal reste disponible.

### 5.2 Commandes de gestion des jobs

```bash
# Lancer en arrière-plan avec &
$ python3 long_calcul.py &
[1] 1337
# Le shell affiche le numéro de job [1] et le PID 1337, puis rend la main

# Voir les jobs en cours dans ce shell
$ jobs
[1]+  Running    python3 long_calcul.py &
[2]-  Stopped    vim rapport.txt

# Suspendre un processus en premier plan (Ctrl+Z)
$ python3 long_calcul.py
^Z
[1]+  Stopped    python3 long_calcul.py

# Passer un job suspendu en arrière-plan
$ bg %1
[1]+ python3 long_calcul.py &

# Ramener un job en avant-plan
$ fg %1
python3 long_calcul.py   # reprend en premier plan

# Lancer en arrière-plan ET persistant après déconnexion
$ nohup python3 long_calcul.py > sortie.txt &
```

### 5.3 Pourquoi c'est utile ?

Imaginons que vous lancez un calcul qui prend 10 minutes. Sans arrière-plan, votre terminal est bloqué pendant 10 minutes. Avec `&`, vous pouvez continuer à utiliser le terminal pendant que le calcul tourne.

```bash
# Scénario typique : compiler un gros projet en arrière-plan
$ make -j4 > compilation.log 2>&1 &
[1] 2500

# Pendant ce temps, on continue à travailler
$ vim mon_code.c

# Plus tard, on vérifie si c'est terminé
$ jobs
[1]+  Done       make -j4 > compilation.log 2>&1
```

> **Question pour la classe :** Que se passe-t-il si vous fermez le terminal alors qu'un processus en arrière-plan (lancé avec `&`) est encore en cours ? Et avec `nohup` ?

---

## 6. La priorité des processus : `nice`

### 6.1 Le problème de la priorité

Tous les processus ne sont pas également importants. Si vous êtes en train de travailler dans un éditeur de texte pendant qu'une compilation se déroule en arrière-plan, vous voulez que l'éditeur réponde instantanément à vos touches — même si la compilation prend un peu plus de temps.

C'est le rôle du mécanisme de **priorité**.

### 6.2 La valeur `nice`

Chaque processus a une valeur **nice** qui représente sa "politesse" vis-à-vis des autres processus pour l'accès au CPU. Cette valeur va de **-20** (très haute priorité, peu poli) à **+19** (très basse priorité, très poli). La valeur par défaut est **0**.

Un processus avec un `nice` élevé dit en quelque sorte : *"Je ne suis pas pressé, laisse passer les autres d'abord."*

```
nice = -20    ← priorité maximale (réservé à root)
nice = -10
nice =   0    ← valeur par défaut
nice =  +5
nice = +10
nice = +19    ← priorité minimale (tâche de fond)
```

Seul l'utilisateur **root** peut descendre en dessous de 0. Un utilisateur normal peut seulement augmenter le `nice` (réduire la priorité) de ses propres processus.

### 6.3 Utiliser `nice` et `renice`

```bash
# Lancer un programme avec une priorité basse (nice = 10)
$ nice -n 10 python3 calcul_intense.py

# Lancer une tâche de fond très basse priorité
$ nice -n 19 rsync -av /home/alice /backup &

# Modifier la priorité d'un processus existant (PID 1337)
$ renice -n 5 -p 1337
1337 (process ID) old priority 0, new priority 5

# Voir les priorités dans top ou ps
$ ps -eo pid,ni,comm
  PID  NI COMMAND
 1337  10 python3
 1042   0 bash
```

### 6.4 Exemple concret en Python

```python
import os
import time

# Récupérer la valeur nice actuelle
valeur_nice = os.nice(0)   # 0 = ne change pas, retourne la valeur actuelle
print(f"Valeur nice initiale : {valeur_nice}")

# Augmenter le nice de 5 (réduire la priorité)
os.nice(5)
print(f"Nouvelle valeur nice : {os.nice(0)}")

# Simuler un calcul intense
print("Démarrage du calcul (priorité réduite)...")
for i in range(10_000_000):
    pass
print("Calcul terminé.")
```

> **Question pour la classe :** Pourquoi seul `root` peut-il diminuer la valeur `nice` en dessous de 0 ? Quel problème de sécurité cela évite-t-il si n'importe quel utilisateur pouvait se donner la priorité maximale ?

---

## 7. Surveiller les processus en temps réel

### 7.1 La commande `top`

`top` est l'outil de surveillance des processus en temps réel. Il se rafraîchit toutes les 3 secondes par défaut.

```bash
$ top
```

```
top - 14:32:01 up 3 days,  2:15,  2 users,  load average: 0.52, 0.48, 0.51
Tasks: 142 total,   2 running, 140 sleeping,   0 stopped,   0 zombie
%Cpu(s): 12.5 us,  2.1 sy,  0.0 ni, 84.3 id,  1.1 wa,  0.0 hi,  0.0 si
MiB Mem :   7872.0 total,   2341.2 free,   3210.4 used,   2320.4 buff/cache

  PID USER    PR  NI  %CPU %MEM  S  COMMAND
 1337 alice   20   0  45.2  1.8  R  python3
 1042 alice   20   0   2.1  0.4  S  bash
  850 root    20   0   0.1  0.1  S  cron
```

**Lecture de l'en-tête :**

- `load average: 0.52, 0.48, 0.51` : charge moyenne sur 1, 5 et 15 minutes. Une valeur de 1.0 signifie que le CPU était occupé à 100% en moyenne. Sur un système à 4 cœurs, un `load average` de 4.0 = CPU saturé.
- `2 running` : seulement 2 processus utilisent activement le CPU à cet instant.
- `84.3 id` : le CPU est inactif (*idle*) 84% du temps — le système est globalement peu chargé.
- `1.1 wa` : 1.1% du temps passé à attendre des entrées/sorties disque.

**Raccourcis dans `top` :**

| Touche | Action |
|--------|--------|
| `k` | Tuer un processus (demande le PID) |
| `r` | Modifier le `nice` d'un processus |
| `M` | Trier par utilisation mémoire |
| `P` | Trier par utilisation CPU (défaut) |
| `q` | Quitter |
| `1` | Afficher chaque cœur séparément |

### 7.2 Script Python de surveillance

Voici un exemple de script Python qui surveille les processus avec la bibliothèque `psutil` :

```python
import psutil
import time
import os

def afficher_top_processus(n=5):
    """Affiche les n processus les plus gourmands en CPU."""
    print(f"\n{'PID':>6}  {'NOM':<20}  {'CPU%':>6}  {'MEM%':>6}  {'ÉTAT':>8}")
    print("-" * 55)
    
    # Récupérer tous les processus avec leurs stats CPU
    processus = []
    for proc in psutil.process_iter(['pid', 'name', 'cpu_percent', 'memory_percent', 'status']):
        try:
            processus.append(proc.info)
        except psutil.NoSuchProcess:
            pass
    
    # Trier par CPU décroissant et afficher les n premiers
    processus.sort(key=lambda p: p['cpu_percent'], reverse=True)
    for p in processus[:n]:
        print(f"{p['pid']:>6}  {p['name']:<20}  {p['cpu_percent']:>5.1f}%  "
              f"{p['memory_percent']:>5.1f}%  {p['status']:>8}")

# Initialiser la mesure CPU (premier appel retourne 0.0 pour tout)
for proc in psutil.process_iter(['cpu_percent']):
    pass

print("Surveillance démarrée. Ctrl+C pour arrêter.")
try:
    while True:
        time.sleep(2)
        afficher_top_processus(10)
except KeyboardInterrupt:
    print("\nSurveillance arrêtée.")
```

```
# Installation de psutil si nécessaire :
$ pip3 install psutil
```

---

## 8. L'ordonnancement

### 8.1 Le problème fondamental

Imaginez une salle d'attente avec 50 personnes et un seul guichet. Qui passe en premier ? Dans quel ordre ? Pendant combien de temps ?

C'est exactement le problème de l'**ordonnancement** (*scheduling*) : le noyau doit décider quel processus prêt obtient le processeur, et pour combien de temps.

L'ordonnanceur (*scheduler*) est une partie critique du noyau. Ses objectifs sont souvent contradictoires :

- **Équité** : chaque processus doit progresser, aucun ne doit être oublié indéfiniment.
- **Efficacité** : le CPU ne doit pas rester inactif s'il y a des processus prêts.
- **Réactivité** : les processus interactifs (interface graphique, shell) doivent répondre vite.
- **Débit** : maximiser le nombre de processus terminés par unité de temps.
- **Respect des priorités** : les processus importants doivent passer avant les autres.

Ces objectifs se heurtent souvent : maximiser la réactivité peut réduire le débit global, et inversement.

### 8.2 La notion de quantum

La plupart des ordonnanceurs modernes sont **préemptifs** : le noyau peut retirer le CPU à un processus sans que celui-ci le demande.

Un **quantum** (ou *time slice*) est la durée maximale pendant laquelle un processus peut occuper le CPU avant d'être interrompu. Sous Linux, les quantums sont typiquement de quelques millisecondes (entre 1 ms et 100 ms selon la politique).

Quand le quantum est écoulé, le noyau déclenche une **interruption matérielle** (*timer interrupt*), reprend la main, et choisit le prochain processus à exécuter.

### 8.3 Algorithme 1 : FCFS (First Come, First Served)

**Principe :** Les processus s'exécutent dans l'ordre d'arrivée, sans interruption, jusqu'à ce qu'ils se terminent ou se bloquent.

Supposons 3 processus qui arrivent presque en même temps, avec ces durées d'exécution :

```
P1 : 8 unités de temps
P2 : 4 unités de temps
P3 : 1 unité de temps
```

Diagramme de Gantt :

```
Temps : 0    1    2    3    4    5    6    7    8    9    10   11   12   13
        |----|----|----|----|----|----|----|----|----|----|----|----|----|----|
CPU :   [    P1 (8 unités)              ][  P2 (4)  ][ P3]
```

Temps d'attente :
- P1 attend 0 unités.
- P2 attend 8 unités (il attend que P1 finisse).
- P3 attend 12 unités (il attend P1 + P2).
- Temps d'attente moyen : (0 + 8 + 12) / 3 = **6,67 unités**

**Problème :** L'**effet de convoi**. Si un long processus arrive en premier, tous les autres (même très courts) doivent attendre. Ce serait comme si, à la caisse du supermarché, une personne avec un chariot plein passe avant tous ceux qui n'ont qu'un article.

### 8.4 Algorithme 2 : Shortest Job First (SJF)

**Principe :** Le processus dont la durée estimée d'exécution est la plus courte passe en premier.

Avec les mêmes processus qu'avant, mais dans l'ordre P3, P2, P1 :

```
Temps : 0    1    2    3    4    5    6    7    8    9    10   11   12   13
        |----|----|----|----|----|----|----|----|----|----|----|----|----|----|
CPU :   [P3][ P2 (4 unités)     ][        P1 (8 unités)              ]
```

Temps d'attente :
- P3 attend 0 unités.
- P2 attend 1 unité.
- P1 attend 5 unités.
- Temps d'attente moyen : (0 + 1 + 5) / 3 = **2 unités**

C'est **optimal** en termes de temps d'attente moyen. Mais il y a un problème majeur : **on ne connaît pas à l'avance la durée d'exécution d'un processus**. Et un long processus peut ne jamais obtenir le CPU si de courts processus arrivent en permanence (*famine*).

### 8.5 Algorithme 3 : Round Robin (tourniquet)

**Principe :** Chaque processus reçoit un **quantum** de temps fixe. Quand son quantum est écoulé, il est mis en fin de file et le suivant passe.

Avec les mêmes 3 processus et un quantum de 2 unités :

```
Temps : 0    2    4    6    8    10   12
        |----|----|----|----|----|----|----|
CPU :   [ P1 ][ P2 ][ P3 ][ P1 ][ P2 ][ P1 ][ P1 ]
```

Déroulé pas à pas :

- t=0 : P1 s'exécute pendant 2 unités. Il lui reste 6 unités.
- t=2 : P2 s'exécute pendant 2 unités. Il lui reste 2 unités.
- t=4 : P3 s'exécute pendant 1 unité (il termine — il n'avait besoin que de 1 unité). 
- t=5 : P1 reprend pendant 2 unités. Il lui reste 4 unités.
- t=7 : P2 reprend pendant 2 unités. Il termine (avait 2 unités restantes).
- t=9 : P1 reprend... jusqu'à terminer à t=13.

**Propriété importante :** Un processus attend au maximum $(n-1) \times q$ unités avant d'obtenir à nouveau le CPU, où $n$ est le nombre de processus et $q$ le quantum.

**Choix du quantum :**
- Quantum trop **petit** (ex. 1 ms) : le noyau change de processus très souvent → beaucoup de temps perdu dans les changements de contexte.
- Quantum trop **grand** (ex. 1 s) : les processus interactifs répondent lentement → l'utilisateur perçoit des "gels".

Il faut trouver le bon équilibre. Linux utilise typiquement des quantums de quelques dizaines de millisecondes.

**Simulation Python du Round Robin :**

```python
from collections import deque

def round_robin(processus, quantum):
    """
    processus : liste de tuples (nom, durée_restante)
    quantum   : durée maximale par tour
    Retourne le diagramme de Gantt et les temps d'attente.
    """
    file = deque([(nom, duree) for nom, duree in processus])
    temps = 0
    gantt = []
    temps_fin = {}

    while file:
        nom, duree = file.popleft()
        execution = min(quantum, duree)
        gantt.append((nom, temps, temps + execution))
        temps += execution
        duree -= execution

        if duree > 0:
            file.append((nom, duree))   # Remet en file si pas terminé
        else:
            temps_fin[nom] = temps      # Enregistre le temps de fin

    return gantt, temps_fin


# Exemple : 4 processus
processus = [("P1", 8), ("P2", 4), ("P3", 1), ("P4", 5)]
quantum = 3

gantt, fins = round_robin(processus, quantum)

print(f"{'Processus':<12} {'Début':>6} {'Fin':>6}")
print("-" * 28)
for nom, debut, fin in gantt:
    barre = "█" * (fin - debut)
    print(f"{nom:<12} {debut:>6} {fin:>6}  {barre}")

print("\nTemps de fin :")
for nom, fin in sorted(fins.items()):
    # Temps d'arrivée = 0 pour tous dans cet exemple simplifié
    print(f"  {nom} : termine à t={fin}")
```

### 8.6 Algorithme 4 : Files à priorités multiples

En réalité, les systèmes modernes utilisent plusieurs files d'attente avec des priorités différentes. Un processus interactif (interface graphique) est dans une file haute priorité ; une compilation est dans une file basse priorité. L'ordonnanceur traite d'abord les files haute priorité.

Certains systèmes implémentent également un **vieillissement** (*aging*) : un processus qui attend depuis longtemps voit sa priorité augmenter progressivement, ce qui évite la famine.

### 8.7 L'ordonnanceur CFS de Linux

Linux utilise depuis 2007 le **CFS** (*Completely Fair Scheduler*). Son objectif est de donner à chaque processus une **part équitable** du temps CPU.

L'idée centrale est le **vruntime** (*virtual runtime*) : le temps CPU virtuel que chaque processus a consommé. Le CFS maintient toujours à jour ce vruntime, en le pondérant par la priorité (un processus de priorité haute accumule moins de vruntime à temps réel égal).

**L'ordonnanceur élit toujours le processus qui a le plus petit vruntime** — c'est-à-dire celui qui a reçu le moins de CPU proportionnellement à sa priorité.

Les processus prêts sont stockés dans un **arbre rouge-noir** (un arbre binaire de recherche auto-équilibré), trié par vruntime. Trouver le processus avec le plus petit vruntime est donc une opération en $O(\log n)$, très efficace.

```
Arbre rouge-noir des processus prêts (trié par vruntime) :

              P3 (vruntime=12)
             /                \
   P1 (vruntime=8)       P5 (vruntime=20)
          \
      P4 (vruntime=10)

→ L'ordonnanceur choisit P1 (vruntime le plus petit = 8)
```

**Conséquence pratique :**
- Un processus interactif (shell, éditeur) qui était bloqué en attente d'une touche a un vruntime qui n'a pas augmenté pendant son attente. Quand il se réveille, son vruntime est faible → il passe en premier → l'interface répond rapidement.
- Un processus qui calcule en permanence accumule vite du vruntime → il cède régulièrement le CPU aux autres.

> **Question pour la classe :** Avec CFS, un processus interactif (éditeur de texte) qui attend 99% du temps sera-t-il favorisé ou défavorisé par rapport à un processus qui calcule en permanence ? Pourquoi ?

---

## 9. Récapitulatif

| Concept | Définition rapide |
|---------|-------------------|
| **Processus** | Programme en cours d'exécution, identifié par un PID |
| **PID** | Identifiant unique d'un processus |
| **PPID** | PID du processus parent |
| **État Prêt** | Le processus peut s'exécuter, attend le CPU |
| **État Bloqué** | Le processus attend une ressource externe (E/S) |
| **État Zombie** | Terminé mais pas encore récolté par le père |
| **Signal** | Notification asynchrone envoyée à un processus |
| **SIGKILL** | Signal 9 : mort forcée, ne peut être ignoré |
| **SIGTERM** | Signal 15 : demande de terminaison propre |
| **nice** | Valeur de -20 à +19 indiquant la priorité relative |
| **Ordonnanceur** | Partie du noyau qui décide quel processus s'exécute |
| **Quantum** | Durée maximale d'occupation du CPU avant préemption |
| **Round Robin** | Algorithme : chaque processus a un tour à tour |
| **CFS** | Ordonnanceur Linux : équité basée sur le vruntime |

### Commandes à retenir

```bash
ps aux                  # liste tous les processus
ps -eo pid,stat,ni,comm # avec état et priorité
pstree -p               # arbre des processus
top                     # surveillance temps réel
kill PID                # envoie SIGTERM
kill -9 PID             # envoie SIGKILL (mort forcée)
killall nom             # tue par nom de commande
nice -n N commande      # lance avec priorité N
renice -n N -p PID      # change la priorité d'un processus
commande &              # lance en arrière-plan
fg %N                   # ramène en avant-plan
bg %N                   # envoie en arrière-plan
jobs                    # liste les jobs du shell
nohup commande &        # résiste à la déconnexion
```

---

## 10. Exercices

### Exercice 1 — Observation (en classe, niveau débutant)

1. Ouvrez un terminal et exécutez `ps aux`. Combien de processus sont en cours ? Notez le PID du processus `bash`.

2. Exécutez `pstree -p`. Retrouvez votre `bash` et identifiez son processus parent. Qui est l'ancêtre commun de tous les processus ?

3. Exécutez `top`. Triez par consommation CPU (touche `P`). Quel processus consomme le plus ? Que signifie la colonne `%wa` dans l'en-tête ?

4. Dans un terminal, tapez `sleep 100 &`, puis `sleep 200 &`. Exécutez `jobs`. Que voyez-vous ? Exécutez `kill %1`. Que se passe-t-il ?

---

### Exercice 2 — États et signaux (niveau intermédiaire)

1. Lancez `python3 -c "import time; time.sleep(60)"` dans un terminal. Dans un autre terminal, trouvez son PID avec `ps aux | grep python3`. Observez son état (colonne STAT). Pourquoi est-il en état `S` et non `R` ?

2. Envoyez-lui `SIGSTOP`. Quel est maintenant son état ? Puis envoyez `SIGCONT`. Que se passe-t-il ?

3. Écrivez un script Python `compte.py` qui affiche un compteur toutes les secondes indéfiniment. Lancez-le, puis tuez-le avec `SIGTERM`. Que se passe-t-il ? Puis modifiez le script pour qu'il intercepte `SIGTERM` et affiche "Au revoir !" avant de quitter.

---

### Exercice 3 — Simulation Round Robin (niveau intermédiaire)

Reprenez le code Python de simulation Round Robin présenté dans le cours.

1. Testez-le avec les processus suivants et un quantum de 2 :
   - P1 : 5 unités, P2 : 3 unités, P3 : 7 unités, P4 : 2 unités

2. Calculez à la main le temps d'attente moyen.

3. Modifiez le programme pour qu'il calcule et affiche automatiquement le temps d'attente moyen (temps de fin − durée d'exécution initiale).

4. Comparez les temps d'attente moyens avec quantum = 1, 2, 5, et 10. Que constatez-vous ?

---

### Exercice 4 — Comparaison FCFS vs SJF (niveau intermédiaire)

Soit 4 processus arrivant tous à t=0 :

| Processus | Durée |
|-----------|-------|
| P1 | 6 |
| P2 | 2 |
| P3 | 8 |
| P4 | 3 |

1. Dessinez le diagramme de Gantt pour FCFS (ordre P1, P2, P3, P4).
2. Dessinez le diagramme de Gantt pour SJF.
3. Calculez le temps d'attente moyen dans chaque cas.
4. Pourquoi SJF n'est-il pas utilisé tel quel dans les systèmes réels ?

---

### Exercice 5 — Appel système fork() (niveau avancé)

```python
import os

for i in range(2):
    os.fork()

print(f"PID = {os.getpid()}")
```

1. Combien de fois la ligne `print` sera-t-elle exécutée ? Justifiez en traçant l'arbre des processus créés.

2. Modifiez ce programme pour que seul le processus "grand-père" (le processus initial) affiche "Je suis l'ancêtre", et que tous les autres affichent "Je suis un descendant".

---

### Exercice 6 — Défi : comprendre SIGKILL

**Question de réflexion :**

Un programme gère une base de données : il lit et écrit dans un fichier. À un instant t, il a lu un enregistrement, l'a modifié en mémoire, et s'apprête à l'écrire sur le disque.

1. Que se passe-t-il si on lui envoie `SIGKILL` exactement à ce moment ?
2. Pourquoi est-il dangereux d'utiliser `kill -9` sur un programme qui manipule des fichiers importants ?
3. Quelle est la bonne pratique ? Quel signal faut-il d'abord essayer, et pourquoi ?
4. Donnez un exemple de programme pour lequel `SIGKILL` est la seule solution.
