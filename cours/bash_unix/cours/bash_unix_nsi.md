# Le shell Bash et le système de fichiers Unix

**Niveau :** Première NSI (rappels utiles en Terminale)  
**Prérequis :** Aucun — c'est un cours de découverte

---

## Introduction : pourquoi apprendre le shell ?

Quand vous utilisez votre ordinateur au quotidien, vous passez par une **interface graphique** : vous cliquez sur des icônes, vous glissez des fichiers, vous ouvrez des fenêtres. C'est confortable, mais limité.

Les développeurs, les administrateurs système, les chercheurs en informatique utilisent une interface très différente : le **terminal** et son interpréteur de commandes, le **shell**. On y tape des commandes textuelles, et le système répond par du texte.

Pourquoi s'embêter avec ça quand on a une interface graphique ?

- Certaines opérations sont **impossibles ou très longues** à faire avec une souris. Renommer 5000 fichiers en un clic ? Facile en shell, cauchemar avec un gestionnaire de fichiers.
- Sur un **serveur distant** (machine dans un datacenter), il n'y a souvent pas d'écran ni d'interface graphique. Le shell est la seule façon d'interagir.
- Le shell permet d'**automatiser** des tâches répétitives en écrivant des scripts.
- Comprendre le shell, c'est comprendre comment le système d'exploitation fonctionne vraiment.

> **Question pour la classe :** Avez-vous déjà utilisé un terminal ? Quelle était votre première réaction ?

---

## 1. Qu'est-ce que le shell ?

### 1.1 Terminal, shell, console : faisons le point

Ces trois mots sont souvent confondus. Voici la distinction :

Le **terminal** (ou *émulateur de terminal*) est le programme qui affiche une fenêtre noire avec du texte. C'est juste une fenêtre — elle n'interprète rien toute seule. Exemples : GNOME Terminal, Konsole, xterm.

Le **shell** est le programme qui tourne *à l'intérieur* du terminal. C'est lui qui lit ce que vous tapez, exécute les commandes, et affiche les résultats. C'est un vrai langage de programmation interprété. Le shell le plus répandu sous Linux est **Bash** (*Bourne Again Shell*). D'autres existent : `zsh`, `fish`, `sh`…

La **console** désigne, à l'origine, le terminal physique directement connecté à la machine (le clavier et l'écran). Par abus de langage, on dit "ouvrir une console" pour dire "ouvrir un terminal".

```
┌─────────────────────────────────────────┐
│  Émulateur de terminal (fenêtre)        │
│  ┌───────────────────────────────────┐  │
│  │  Shell Bash                       │  │
│  │  - lit vos commandes              │  │
│  │  - les exécute                    │  │
│  │  - affiche les résultats          │  │
│  └───────────────────────────────────┘  │
└─────────────────────────────────────────┘
```

### 1.2 Le principe REPL

Le shell fonctionne selon la boucle **REPL** (*Read-Eval-Print-Loop*) :

1. **Read** — Le shell attend que vous tapiez une commande et appuyiez sur Entrée.
2. **Eval** — Il exécute la commande (en lançant le programme correspondant).
3. **Print** — Il affiche le résultat à l'écran.
4. **Loop** — Il recommence et attend la prochaine commande.

### 1.3 L'invite de commande (le prompt)

Quand le shell attend votre saisie, il affiche une ligne appelée **invite de commande** (ou *prompt*). Elle ressemble à ceci :

```
alice@debian:~/Documents$
```

Ce prompt contient plusieurs informations utiles :

- `alice` — le nom de l'utilisateur connecté
- `@debian` — le nom de la machine
- `~/Documents` — le **répertoire courant** (là où vous êtes actuellement dans l'arborescence)
- `$` — indique que vous êtes un utilisateur ordinaire (le symbole `#` indiquerait que vous êtes *root*, l'administrateur)

---

## 2. L'arborescence du système de fichiers Unix

### 2.1 Tout est fichier

La philosophie d'Unix repose sur une idée simple mais puissante : **tout est fichier**. Les documents texte, les images, les programmes exécutables, les périphériques (clavier, disque dur, imprimante), et même les processus en cours d'exécution sont représentés comme des fichiers. Cette uniformité simplifie énormément les choses : pour lire les données d'un périphérique, on lit un fichier ; pour lui envoyer des données, on écrit dans un fichier.

### 2.2 Une arborescence unique

Sur Windows, chaque disque dur a sa propre lettre : `C:\`, `D:\`, etc. Ce sont des arborescences séparées.

Sous Unix/Linux, il n'y a **qu'une seule arborescence**, qui commence à la **racine** notée `/`. Tout — y compris les autres disques durs, les clés USB, les partitions réseau — est *accroché* quelque part dans cette arborescence unique.

```
/
├── bin/          Commandes de base (ls, cp, mv…)
├── boot/         Fichiers de démarrage du système
├── dev/          Périphériques (disques, claviers, écrans…)
├── etc/          Fichiers de configuration du système
├── home/         Répertoires personnels des utilisateurs
│   ├── alice/
│   └── bob/
├── lib/          Bibliothèques partagées
├── media/        Points de montage des disques amovibles (clé USB…)
├── mnt/          Points de montage temporaires
├── opt/          Logiciels optionnels installés manuellement
├── proc/         Informations sur les processus en cours (pseudo-fichiers)
├── root/         Répertoire personnel de l'administrateur (root)
├── sbin/         Commandes système réservées à l'administrateur
├── srv/          Données des services (web, ftp…)
├── tmp/          Fichiers temporaires (effacés au redémarrage)
├── usr/          Programmes et données des utilisateurs
│   ├── bin/      La plupart des commandes installées
│   ├── lib/
│   └── share/    Données partagées (docs, icônes…)
└── var/          Données variables (logs, bases de données…)
    └── log/      Journaux système
```

### 2.3 Les répertoires importants expliqués

**`/home`** — C'est là que vivent les utilisateurs. Chaque utilisateur possède un sous-répertoire, par exemple `/home/alice`. Ce répertoire est souvent noté `~` (tilde) dans le shell : `~` est un raccourci pour `/home/alice` quand on est connecté en tant qu'Alice.

**`/etc`** — Contient les fichiers de **configuration** de tous les programmes et services. Exemples : `/etc/hostname` contient le nom de la machine ; `/etc/passwd` contient la liste des utilisateurs (mais pas les mots de passe, qui sont dans `/etc/shadow`).

**`/bin` et `/usr/bin`** — Contiennent les **programmes exécutables**. Quand vous tapez `ls`, le shell cherche et trouve le fichier `/usr/bin/ls`.

**`/dev`** — Contient des fichiers spéciaux représentant les **périphériques**. Par exemple, `/dev/sda` représente le premier disque dur. `/dev/null` est un fichier spécial qui avale tout ce qu'on y écrit sans rien conserver — très utile pour supprimer des sorties indésirables.

**`/proc`** — Contient des **pseudo-fichiers** qui donnent des informations en temps réel sur le système et les processus. Ce ne sont pas de vrais fichiers sur le disque : leur contenu est généré à la volée par le noyau.

```bash
# Exemple : le "fichier" /proc/cpuinfo contient des infos sur le processeur
$ cat /proc/cpuinfo | head -10
processor   : 0
vendor_id   : GenuineIntel
model name  : Intel(R) Core(TM) i5-8250U CPU @ 1.60GHz
cpu MHz     : 1800.000

# /proc/meminfo : informations sur la mémoire RAM
$ cat /proc/meminfo | head -5
MemTotal:       8062524 kB
MemFree:        2341200 kB
MemAvailable:   4120400 kB
```

**`/tmp`** — Répertoire pour les **fichiers temporaires**. Tout programme peut y créer des fichiers. Son contenu est effacé à chaque redémarrage.

**`/var/log`** — Contient les **journaux** (*logs*) du système et des services. Si quelque chose ne fonctionne pas, c'est ici qu'on cherche des indices.

```bash
# Afficher les dernières lignes du journal système
$ tail -20 /var/log/syslog
```

> **Question pour la classe :** Pourquoi est-il logique que `/tmp` soit effacé au redémarrage ? Donnez un exemple de programme qui aurait besoin d'y créer un fichier.

### 2.4 Chemins absolus et chemins relatifs

Pour désigner un fichier, il existe deux façons d'écrire son **chemin** (*path*).

Un **chemin absolu** part toujours de la racine `/` et décrit le chemin complet :

```
/home/alice/Documents/cours_nsi/programme.py
```

Un **chemin relatif** part du **répertoire courant** (là où vous êtes) :

```
# Si le répertoire courant est /home/alice
Documents/cours_nsi/programme.py

# Si le répertoire courant est /home/alice/Documents
cours_nsi/programme.py
```

Deux raccourcis importants :

- `.` (un point) désigne le **répertoire courant** lui-même
- `..` (deux points) désigne le **répertoire parent** (un niveau au-dessus)

```bash
# Exemples de chemins relatifs avec .. et .
./mon_script.sh         # le fichier mon_script.sh dans le répertoire courant
../autre_dossier/       # un dossier voisin
../../tmp/              # deux niveaux au-dessus, puis dans tmp/
```

> **Question pour la classe :** Si le répertoire courant est `/home/alice/Documents/NSI`, quel est le chemin absolu désigné par `../../Images` ?

---

## 3. Se déplacer et explorer

### 3.1 Savoir où on est : `pwd`

`pwd` (*Print Working Directory*) affiche le chemin absolu du répertoire courant.

```bash
$ pwd
/home/alice/Documents
```

### 3.2 Lister le contenu : `ls`

`ls` (*list*) affiche le contenu d'un répertoire.

```bash
# Lister le répertoire courant
$ ls
cours_nsi  images  notes.txt  script.py

# Lister un répertoire particulier
$ ls /etc

# Afficher les détails (permissions, taille, date)
$ ls -l
total 24
drwxr-xr-x 2 alice alice 4096 15 oct. 14:30 cours_nsi
drwxr-xr-x 2 alice alice 4096 12 oct. 09:15 images
-rw-r--r-- 1 alice alice  512 14 oct. 17:42 notes.txt
-rwxr-xr-x 1 alice alice  248 13 oct. 11:00 script.py

# Afficher les fichiers cachés (ceux dont le nom commence par .)
$ ls -a
.  ..  .bashrc  .profile  cours_nsi  images  notes.txt

# Combiner les options : détails + cachés + taille lisible
$ ls -lah
```

**Lecture de `ls -l` :**

```
-rw-r--r-- 1 alice alice  512 14 oct. 17:42 notes.txt
│          │ │     │      │   │              └─ nom du fichier
│          │ │     │      │   └─ date de modification
│          │ │     │      └─ taille (en octets ici)
│          │ │     └─ groupe propriétaire
│          │ └─ utilisateur propriétaire
│          └─ nombre de liens
└─ permissions (voir section 7)
```

Le premier caractère indique le **type** :
- `-` : fichier ordinaire
- `d` : répertoire (*directory*)
- `l` : lien symbolique (*symlink*)

### 3.3 Se déplacer : `cd`

`cd` (*Change Directory*) change le répertoire courant.

```bash
# Aller dans un répertoire (chemin relatif)
$ cd cours_nsi

# Aller dans un répertoire (chemin absolu)
$ cd /home/alice/Documents

# Revenir au répertoire personnel (~)
$ cd
$ cd ~

# Remonter d'un niveau (répertoire parent)
$ cd ..

# Remonter de deux niveaux
$ cd ../..

# Aller dans le répertoire précédent (utile pour faire l'aller-retour)
$ cd -
```

### 3.4 Lire le contenu d'un fichier

```bash
# Afficher tout le contenu d'un fichier
$ cat notes.txt

# Afficher avec numéros de lignes
$ cat -n notes.txt

# Afficher page par page (espace = page suivante, q = quitter)
$ less notes.txt
$ more notes.txt

# Afficher les N premières lignes (10 par défaut)
$ head notes.txt
$ head -5 notes.txt

# Afficher les N dernières lignes (utile pour les logs)
$ tail notes.txt
$ tail -20 /var/log/syslog

# Suivre un fichier en temps réel (pratique pour les logs)
$ tail -f /var/log/syslog
```

> **Question pour la classe :** Quelle commande utiliseriez-vous pour afficher les 3 dernières lignes d'un fichier `resultats.csv` ?

---

## 4. Gérer fichiers et répertoires

### 4.1 Créer

```bash
# Créer un répertoire
$ mkdir mon_projet
$ mkdir -p projets/nsi/tp1   # -p crée les répertoires intermédiaires si besoin

# Créer un fichier vide (ou mettre à jour la date si existe déjà)
$ touch nouveau_fichier.txt

# Créer un fichier avec du contenu directement
$ echo "Bonjour NSI" > fichier.txt
```

### 4.2 Copier, déplacer, renommer

```bash
# Copier un fichier
$ cp source.txt destination.txt

# Copier dans un répertoire
$ cp script.py ~/sauvegardes/

# Copier un répertoire entier (avec -r pour récursif)
$ cp -r mon_projet/ sauvegardes/

# Déplacer (ou renommer) un fichier
$ mv ancien_nom.txt nouveau_nom.txt

# Déplacer dans un répertoire
$ mv rapport.txt ~/Documents/

# Renommer un répertoire
$ mv tp_brouillon/ tp_final/
```

> **Attention :** Sous Linux, il n'y a pas de corbeille depuis le terminal. `rm` supprime définitivement.

### 4.3 Supprimer

```bash
# Supprimer un fichier
$ rm fichier.txt

# Supprimer plusieurs fichiers
$ rm fichier1.txt fichier2.txt

# Supprimer un répertoire vide
$ rmdir dossier_vide/

# Supprimer un répertoire et tout son contenu (DANGEREUX)
$ rm -r mon_dossier/

# -i demande confirmation avant chaque suppression
$ rm -i fichier_important.txt
```

> **Question pour la classe :** Pourquoi la commande `rm -rf /` est-elle considérée comme la commande la plus dangereuse qui existe sous Linux ?

### 4.4 Rechercher des fichiers : `find`

```bash
# Chercher par nom dans le répertoire courant et ses sous-répertoires
$ find . -name "*.py"
./cours_nsi/script.py
./tp1/solution.py

# Chercher dans /home
$ find /home -name "rapport.pdf"

# Chercher les répertoires uniquement
$ find . -type d

# Chercher les fichiers modifiés dans les 7 derniers jours
$ find . -mtime -7

# Chercher et exécuter une commande sur chaque résultat
$ find . -name "*.txt" -exec wc -l {} \;
```

---

## 5. Afficher et manipuler du texte

### 5.1 `echo` : afficher du texte

```bash
$ echo "Bonjour tout le monde"
Bonjour tout le monde

$ echo "Mon répertoire courant est : $(pwd)"
Mon répertoire courant est : /home/alice/Documents
```

### 5.2 `wc` : compter

```bash
# Compter lignes, mots, caractères
$ wc notes.txt
  42  185  1024 notes.txt
#  │    │    └─ octets
#  │    └─ mots
#  └─ lignes

$ wc -l notes.txt    # lignes seulement
$ wc -w notes.txt    # mots seulement
```

### 5.3 `grep` : chercher dans un fichier

`grep` (*Global Regular Expression Print*) cherche des lignes contenant un motif.

```bash
# Chercher les lignes contenant "erreur"
$ grep "erreur" journal.txt

# Sans tenir compte des majuscules/minuscules
$ grep -i "erreur" journal.txt

# Afficher le numéro de ligne
$ grep -n "def " mon_script.py

# Chercher dans tous les fichiers .py du répertoire courant
$ grep -r "import os" *.py

# Afficher les lignes qui NE contiennent PAS le motif
$ grep -v "^#" script.py   # affiche toutes les lignes sauf les commentaires
```

### 5.4 `sort` : trier

```bash
# Trier alphabétiquement
$ sort prenoms.txt

# Trier en ordre inverse
$ sort -r prenoms.txt

# Trier numériquement
$ sort -n scores.txt

# Trier et supprimer les doublons
$ sort -u liste.txt
```

### 5.5 `uniq` : supprimer les doublons consécutifs

```bash
# Supprimer les lignes dupliquées consécutives
$ uniq liste.txt

# Compter les occurrences
$ sort liste.txt | uniq -c | sort -rn
```

---

## 6. Redirections et pipes : la puissance du shell

C'est l'une des idées les plus brillantes d'Unix : chaque programme lit depuis une **entrée standard** et écrit vers une **sortie standard**. On peut brancher la sortie d'un programme sur l'entrée d'un autre, comme des tuyaux.

### 6.1 Les trois flux standards

Chaque processus dispose de trois flux de données :

| Flux | Numéro | Par défaut |
|------|--------|------------|
| `stdin` (entrée standard) | 0 | Le clavier |
| `stdout` (sortie standard) | 1 | L'écran |
| `stderr` (sortie d'erreur) | 2 | L'écran |

### 6.2 Redirections vers des fichiers

```bash
# Rediriger stdout vers un fichier (crée ou écrase)
$ ls -l > liste_fichiers.txt

# Rediriger stdout en AJOUTANT à la fin du fichier
$ echo "Nouvelle ligne" >> journal.txt

# Rediriger stderr vers un fichier
$ commande_qui_peut_echouer 2> erreurs.txt

# Rediriger stdout ET stderr vers un fichier
$ commande 2>&1 > tout.txt
$ commande > tout.txt 2>&1    # équivalent

# Jeter la sortie dans /dev/null (silencieux)
$ commande_bavarde > /dev/null

# Lire l'entrée depuis un fichier
$ wc -l < mon_fichier.txt
```

### 6.3 Le pipe `|` : brancher des programmes

Le pipe `|` branche la sortie d'un programme directement sur l'entrée du suivant, sans fichier intermédiaire.

```
commande1 | commande2 | commande3
```

```bash
# Lister les processus et chercher ceux qui contiennent "python"
$ ps aux | grep python

# Compter le nombre de fichiers .py dans le répertoire courant
$ ls *.py | wc -l

# Afficher les 10 fichiers les plus volumineux
$ du -h . | sort -rh | head -10

# Afficher les 5 mots les plus fréquents dans un fichier
$ cat texte.txt | tr ' ' '\n' | sort | uniq -c | sort -rn | head -5

# Lister les utilisateurs connectés et les trier
$ who | sort

# Afficher les lignes d'un fichier CSV contenant "Paris", triées
$ cat contacts.csv | grep "Paris" | sort
```

> **Question pour la classe :** Décomposez la commande `cat texte.txt | tr ' ' '\n' | sort | uniq -c | sort -rn | head -5` étape par étape. Que fait chaque maillon de la chaîne ?

**Exemple plus long — analyse d'un fichier de logs :**

```bash
# Combien d'erreurs dans le log d'aujourd'hui ?
$ grep "ERROR" /var/log/app.log | wc -l

# Quelles sont les 3 erreurs les plus fréquentes ?
$ grep "ERROR" /var/log/app.log | cut -d' ' -f5- | sort | uniq -c | sort -rn | head -3
```

---

## 7. Permissions et utilisateurs

### 7.1 Le système multi-utilisateurs

Linux est un système **multi-utilisateurs** : plusieurs personnes peuvent avoir des comptes sur la même machine. Chaque fichier appartient à un utilisateur et à un groupe. Des **permissions** contrôlent qui a le droit de faire quoi.

```bash
# Qui suis-je ?
$ whoami
alice

# À quels groupes j'appartiens ?
$ groups
alice sudo adm dialout

# Quel est mon identifiant numérique ?
$ id
uid=1000(alice) gid=1000(alice) groupes=1000(alice),27(sudo)
```

### 7.2 Lire les permissions

La colonne de permissions dans `ls -l` contient 10 caractères :

```
-rwxr-xr--
│└──┴──┴──
│  │  │  └─ permissions des "autres" (tout le monde)
│  │  └─── permissions du groupe
│  └────── permissions du propriétaire
└───────── type (- fichier, d répertoire, l lien)
```

Chaque groupe de 3 caractères peut contenir `r` (lecture), `w` (écriture), `x` (exécution), ou `-` (absence de permission).

```bash
$ ls -l
-rwxr-xr-- 1 alice dev 248 oct. 13 script.py
drwxr-x--- 2 alice dev 4096 oct. 12 projet/
```

**Lecture de `-rwxr-xr--` :**

| Qui | Permissions | Signification |
|-----|-------------|---------------|
| alice (propriétaire) | `rwx` | Peut lire, écrire, exécuter |
| groupe dev | `r-x` | Peut lire et exécuter, mais pas modifier |
| autres | `r--` | Peut seulement lire |

### 7.3 Modifier les permissions : `chmod`

`chmod` (*change mode*) modifie les permissions. Il existe deux syntaxes : symbolique et numérique.

**Syntaxe symbolique :**

```bash
# Ajouter le droit d'exécution au propriétaire
$ chmod u+x script.py

# Retirer le droit d'écriture au groupe
$ chmod g-w script.py

# Donner la lecture à tout le monde
$ chmod a+r fichier.txt

# u=user, g=group, o=others, a=all
# +=ajoute, -=retire, ==fixe exactement
```

**Syntaxe numérique (octale) :**

Chaque permission est codée sur 3 bits : r=4, w=2, x=1. On additionne.

```
rwx = 4+2+1 = 7
r-x = 4+0+1 = 5
r-- = 4+0+0 = 4
--- = 0
```

```bash
# rwxr-xr-- = 754
$ chmod 754 script.py

# Cas courants :
$ chmod 755 script.sh    # rwxr-xr-x : exécutable par tous, modifiable par le proprio
$ chmod 644 document.txt # rw-r--r-- : lisible par tous, modifiable par le proprio
$ chmod 600 secret.txt   # rw------- : accessible uniquement par le proprio
$ chmod 700 mon_dossier/ # rwx------ : répertoire privé
```

> **Question pour la classe :** Quel est le problème de sécurité si un fichier contenant un mot de passe a les permissions `rw-r--r--` ?

### 7.4 Changer le propriétaire : `chown`

```bash
# Changer le propriétaire
$ chown bob fichier.txt           # nécessite souvent sudo

# Changer propriétaire et groupe
$ chown bob:developpeurs projet/

# Récursivement sur tout un répertoire
$ chown -R alice:alice /home/alice/
```

### 7.5 `sudo` : exécuter en tant qu'administrateur

Certaines opérations nécessitent les droits administrateur (*root*). `sudo` (*superuser do*) permet à un utilisateur autorisé d'exécuter une commande avec ces droits.

```bash
# Installer un paquet (nécessite les droits root)
$ sudo apt install htop

# Éditer un fichier de configuration système
$ sudo nano /etc/hosts

# Devenir root le temps d'une session (à utiliser avec précaution)
$ sudo -s
root@debian:#
```

---

## 8. Variables et scripts Bash

### 8.1 Les variables

```bash
# Définir une variable (pas d'espace autour du =)
$ prenom="Alice"
$ age=17

# Lire une variable (avec le $)
$ echo "Bonjour $prenom, tu as $age ans."
Bonjour Alice, tu as 17 ans.

# Variable avec accolades (utile pour éviter l'ambiguïté)
$ echo "Fichier : ${prenom}_rapport.txt"
Fichier : Alice_rapport.txt

# Résultat d'une commande dans une variable
$ date_actuelle=$(date +"%Y-%m-%d")
$ echo "Aujourd'hui : $date_actuelle"
Aujourd'hui : 2025-10-15

# Variables d'environnement importantes
$ echo $HOME        # répertoire personnel
$ echo $USER        # nom d'utilisateur
$ echo $PATH        # liste des répertoires de recherche des commandes
$ echo $SHELL       # shell courant
```

### 8.2 Écrire un script Bash

Un script Bash est un fichier texte contenant une suite de commandes. La première ligne est toujours le **shebang** qui indique quel interpréteur utiliser.

```bash
#!/bin/bash
# Ce commentaire explique ce que fait le script

echo "Bonjour ! Je suis un script Bash."
echo "Je m'exécute dans : $(pwd)"
echo "Nous sommes le : $(date)"
```

Pour l'exécuter :

```bash
# Rendre le script exécutable
$ chmod +x mon_script.sh

# Lancer le script
$ ./mon_script.sh
Bonjour ! Je suis un script Bash.
Je m'exécute dans : /home/alice/Documents
Nous sommes le : mer. 15 oct. 2025 14:32:01 CEST
```

### 8.3 Les arguments d'un script

Un script peut recevoir des **arguments** sur la ligne de commande :

```bash
#!/bin/bash
# Utilisation : ./saluer.sh Alice 17

nom=$1        # $1 = premier argument
age=$2        # $2 = deuxième argument

echo "Bonjour $nom !"
echo "Tu as $age ans."
echo "Ce script s'appelle : $0"
echo "Nombre d'arguments reçus : $#"
```

```bash
$ ./saluer.sh Alice 17
Bonjour Alice !
Tu as 17 ans.
Ce script s'appelle : ./saluer.sh
Nombre d'arguments reçus : 2
```

### 8.4 Conditions

```bash
#!/bin/bash

fichier=$1

if [ -f "$fichier" ]; then
    echo "$fichier existe et c'est un fichier."
    wc -l "$fichier"
elif [ -d "$fichier" ]; then
    echo "$fichier est un répertoire."
    ls "$fichier"
else
    echo "$fichier n'existe pas."
fi
```

Tests courants pour les fichiers :

| Test | Signification |
|------|---------------|
| `-f fichier` | Le fichier existe et est un fichier ordinaire |
| `-d fichier` | Le fichier existe et est un répertoire |
| `-e fichier` | Le fichier existe (peu importe le type) |
| `-r fichier` | Le fichier est lisible |
| `-x fichier` | Le fichier est exécutable |
| `-s fichier` | Le fichier existe et n'est pas vide |

Tests sur les chaînes et les nombres :

```bash
if [ "$a" = "$b" ]; then ...   # chaînes égales
if [ "$a" != "$b" ]; then ...  # chaînes différentes
if [ -z "$a" ]; then ...       # chaîne vide
if [ $x -eq $y ]; then ...     # nombres égaux
if [ $x -gt $y ]; then ...     # x > y
if [ $x -lt $y ]; then ...     # x < y
```

### 8.5 Boucles

```bash
#!/bin/bash

# Boucle for sur une liste
for fruit in pomme poire banane cerise; do
    echo "J'aime les ${fruit}s"
done

# Boucle for sur des fichiers
for fichier in *.py; do
    echo "Script Python trouvé : $fichier"
    wc -l "$fichier"
done

# Boucle while
compteur=1
while [ $compteur -le 5 ]; do
    echo "Tour numéro $compteur"
    compteur=$((compteur + 1))
done

# Boucle for à la C (numérique)
for i in $(seq 1 10); do
    echo "i = $i"
done
```

### 8.6 Un script complet : sauvegarder des fichiers Python

```bash
#!/bin/bash
# sauvegarde_py.sh : copie tous les fichiers .py dans un dossier de sauvegarde

destination="$HOME/sauvegardes_python"
date_heure=$(date +"%Y%m%d_%H%M%S")
dossier_backup="$destination/backup_$date_heure"

# Créer le dossier de sauvegarde
mkdir -p "$dossier_backup"

# Compter les fichiers .py dans le répertoire courant
nb_fichiers=$(ls *.py 2>/dev/null | wc -l)

if [ $nb_fichiers -eq 0 ]; then
    echo "Aucun fichier .py trouvé dans $(pwd)"
    exit 1
fi

echo "Sauvegarde de $nb_fichiers fichier(s) .py..."

# Copier chaque fichier .py
for fichier in *.py; do
    cp "$fichier" "$dossier_backup/"
    echo "  ✓ $fichier sauvegardé"
done

echo "Sauvegarde terminée dans : $dossier_backup"
```

---

## 9. Commandes utiles diverses

### 9.1 Obtenir de l'aide

```bash
# Manuel complet d'une commande (q pour quitter)
$ man ls
$ man grep

# Aide courte intégrée
$ ls --help
$ cp --help

# Chercher une commande dont on ne connaît pas le nom exact
$ man -k "copy file"
$ apropos "copy file"
```

### 9.2 Historique des commandes

```bash
# Afficher l'historique
$ history

# Rappeler la dernière commande contenant "grep"
$ Ctrl+R        # puis taper "grep" pour chercher dans l'historique

# Réexécuter la commande numéro 42 de l'historique
$ !42

# Réexécuter la dernière commande
$ !!
```

### 9.3 Informations sur le système

```bash
# Espace disque utilisé par un répertoire
$ du -sh Documents/
4.2G    Documents/

# Espace disponible sur les disques
$ df -h
Filesystem      Size  Used Avail Use% Mounted on
/dev/sda1        50G   22G   26G  46% /
tmpfs           7.7G  180M  7.5G   3% /dev/shm

# Informations sur le noyau Linux
$ uname -a
Linux debian 6.1.0-13-amd64 #1 SMP x86_64 GNU/Linux

# Depuis combien de temps le système tourne-t-il ?
$ uptime
14:32:01 up 3 days, 2:15,  2 users,  load average: 0.52, 0.48

# Informations sur le CPU
$ lscpu | head -20
```

### 9.4 Liens symboliques : `ln -s`

Un **lien symbolique** est un fichier qui pointe vers un autre fichier — comme un raccourci sous Windows.

```bash
# Créer un lien symbolique
$ ln -s /chemin/vers/original nom_du_lien

# Exemple : créer un raccourci vers un projet souvent utilisé
$ ln -s ~/projets/mon_appli_web/ ~/bureau/mon_appli
$ ls -la ~/bureau/
lrwxrwxrwx 1 alice alice 28 oct. 15 mon_appli -> /home/alice/projets/mon_appli_web/
```

---

## 10. Récapitulatif des commandes essentielles

### Navigation et exploration

```bash
pwd               # Où suis-je ?
ls                # Quoi ici ?
ls -lah           # Détails + cachés + taille lisible
cd chemin         # Aller quelque part
cd ..             # Remonter d'un niveau
cd ~              # Rentrer chez moi
cat fichier       # Lire un fichier
less fichier      # Lire page par page
head -N fichier   # N premières lignes
tail -N fichier   # N dernières lignes
```

### Gestion des fichiers

```bash
mkdir dossier         # Créer un répertoire
touch fichier.txt     # Créer un fichier vide
cp source dest        # Copier
mv source dest        # Déplacer / renommer
rm fichier            # Supprimer (DÉFINITIF)
rm -r dossier/        # Supprimer un répertoire entier
find . -name "*.py"   # Chercher des fichiers
```

### Texte et filtres

```bash
echo "texte"          # Afficher du texte
grep "motif" fichier  # Chercher dans un fichier
sort fichier          # Trier
wc -l fichier         # Compter les lignes
cut -d',' -f1         # Extraire une colonne CSV
```

### Redirections

```bash
commande > fichier    # Écrire la sortie dans un fichier
commande >> fichier   # Ajouter à la fin
commande 2> erreurs   # Rediriger les erreurs
cmd1 | cmd2           # Brancher la sortie de cmd1 sur l'entrée de cmd2
```

### Système et droits

```bash
man commande          # Manuel d'aide
chmod 755 fichier     # Changer les permissions
chown user fichier    # Changer le propriétaire
sudo commande         # Exécuter en tant qu'admin
whoami                # Qui suis-je ?
df -h                 # Espace disque disponible
du -sh dossier/       # Taille d'un dossier
```

---

## 11. Exercices

### Exercice 1 — Exploration de l'arborescence (niveau débutant)

1. Ouvrez un terminal. Quelle est votre position initiale ? Vérifiez avec `pwd`.

2. Affichez le contenu du répertoire `/etc`. Combien de fichiers et dossiers y a-t-il environ ?

3. Affichez le contenu du fichier `/etc/hostname`. Quel est le nom de votre machine ?

4. Affichez les 5 premières lignes de `/etc/passwd`. Que contient ce fichier ? Chaque ligne suit le format `nom:x:uid:gid:info:home:shell`.

5. Sans quitter votre répertoire personnel, affichez le contenu de `/tmp`. Que contient-il ?

6. Répondez : quel chemin relatif permet d'accéder à `/usr/bin` depuis `/home/alice` ?

---

### Exercice 2 — Manipulation de fichiers (niveau débutant)

Réalisez les actions suivantes **uniquement avec des commandes shell** :

1. Créez dans votre répertoire personnel l'arborescence suivante :
```
nsi_bash/
├── tp1/
├── tp2/
└── ressources/
    └── données/
```

2. Dans `nsi_bash/tp1/`, créez un fichier `notes.txt` et écrivez-y "Cours de bash" avec `echo`.

3. Copiez `notes.txt` dans `nsi_bash/tp2/` sous le nom `notes_copie.txt`.

4. Renommez `nsi_bash/ressources/` en `nsi_bash/docs/`.

5. Vérifiez votre arborescence avec `find nsi_bash/ -type f` et `find nsi_bash/ -type d`.

---

### Exercice 3 — Pipes et filtres (niveau intermédiaire)

1. Écrivez une commande qui compte le nombre de fichiers Python (`.py`) dans `/usr/lib/python3/`.

2. Écrivez une commande qui affiche les 5 processus consommant le plus de mémoire. (Indice : `ps aux` + `sort` + `head`).

3. Le fichier `/etc/passwd` contient une ligne par utilisateur. Chaque ligne est séparée par `:`, et le premier champ est le nom d'utilisateur. Écrivez une commande qui :
   - extrait uniquement les noms d'utilisateur (`cut -d: -f1`)
   - les trie alphabétiquement
   - et affiche les 10 premiers

4. Créez un fichier `fruits.txt` contenant : pomme, banane, cerise, pomme, kiwi, banane, pomme (un par ligne). Écrivez une commande qui compte combien de fois chaque fruit apparaît, triée par fréquence décroissante.

---

### Exercice 4 — Script Bash (niveau intermédiaire)

Écrivez un script `infos_systeme.sh` qui affiche un rapport du système :

```
=== Rapport système ===
Date et heure   : 2025-10-15 14:32:01
Utilisateur     : alice
Machine         : debian
Répertoire      : /home/alice
Espace disque   : 26G disponible sur /
Nombre de processus actifs : 142
```

Toutes ces informations doivent être obtenues dynamiquement (via des commandes) — pas écrites en dur.

---

### Exercice 5 — Permissions (niveau intermédiaire)

1. Créez un fichier `secret.txt`. Donnez-lui les permissions `600`. Vérifiez avec `ls -l`. Que signifient ces permissions ?

2. Créez un script `bonjour.sh` contenant `echo "Bonjour !"`. Essayez de l'exécuter : `./bonjour.sh`. Que se passe-t-il ? Résolvez le problème.

3. Quelle est la différence entre les permissions `rwxr-xr-x` et `rwx------` sur un répertoire ? Quand utiliser l'un ou l'autre ?

4. Convertissez ces permissions en notation octale : `rw-r--r--`, `rwxrwxrwx`, `r--------`.

---

### Exercice 6 — Défi : script d'organisation automatique

Écrivez un script `organiser.sh` qui, dans le répertoire courant :

1. Crée trois sous-répertoires : `textes/`, `scripts/`, `autres/`
2. Déplace tous les fichiers `.txt` dans `textes/`
3. Déplace tous les fichiers `.py` et `.sh` dans `scripts/`
4. Déplace tout le reste (sauf les répertoires créés) dans `autres/`
5. Affiche un résumé du nombre de fichiers déplacés dans chaque catégorie

Testez votre script en créant d'abord quelques fichiers de test avec `touch`.

---

## 12. Variables d'environnement

### 12.1 Qu'est-ce que l'environnement ?

Quand un processus démarre, le noyau lui transmet un ensemble de variables appelées **variables d'environnement**. Ce sont des paires `NOM=valeur` accessibles par tous les programmes. Elles permettent de configurer le comportement des programmes sans modifier leur code.

```bash
# Afficher toutes les variables d'environnement
$ env

# Afficher une variable spécifique
$ echo $PATH
/usr/local/bin:/usr/bin:/bin:/usr/local/sbin:/sbin:/home/alice/.local/bin

$ echo $HOME
/home/alice

$ echo $USER
alice

$ echo $SHELL
/bin/bash

$ echo $LANG
fr_FR.UTF-8
```

### 12.2 `PATH` : comment le shell trouve vos commandes

La variable `PATH` est l'une des plus importantes. Elle contient une liste de répertoires séparés par `:`. Quand vous tapez une commande comme `python3`, le shell cherche un fichier exécutable de ce nom dans chacun de ces répertoires, dans l'ordre.

```bash
$ echo $PATH
/usr/local/bin:/usr/bin:/bin:/home/alice/.local/bin

# Où exactement se trouve la commande python3 ?
$ which python3
/usr/bin/python3

$ which ls
/usr/bin/ls

# Ajouter un répertoire à PATH (pour la session en cours uniquement)
$ export PATH="$PATH:/home/alice/mes_scripts"
```

> **Question pour la classe :** Que se passe-t-il si vous tapez une commande dont le fichier exécutable se trouve dans `/opt/monlogiciel/bin/` mais que ce répertoire n'est pas dans `PATH` ?

### 12.3 Définir et exporter des variables

```bash
# Variable locale (visible uniquement dans le shell courant)
$ ma_variable="bonjour"
$ echo $ma_variable
bonjour

# Lancer un sous-processus : la variable locale n'y est pas visible
$ bash -c 'echo $ma_variable'
                               # rien : la variable n'est pas transmise

# export : rendre la variable visible dans les processus fils
$ export ma_variable="bonjour"
$ bash -c 'echo $ma_variable'
bonjour

# Définir et exporter en une seule ligne
$ export PROJET="/home/alice/projets/nsi"
$ cd $PROJET
```

### 12.4 Le fichier `.bashrc`

Le fichier `~/.bashrc` est un script Bash exécuté automatiquement à chaque ouverture d'un terminal. C'est là qu'on place les configurations permanentes : variables d'environnement, alias, personnalisation du prompt.

```bash
# Afficher le contenu de son .bashrc
$ cat ~/.bashrc

# Modifier son .bashrc (avec nano par exemple)
$ nano ~/.bashrc
```

Exemple de contenu utile dans `.bashrc` :

```bash
# ~/.bashrc — configuration personnelle

# Alias pratiques
alias ll='ls -lah'
alias la='ls -A'
alias ..='cd ..'
alias ...='cd ../..'
alias grep='grep --color=auto'
alias python='python3'

# Variables d'environnement personnelles
export EDITOR='nano'
export PROJETS="$HOME/projets"

# Personnalisation du prompt (couleurs)
PS1='\[\e[32m\]\u@\h\[\e[0m\]:\[\e[34m\]\w\[\e[0m\]\$ '
```

Après avoir modifié `.bashrc`, il faut le **recharger** :

```bash
$ source ~/.bashrc
# ou équivalent :
$ . ~/.bashrc
```

### 12.5 Les alias

Un **alias** est un raccourci pour une commande longue ou souvent utilisée.

```bash
# Définir un alias (valable pour la session en cours)
$ alias ll='ls -lah'
$ alias maj='sudo apt update && sudo apt upgrade'
$ alias nettoyer='find . -name "*.pyc" -delete'

# Utiliser l'alias
$ ll
total 48K
drwxr-xr-x  5 alice alice 4.0K 15 oct. 14:32 .
...

# Voir tous les alias définis
$ alias

# Supprimer un alias
$ unalias ll
```

Pour les rendre permanents, on les ajoute dans `~/.bashrc`.

---

## 13. Expressions régulières avec `grep`

### 13.1 Qu'est-ce qu'une expression régulière ?

Une **expression régulière** (ou *regex*) est un motif qui décrit un ensemble de chaînes de caractères. C'est un outil très puissant pour rechercher, filtrer, ou valider du texte.

`grep` supporte les expressions régulières. Avec l'option `-E` (ou `egrep`), on accède aux expressions étendues.

### 13.2 Les métacaractères de base

| Caractère | Signification | Exemple |
|-----------|---------------|---------|
| `.` | N'importe quel caractère (sauf retour à la ligne) | `a.c` correspond à `abc`, `axc`, `a3c`… |
| `*` | 0 ou plusieurs fois le caractère précédent | `ab*c` : `ac`, `abc`, `abbc`… |
| `+` | 1 ou plusieurs fois (avec `-E`) | `ab+c` : `abc`, `abbc`… mais pas `ac` |
| `?` | 0 ou 1 fois (avec `-E`) | `colou?r` : `color` ou `colour` |
| `^` | Début de ligne | `^def` : lignes commençant par `def` |
| `$` | Fin de ligne | `\.py$` : lignes finissant par `.py` |
| `[]` | Un caractère parmi ceux listés | `[aeiou]` : une voyelle |
| `[^]` | Un caractère absent de la liste | `[^0-9]` : pas un chiffre |
| `\|` | Ou (avec `-E` : `|`) | `chat\|chien` : `chat` ou `chien` |
| `\b` | Frontière de mot | `\bpython\b` : le mot exact `python` |

### 13.3 Exemples concrets

```bash
# Chercher les lignes qui commencent par "import"
$ grep "^import" mon_script.py

# Chercher les lignes qui finissent par ":"
$ grep ":$" mon_script.py

# Chercher les lignes contenant un nombre
$ grep "[0-9]" fichier.txt

# Chercher les adresses email (simplifiées)
$ grep -E "[a-zA-Z0-9]+@[a-zA-Z0-9]+\.[a-zA-Z]+" contacts.txt

# Chercher les lignes contenant "def" suivi de n'importe quoi puis "("
$ grep -E "^def .+\(" mon_script.py

# Chercher "python" ou "Python"
$ grep -E "[Pp]ython" fichier.txt
$ grep -i "python" fichier.txt    # plus simple avec -i

# Afficher les lignes NE contenant PAS de commentaire Python
$ grep -v "^#" script.py | grep -v "^$"
#                                   └─ supprime aussi les lignes vides

# Compter les fonctions définies dans un script Python
$ grep -c "^def " script.py
```

### 13.4 Wildcards du shell vs expressions régulières

Attention à ne pas confondre les **wildcards du shell** (expansion de noms de fichiers) avec les **expressions régulières** :

```bash
# Wildcard shell : * signifie "n'importe quoi"
$ ls *.py          # tous les fichiers .py — c'est le SHELL qui développe *.py

# Expression régulière : .* signifie "n'importe quel caractère, 0 ou plusieurs fois"
$ grep "def.*self" script.py    # lignes avec "def" puis plus tard "self"
```

```bash
# Wildcards shell courants :
*       # n'importe quelle séquence de caractères
?       # un seul caractère quelconque
[abc]   # un parmi a, b, c
[a-z]   # un caractère entre a et z

# Exemples :
$ ls rapport_?.txt       # rapport_1.txt, rapport_a.txt…
$ ls tp[123]/            # tp1/, tp2/, tp3/
$ rm *.pyc               # supprimer tous les .pyc
```

---

## 14. Entrées/sorties avancées

### 14.1 `tee` : écrire et afficher en même temps

`tee` lit l'entrée standard, l'affiche **et** l'écrit dans un fichier simultanément. Très utile pour garder une trace.

```bash
# Afficher ET sauvegarder la liste des processus
$ ps aux | tee processus.txt

# Compiler ET sauvegarder les erreurs, tout en les voyant
$ make 2>&1 | tee compilation.log

# Ajouter plutôt qu'écraser
$ commande | tee -a journal.log
```

### 14.2 `cut` : extraire des colonnes

```bash
# Extraire le premier champ (délimiteur = :) de /etc/passwd
$ cut -d: -f1 /etc/passwd
root
daemon
alice
bob

# Extraire les champs 1 et 3
$ cut -d: -f1,3 /etc/passwd

# Extraire des caractères par position
$ echo "Bonjour tout le monde" | cut -c1-7
Bonjour

# Analyser un fichier CSV
$ cat notes.csv
alice,15,12,18
bob,10,14,9

$ cut -d, -f1 notes.csv    # les noms
alice
bob

$ cut -d, -f2- notes.csv   # toutes les notes (du 2ème champ à la fin)
15,12,18
10,14,9
```

### 14.3 `tr` : transformer des caractères

```bash
# Convertir en majuscules
$ echo "bonjour nsi" | tr 'a-z' 'A-Z'
BONJOUR NSI

# Remplacer les espaces par des retours à la ligne
$ echo "un deux trois quatre" | tr ' ' '\n'
un
deux
trois
quatre

# Supprimer des caractères
$ echo "B-o-n-j-o-u-r" | tr -d '-'
Bonjour

# Compresser les espaces multiples en un seul
$ echo "trop    d'espaces" | tr -s ' '
trop d'espaces
```

### 14.4 `sed` : éditeur de flux

`sed` (*Stream Editor*) modifie du texte ligne par ligne. C'est un outil très puissant pour transformer des fichiers sans les ouvrir.

```bash
# Remplacer la première occurrence de "python" par "Python3" sur chaque ligne
$ sed 's/python/Python3/' script.py

# Remplacer TOUTES les occurrences (flag g = global)
$ sed 's/python/Python3/g' script.py

# Modifier directement le fichier (-i = in-place)
$ sed -i 's/http:/https:/g' config.txt

# Supprimer les lignes vides
$ sed '/^$/d' fichier.txt

# Supprimer les commentaires Python (lignes commençant par #)
$ sed '/^#/d' script.py

# Afficher uniquement les lignes 5 à 10
$ sed -n '5,10p' fichier.txt

# Ajouter un préfixe à chaque ligne
$ sed 's/^/>>> /' fichier.txt
```

**Exemple pratique :** renommer un symbole dans tout un projet Python

```bash
# Remplacer "ancien_nom" par "nouveau_nom" dans tous les fichiers .py
$ find . -name "*.py" -exec sed -i 's/ancien_nom/nouveau_nom/g' {} \;
```

### 14.5 `awk` : traitement de colonnes

`awk` est un mini-langage de programmation spécialisé dans le traitement de texte structuré en colonnes.

```bash
# Afficher la première colonne
$ awk '{print $1}' fichier.txt

# Afficher les colonnes 1 et 3
$ awk '{print $1, $3}' fichier.txt

# Délimiteur personnalisé (comme cut)
$ awk -F: '{print $1}' /etc/passwd

# Afficher les lignes où la 2ème colonne est supérieure à 10
$ awk '$2 > 10' notes.csv

# Calculer la moyenne de la 2ème colonne
$ awk -F, '{sum += $2; count++} END {print "Moyenne:", sum/count}' notes.csv

# Afficher la taille totale des fichiers .py
$ ls -l *.py | awk '{total += $5} END {print "Total:", total, "octets"}'
```

> **Question pour la classe :** Avec la commande `ps aux`, comment extraire uniquement les colonnes PID et nom de commande (`COMMAND`) en utilisant `awk` ?

---

## 15. Bash et Python : travailler ensemble

L'un des grands intérêts du shell en NSI est qu'il permet d'**orchestrer** des programmes Python, de traiter leurs sorties, et d'automatiser des pipelines de traitement de données.

### 15.1 Lancer Python depuis Bash

```bash
# Exécuter un script
$ python3 mon_script.py

# Passer des arguments au script
$ python3 traitement.py fichier_entree.csv fichier_sortie.csv

# Exécuter une ligne Python directement
$ python3 -c "print(2 ** 10)"
1024

$ python3 -c "import math; print(math.pi)"
3.141592653589793

# Récupérer le résultat dans une variable Bash
$ resultat=$(python3 -c "print(sum(range(1, 101)))")
$ echo "La somme est : $resultat"
La somme est : 5050
```

### 15.2 Récupérer la sortie Python dans un pipe

```bash
# Un script Python qui génère des données
# (contenu de generer_nombres.py)
# import random
# for _ in range(20):
#     print(random.randint(1, 100))

# Utiliser sa sortie dans un pipeline Bash
$ python3 generer_nombres.py | sort -n | head -5    # les 5 plus petits
$ python3 generer_nombres.py | sort -n | tail -5    # les 5 plus grands
$ python3 generer_nombres.py | wc -l                # compter les lignes
$ python3 generer_nombres.py | awk '{s+=$1} END {print s}'  # somme
```

### 15.3 Lire depuis `stdin` en Python

Un script Python peut lire ce qu'on lui envoie via un pipe, en lisant `sys.stdin` :

```python
# lire_stdin.py
import sys

total = 0
compteur = 0

for ligne in sys.stdin:
    ligne = ligne.strip()
    if ligne:
        total += int(ligne)
        compteur += 1

if compteur > 0:
    print(f"Somme    : {total}")
    print(f"Nombre   : {compteur}")
    print(f"Moyenne  : {total / compteur:.2f}")
```

```bash
# Utiliser le script dans un pipeline
$ python3 generer_nombres.py | python3 lire_stdin.py
Somme    : 1043
Nombre   : 20
Moyenne  : 52.15

# Ou depuis un fichier
$ python3 lire_stdin.py < nombres.txt
```

### 15.4 Passer des variables Bash à Python

```bash
#!/bin/bash

fichier="$1"
seuil=50

# Passer des variables bash comme arguments Python
$ python3 - <<EOF
import sys

fichier = "$fichier"
seuil = $seuil

print(f"Analyse de {fichier} avec seuil = {seuil}")
# ... reste du traitement
EOF
```

Version plus propre avec les arguments :

```bash
#!/bin/bash
fichier=$1
seuil=${2:-50}    # valeur par défaut = 50 si pas fourni

python3 analyser.py "$fichier" "$seuil"
```

```python
# analyser.py
import sys

fichier = sys.argv[1]
seuil = int(sys.argv[2])

print(f"Analyse de '{fichier}' avec seuil = {seuil}")
with open(fichier) as f:
    for i, ligne in enumerate(f, 1):
        valeur = float(ligne.strip())
        if valeur > seuil:
            print(f"  Ligne {i} : {valeur} > {seuil}")
```

### 15.5 Script complet : pipeline Bash + Python

```bash
#!/bin/bash
# pipeline_complet.sh
# Télécharge un texte, le traite avec Python, et affiche les résultats

URL="https://www.gutenberg.org/files/84/84-0.txt"  # Frankenstein
FICHIER="/tmp/frankenstein.txt"

echo "=== Analyse de texte ==="
echo ""

# Télécharger si pas déjà présent
if [ ! -f "$FICHIER" ]; then
    echo "Téléchargement..."
    curl -s "$URL" > "$FICHIER"
fi

echo "Fichier : $FICHIER"
echo "Taille  : $(wc -c < "$FICHIER") octets"
echo "Lignes  : $(wc -l < "$FICHIER")"
echo ""

echo "--- 10 mots les plus fréquents (Bash) ---"
cat "$FICHIER" \
    | tr '[:upper:]' '[:lower:]' \
    | tr -cs 'a-z' '\n' \
    | sort \
    | uniq -c \
    | sort -rn \
    | head -10

echo ""
echo "--- Analyse Python ---"
python3 - "$FICHIER" <<'EOF'
import sys
from collections import Counter

fichier = sys.argv[1]
with open(fichier, encoding='utf-8', errors='ignore') as f:
    texte = f.read().lower()

mots = [m for m in texte.split() if len(m) > 5]
compteur = Counter(mots)

print(f"Mots de plus de 5 lettres : {len(mots)}")
print(f"Mots uniques              : {len(compteur)}")
print(f"\nTop 5 mots longs :")
for mot, nb in compteur.most_common(5):
    print(f"  {mot:<20} {nb} fois")
EOF
```

---

## 16. Gestion des processus depuis Bash

Bash permet non seulement de lancer des processus, mais aussi de les surveiller et de les contrôler. Ce chapitre complète le cours sur les processus Unix.

### 16.1 Récupérer le PID d'un processus lancé

```bash
# $! contient le PID du dernier processus lancé en arrière-plan
$ python3 long_calcul.py &
[1] 1337

$ echo "PID du processus : $!"
PID du processus : 1337

# Sauvegarder le PID pour l'utiliser plus tard
$ python3 serveur.py &
PID_SERVEUR=$!
echo $PID_SERVEUR > /tmp/serveur.pid

# Plus tard, pour l'arrêter proprement
$ kill $(cat /tmp/serveur.pid)
```

### 16.2 Attendre qu'un processus se termine

```bash
#!/bin/bash

echo "Lancement de trois calculs en parallèle..."

python3 calcul_a.py &
PID_A=$!

python3 calcul_b.py &
PID_B=$!

python3 calcul_c.py &
PID_C=$!

echo "PIDs : $PID_A, $PID_B, $PID_C"
echo "En attente de la fin des trois calculs..."

wait $PID_A && echo "Calcul A terminé."
wait $PID_B && echo "Calcul B terminé."
wait $PID_C && echo "Calcul C terminé."

echo "Tous les calculs sont terminés. Traitement des résultats..."
```

### 16.3 Vérifier le code de retour

Toute commande retourne un **code de retour** (*exit code*) : `0` signifie succès, n'importe quelle autre valeur signifie une erreur. Ce code est accessible via `$?`.

```bash
$ ls /home/alice
[affiche le contenu]
$ echo $?
0        # succès

$ ls /dossier_inexistant
ls: cannot access '/dossier_inexistant': No such file or directory
$ echo $?
2        # erreur

# Utiliser $? dans un script
$ python3 mon_script.py
$ if [ $? -eq 0 ]; then
>     echo "Script terminé avec succès."
> else
>     echo "Le script a échoué !"
> fi
```

En Python, on peut contrôler ce code avec `sys.exit()` :

```python
import sys

try:
    # ... traitement ...
    sys.exit(0)    # succès
except FileNotFoundError as e:
    print(f"Erreur : {e}", file=sys.stderr)
    sys.exit(1)    # échec
```

```bash
#!/bin/bash
# Lancer le script Python et vérifier le résultat
python3 traitement.py donnees.csv

if [ $? -ne 0 ]; then
    echo "ERREUR : le traitement a échoué."
    exit 1
fi

echo "Traitement réussi, on continue..."
```

### 16.4 Exécution conditionnelle : `&&` et `||`

```bash
# Exécuter cmd2 SEULEMENT si cmd1 a réussi (code retour = 0)
$ mkdir nouveau_projet && cd nouveau_projet

# Exécuter cmd2 SEULEMENT si cmd1 a échoué
$ python3 script.py || echo "Le script a échoué !"

# Enchaîner : faire A, puis si A réussit faire B, sinon faire C
$ python3 traitement.py && echo "OK" || echo "ÉCHEC"

# Exemple pratique : compiler et exécuter seulement si la compilation réussit
$ gcc -o programme source.c && ./programme

# Créer un répertoire et y entrer (en une ligne)
$ mkdir -p ~/projets/nouveau && cd ~/projets/nouveau && echo "Prêt !"
```

---

## 17. Outils réseau de base

### 17.1 `ping` : tester la connectivité

```bash
# Envoyer 4 paquets à google.com
$ ping -c 4 google.com
PING google.com (142.250.75.174) 56(84) bytes of data.
64 bytes from fra16s48-in-f14.1e100.net: icmp_seq=1 ttl=118 time=12.3 ms
64 bytes from fra16s48-in-f14.1e100.net: icmp_seq=2 ttl=118 time=11.8 ms

--- google.com ping statistics ---
4 packets transmitted, 4 received, 0% packet loss
rtt min/avg/max/mdev = 11.8/12.0/12.3/0.2 ms
```

### 17.2 `curl` : transférer des données

```bash
# Télécharger le contenu d'une URL
$ curl https://api.github.com/users/torvalds

# Télécharger un fichier
$ curl -O https://exemple.com/fichier.csv

# Télécharger silencieusement
$ curl -s https://exemple.com/data.json

# Faire une requête POST avec des données JSON
$ curl -s -X POST https://api.exemple.com/donnees \
       -H "Content-Type: application/json" \
       -d '{"nom": "alice", "age": 17}'

# Utiliser curl dans un pipeline
$ curl -s https://api.github.com/users/torvalds | python3 -m json.tool
```

### 17.3 `ssh` : connexion distante sécurisée

`ssh` (*Secure Shell*) permet de se connecter à une machine distante et d'y exécuter des commandes, comme si on était physiquement devant elle.

```bash
# Se connecter à une machine distante
$ ssh alice@192.168.1.10
$ ssh alice@serveur.exemple.com

# Exécuter une commande sur la machine distante sans ouvrir un shell interactif
$ ssh alice@serveur.exemple.com "ls -lah /var/www"
$ ssh alice@serveur.exemple.com "python3 /home/alice/script.py"

# Copier un fichier vers une machine distante (scp = secure copy)
$ scp rapport.pdf alice@serveur.exemple.com:/home/alice/Documents/

# Copier un fichier depuis une machine distante
$ scp alice@serveur.exemple.com:/home/alice/resultats.csv .

# Copier un répertoire entier
$ scp -r mon_projet/ alice@serveur.exemple.com:/home/alice/
```

> **Question pour la classe :** Pourquoi est-il important que `ssh` chiffre les communications ? Que risquerait-on avec une connexion non chiffrée comme l'ancien protocole `telnet` ?

---

## 18. Récapitulatif général

### Arborescence Unix à retenir

```
/               Racine — tout part de là
├── /home/      Répertoires des utilisateurs (~)
├── /etc/       Configuration du système
├── /bin/       Commandes de base
├── /usr/bin/   La plupart des programmes installés
├── /tmp/       Fichiers temporaires (effacés au redémarrage)
├── /var/log/   Journaux système
├── /dev/       Périphériques (comme des fichiers)
└── /proc/      Infos en temps réel sur les processus
```

### Toutes les commandes du cours

```bash
# ── Exploration ──────────────────────────────────────
pwd                    # répertoire courant
ls / ls -lah           # lister
cd chemin / cd ..      # naviguer
cat / less / head / tail  # lire des fichiers
find . -name "*.py"    # chercher

# ── Fichiers ─────────────────────────────────────────
mkdir -p               # créer répertoires
touch                  # créer fichier vide
cp / mv / rm / rm -r   # copier, déplacer, supprimer
ln -s                  # lien symbolique

# ── Texte ────────────────────────────────────────────
echo                   # afficher
cat / head / tail       # lire
grep / grep -E         # chercher (avec regex)
sort / uniq -c         # trier, compter
wc -l / -w / -c        # compter
cut -d: -f1            # extraire colonnes
tr 'a-z' 'A-Z'         # transformer
sed 's/ancien/nouveau/g'  # remplacer
awk '{print $1}'       # colonnes avancées

# ── Redirections ─────────────────────────────────────
>                      # écrire dans un fichier
>>                     # ajouter à un fichier
2>                     # rediriger les erreurs
|                      # pipe
tee fichier            # afficher ET écrire

# ── Droits ───────────────────────────────────────────
chmod 755              # changer permissions
chown user             # changer propriétaire
sudo                   # droits administrateur
whoami / groups / id   # infos utilisateur

# ── Processus ────────────────────────────────────────
commande &             # arrière-plan
fg / bg / jobs         # gestion des jobs
$!                     # PID du dernier processus BG
$?                     # code retour
wait                   # attendre un processus
&&  / ||               # exécution conditionnelle

# ── Environnement ────────────────────────────────────
echo $VARIABLE         # lire une variable
export VAR=valeur      # définir et exporter
echo $PATH             # chemin de recherche
which commande         # où se trouve une commande
source ~/.bashrc       # recharger la config
alias ll='ls -lah'     # créer un raccourci

# ── Réseau ───────────────────────────────────────────
ping -c 4 hôte         # tester la connectivité
curl -s URL            # requête HTTP
ssh user@machine       # connexion distante
scp fichier user@m:    # copie distante
```

---

## 19. Exercices supplémentaires

### Exercice 7 — Variables et environnement (niveau débutant)

1. Affichez votre variable `PATH`. Combien de répertoires contient-elle ?

2. Définissez une variable `PRENOM` avec votre prénom. Vérifiez qu'elle est bien définie avec `echo`. Ouvrez un nouveau terminal : la variable est-elle encore là ? Pourquoi ?

3. Ajoutez l'alias `ll='ls -lah'` à votre `.bashrc`. Rechargez le fichier avec `source ~/.bashrc`. Vérifiez que l'alias fonctionne.

4. La commande `which python3` vous donne le chemin de l'interpréteur. Utilisez ce résultat dans une variable, puis affichez la version de Python avec `$PYTHON3 --version`.

---

### Exercice 8 — Expressions régulières (niveau intermédiaire)

Créez un fichier `test_regex.txt` avec ce contenu :

```
alice@lycee.fr
bob.martin@gmail.com
pas_une_adresse
charlie@
@domaine.org
diane@ecole.net
1337
python3.11
version 2.7.18
```

Écrivez des commandes `grep -E` pour :

1. Afficher uniquement les lignes qui ressemblent à des adresses email valides.
2. Afficher les lignes qui contiennent un numéro de version (format `X.Y` ou `X.Y.Z`).
3. Afficher les lignes qui ne contiennent que des chiffres.
4. Afficher les lignes qui contiennent un mot d'au moins 8 caractères.

---

### Exercice 9 — Pipeline d'analyse (niveau intermédiaire)

Créez un fichier `eleves.csv` avec ce contenu :

```
alice,Terminale,15,12,18,10
bob,Premiere,10,14,9,16
charlie,Terminale,18,17,19,20
diane,Premiere,12,8,15,11
eve,Terminale,9,11,14,13
```

Les colonnes sont : `nom, classe, note1, note2, note3, note4`.

Sans écrire de script Python, uniquement avec des commandes Bash :

1. Affichez uniquement les élèves de Terminale.
2. Affichez uniquement les noms (première colonne).
3. Triez le fichier alphabétiquement par nom.
4. Comptez combien d'élèves sont en Première.

Ensuite, écrivez un script Python `statistiques.py` qui lit ce fichier et calcule la moyenne de chaque élève, puis un script Bash qui l'appelle et trie les résultats.

---

### Exercice 10 — Script de surveillance (niveau avancé)

Écrivez un script Bash `surveiller.sh` qui :

1. Prend en argument le nom d'un programme (ex : `python3`) et un seuil de consommation CPU (ex : `50`).
2. Vérifie toutes les 5 secondes si un processus de ce nom consomme plus que le seuil.
3. Si oui, affiche un avertissement avec le PID et la consommation.
4. Demande à l'utilisateur s'il veut tuer le processus (`o/n`).
5. S'arrête proprement quand l'utilisateur appuie sur Ctrl+C (interceptez `SIGINT`).

```bash
# Utilisation :
$ ./surveiller.sh python3 30
Surveillance de python3 (seuil : 30%)
[14:35:02] Alerte ! PID 1337 consomme 45.2% du CPU.
Voulez-vous tuer ce processus ? (o/n) : 
```

---

## 20. Fonctions Bash

### 20.1 Définir et appeler une fonction

Comme en Python, Bash permet de regrouper des commandes dans des **fonctions** réutilisables. Cela évite la répétition et rend les scripts plus lisibles.

```bash
# Définir une fonction
bonjour() {
    echo "Bonjour $1 !"
    echo "Tu as $2 ans."
}

# L'appeler
bonjour "Alice" 17
bonjour "Bob" 16
```

```
Bonjour Alice !
Tu as 17 ans.
Bonjour Bob !
Tu as 16 ans.
```

À l'intérieur d'une fonction, `$1`, `$2`… désignent les **arguments de la fonction** (pas ceux du script).

### 20.2 Valeur de retour

En Bash, une fonction ne peut retourner qu'un **code numérique** (0–255) via `return`. Pour "retourner" du texte, on utilise `echo` et on capture la sortie avec `$()`.

```bash
# Retourner un code de succès/échec
fichier_existe() {
    if [ -f "$1" ]; then
        return 0   # succès : le fichier existe
    else
        return 1   # échec : le fichier n'existe pas
    fi
}

if fichier_existe "rapport.txt"; then
    echo "Le fichier existe."
else
    echo "Le fichier est introuvable."
fi

# "Retourner" une valeur textuelle avec echo + $()
calculer_carre() {
    echo $(( $1 * $1 ))
}

resultat=$(calculer_carre 7)
echo "7² = $resultat"
# 7² = 49
```

### 20.3 Variables locales

Par défaut, les variables définies dans une fonction sont **globales**. Pour éviter les effets de bord, on les déclare `local` :

```bash
compteur=10   # variable globale

incrementer() {
    local compteur=0   # variable locale : ne touche pas la globale
    compteur=$(( compteur + 1 ))
    echo "Compteur local : $compteur"
}

incrementer
echo "Compteur global : $compteur"   # toujours 10
```

### 20.4 Un script bien structuré avec des fonctions

```bash
#!/bin/bash
# analyse_projet.sh — analyse un répertoire de projet Python

# ── Fonctions ──────────────────────────────────────────────────

afficher_titre() {
    local titre="$1"
    echo ""
    echo "=== $titre ==="
}

compter_fichiers() {
    local extension="$1"
    local repertoire="${2:-.}"   # . par défaut
    find "$repertoire" -name "*.$extension" | wc -l
}

lignes_total() {
    local extension="$1"
    find . -name "*.$extension" -exec wc -l {} \; \
        | awk '{total += $1} END {print total}'
}

lister_fonctions_python() {
    grep -rn "^def " --include="*.py" . \
        | sed 's/def //; s/(.*//; s/.*://' \
        | sort -u
}

# ── Programme principal ────────────────────────────────────────

repertoire="${1:-.}"
cd "$repertoire" || { echo "Répertoire introuvable : $repertoire"; exit 1; }

afficher_titre "Analyse du projet : $(pwd)"

echo "Fichiers Python  : $(compter_fichiers py)"
echo "Fichiers Bash    : $(compter_fichiers sh)"
echo "Fichiers texte   : $(compter_fichiers txt)"

afficher_titre "Volume de code Python"
echo "Lignes totales   : $(lignes_total py)"

afficher_titre "Fonctions définies"
lister_fonctions_python

afficher_titre "Derniers fichiers modifiés"
find . -name "*.py" -newer /tmp -printf "%T@ %f\n" 2>/dev/null \
    | sort -rn | head -5 | awk '{print $2}'
```

---

## 21. Gestion des erreurs dans les scripts

### 21.1 Stopper sur erreur : `set -e`

Par défaut, un script Bash continue même si une commande échoue. C'est souvent dangereux. `set -e` arrête le script dès qu'une commande retourne un code non nul.

```bash
#!/bin/bash
set -e   # Arrêter immédiatement en cas d'erreur

echo "Étape 1 : création du répertoire"
mkdir -p /tmp/mon_projet

echo "Étape 2 : copie des fichiers"
cp *.py /tmp/mon_projet/          # si aucun .py → erreur → script s'arrête ici

echo "Étape 3 : traitement"       # cette ligne ne s'exécutera pas en cas d'erreur
python3 traitement.py
```

### 21.2 Variables non définies : `set -u`

```bash
#!/bin/bash
set -u   # Erreur si on utilise une variable non définie

echo $variable_indefinie   # Erreur immédiate : variable_indefinie: unbound variable
```

### 21.3 Combiner les options

Il est courant de démarrer les scripts robustes avec :

```bash
#!/bin/bash
set -euo pipefail
# -e : arrêt sur erreur
# -u : erreur sur variable non définie
# -o pipefail : un pipe échoue si n'importe quelle commande du pipe échoue
```

### 21.4 Trap : nettoyer avant de quitter

`trap` permet d'exécuter du code quand le script reçoit un signal ou se termine. Très utile pour nettoyer des fichiers temporaires.

```bash
#!/bin/bash
set -euo pipefail

# Fichier temporaire
TMPFILE=$(mktemp /tmp/traitement_XXXXXX.csv)

# Nettoyage automatique quoi qu'il arrive (succès, erreur, Ctrl+C)
nettoyer() {
    echo "Nettoyage : suppression de $TMPFILE"
    rm -f "$TMPFILE"
}
trap nettoyer EXIT    # appelé à la sortie, quelle qu'en soit la raison
trap nettoyer INT     # appelé aussi sur Ctrl+C

echo "Fichier temporaire : $TMPFILE"
echo "données,de,traitement" > "$TMPFILE"

# ... traitement ...
python3 traiter.py "$TMPFILE"

echo "Traitement terminé."
# nettoyer() sera appelé automatiquement ici
```

### 21.5 Afficher des messages d'erreur propres

```bash
#!/bin/bash

# Fonction d'erreur : écrit sur stderr et quitte
erreur() {
    echo "ERREUR : $*" >&2    # >&2 = écrire sur stderr, pas stdout
    exit 1
}

# Vérifier les arguments
if [ $# -ne 2 ]; then
    erreur "Usage : $0 <fichier_entree> <fichier_sortie>"
fi

ENTREE="$1"
SORTIE="$2"

# Vérifier que le fichier d'entrée existe
[ -f "$ENTREE" ] || erreur "Le fichier '$ENTREE' n'existe pas."

# Vérifier qu'on peut écrire la sortie
touch "$SORTIE" 2>/dev/null || erreur "Impossible d'écrire dans '$SORTIE'."

echo "Traitement de '$ENTREE' → '$SORTIE'..."
python3 traiter.py "$ENTREE" "$SORTIE"
echo "Terminé."
```

> **Question pour la classe :** Pourquoi est-il important d'écrire les messages d'erreur sur `stderr` (avec `>&2`) plutôt que sur `stdout` ? Que se passe-t-il si on pipe la sortie du script vers une autre commande ?

---

## 22. Expressions arithmétiques

### 22.1 Calculs en Bash

Bash peut faire des calculs entiers nativement. Attention : il ne gère pas les nombres à virgule.

```bash
# Syntaxe $(( ... ))
$ echo $(( 3 + 5 ))
8

$ echo $(( 10 * 4 - 3 ))
37

$ echo $(( 17 / 5 ))    # division entière
3

$ echo $(( 17 % 5 ))    # modulo
2

$ echo $(( 2 ** 10 ))   # puissance
1024

# Dans une variable
x=7
y=$(( x * x + 1 ))
echo $y   # 50

# Incrémentation
compteur=0
(( compteur++ ))
(( compteur += 5 ))
echo $compteur   # 6
```

### 22.2 Pour les flottants : `bc` ou Python

```bash
# bc — calculatrice en ligne de commande
$ echo "scale=4; 22/7" | bc
3.1428

$ echo "scale=10; sqrt(2)" | bc -l
1.4142135623

# Pour tout calcul non entier, déléguer à Python (plus simple)
$ python3 -c "print(22/7)"
3.142857142857143

$ python3 -c "import math; print(math.sqrt(2))"
1.4142135623730951

# Dans un script Bash : récupérer le résultat d'un calcul Python
rayon=5
surface=$(python3 -c "import math; print(f'{math.pi * $rayon**2:.2f}')")
echo "Surface du cercle de rayon $rayon : $surface"
# Surface du cercle de rayon 5 : 78.54
```

---

## 23. Traitement de fichiers CSV et JSON en Bash

### 23.1 CSV avec les outils Bash

Un fichier CSV est un fichier texte avec des colonnes séparées par des virgules. Les outils Bash (`cut`, `awk`, `sort`) le traitent très bien.

```bash
# notes.csv :
# nom,classe,math,physique,nsi
# alice,TleA,15,12,18
# bob,TleB,10,14,16
# charlie,TleA,18,17,19
# diane,TleB,8,12,14

# Afficher uniquement les élèves de TleA
$ grep ",TleA," notes.csv

# Extraire noms et note de NSI (colonnes 1 et 5)
$ cut -d, -f1,5 notes.csv

# Trier par note de maths (colonne 3) décroissante
$ sort -t, -k3 -rn notes.csv

# Calculer la moyenne de la colonne NSI avec awk
$ awk -F, 'NR>1 {sum+=$5; count++} END {printf "Moyenne NSI : %.2f\n", sum/count}' notes.csv

# Trouver l'élève avec la meilleure note en maths
$ sort -t, -k3 -rn notes.csv | head -1 | cut -d, -f1

# Ajouter une ligne
$ echo "eve,TleA,16,15,17" >> notes.csv
```

### 23.2 JSON avec Python depuis Bash

Les outils Bash ne gèrent pas bien le JSON. On délègue à Python ou à l'outil `jq` :

```bash
# Récupérer des données JSON depuis une API
$ curl -s "https://api.github.com/users/torvalds" > utilisateur.json

# Parser avec Python directement dans le pipe
$ curl -s "https://api.github.com/users/torvalds" \
    | python3 -c "
import json, sys
data = json.load(sys.stdin)
print(f\"Nom          : {data['name']}\")
print(f\"Bio          : {data['bio']}\")
print(f\"Dépôts       : {data['public_repos']}\")
print(f\"Followers    : {data['followers']}\")
"

# Script Python de parsing JSON
# (parser_json.py)
import json
import sys

with open(sys.argv[1]) as f:
    data = json.load(f)

for cle, valeur in data.items():
    if isinstance(valeur, (str, int, float, bool)):
        print(f"{cle:<20} : {valeur}")
```

```bash
$ python3 parser_json.py utilisateur.json
```

---

## 24. Bonnes pratiques pour écrire des scripts

Voici les conseils que les développeurs expérimentés appliquent systématiquement.

### 24.1 Toujours commenter

```bash
#!/bin/bash
# ============================================================
# nettoyer_projet.sh
# Supprime les fichiers temporaires et compilés d'un projet.
#
# Usage : ./nettoyer_projet.sh [répertoire]
# Par défaut, agit sur le répertoire courant.
#
# Auteur : Alice — NSI Terminale — octobre 2025
# ============================================================

set -euo pipefail

REPERTOIRE="${1:-.}"
```

### 24.2 Toujours vérifier les arguments et les fichiers

```bash
# Vérifier le nombre d'arguments
if [ $# -lt 1 ]; then
    echo "Usage : $0 <fichier>" >&2
    exit 1
fi

# Vérifier qu'un fichier existe avant de le lire
[ -f "$1" ] || { echo "Fichier introuvable : $1" >&2; exit 1; }

# Toujours mettre les variables entre guillemets
mv "$source" "$destination"   # correct
mv $source $destination       # dangereux si le nom contient des espaces
```

### 24.3 Tester son script avec `shellcheck`

`shellcheck` est un outil d'analyse statique pour les scripts Bash. Il signale les erreurs courantes et les mauvaises pratiques avant même l'exécution.

```bash
# Installer shellcheck
$ sudo apt install shellcheck

# Analyser un script
$ shellcheck mon_script.sh

In mon_script.sh line 12:
  for fichier in $(ls *.py); do
                 ^---------^ SC2045: Iterating over ls output is fragile.
                              Use globs instead: for fichier in *.py

# Version corrigée
for fichier in *.py; do
    ...
done
```

### 24.4 Pièges courants à éviter

```bash
# ❌ MAUVAIS : ne pas mettre de guillemets autour des variables
cp $fichier $destination   # échoue si le nom contient un espace

# ✅ CORRECT
cp "$fichier" "$destination"

# ❌ MAUVAIS : parser la sortie de ls
for f in $(ls *.py); do ...   # fragile

# ✅ CORRECT : utiliser les globs directement
for f in *.py; do ...

# ❌ MAUVAIS : utiliser == pour comparer des nombres
if [ $x == $y ]   # syntaxe chaîne, pas numérique

# ✅ CORRECT
if [ $x -eq $y ]   # comparaison numérique
if [[ $x == $y ]]  # ou double crochets pour les chaînes

# ❌ MAUVAIS : oublier de gérer le cas "aucun fichier"
for f in *.py; do   # si aucun .py, f vaut "*.py" littéralement

# ✅ CORRECT
shopt -s nullglob     # les globs sans résultat donnent une liste vide
for f in *.py; do
    [ -f "$f" ] || continue
```

### 24.5 Structure recommandée d'un script

```bash
#!/bin/bash
# Description courte du script
# Usage : ./script.sh <arg1> [arg2]

# ── Configuration ──────────────────────────────────────────
set -euo pipefail

# ── Constantes ─────────────────────────────────────────────
readonly VERSION="1.0"
readonly REPERTOIRE_LOG="/var/log/mon_script"

# ── Fonctions ──────────────────────────────────────────────
usage() {
    echo "Usage : $0 <fichier_entree> [fichier_sortie]"
    echo "  -h  Afficher cette aide"
    exit 0
}

erreur() {
    echo "ERREUR : $*" >&2
    exit 1
}

# ── Vérification des arguments ──────────────────────────────
[ $# -eq 0 ] && usage
[ "$1" = "-h" ] && usage
[ -f "$1" ] || erreur "Fichier introuvable : $1"

ENTREE="$1"
SORTIE="${2:-sortie.txt}"

# ── Corps du script ─────────────────────────────────────────
echo "Traitement de '$ENTREE'..."
# ... reste du traitement ...
echo "Résultat dans '$SORTIE'."
```

---

## 25. Mini-projet final : gestionnaire de notes NSI

Ce projet regroupe tous les concepts du cours dans un script complet.

### Cahier des charges

Vous devez écrire un système de gestion de notes pour une classe NSI. Les données sont stockées dans un fichier CSV. Le script doit permettre d'ajouter des notes, d'afficher des statistiques, et de générer un rapport.

### Structure du fichier de données

```
# notes_nsi.csv
nom,tp1,tp2,tp3,projet,exam
alice,15,12,18,17,14
bob,10,14,9,12,11
charlie,18,17,19,20,16
diane,12,8,15,11,13
eve,9,11,14,13,10
```

### Script Python de traitement (`stats_nsi.py`)

```python
#!/usr/bin/env python3
"""
stats_nsi.py — Calcul de statistiques sur les notes NSI.
Usage : python3 stats_nsi.py <fichier.csv> [--rapport]
"""

import sys
import csv
from statistics import mean, stdev

def lire_notes(chemin_csv):
    """Lit le fichier CSV et retourne une liste de dictionnaires."""
    eleves = []
    with open(chemin_csv, newline='', encoding='utf-8') as f:
        lecteur = csv.DictReader(f)
        for ligne in lecteur:
            # Convertir les notes en nombres
            eleve = {'nom': ligne['nom']}
            notes = []
            for cle, valeur in ligne.items():
                if cle != 'nom':
                    notes.append(float(valeur))
                    eleve[cle] = float(valeur)
            eleve['moyenne'] = round(mean(notes), 2)
            eleves.append(eleve)
    return eleves

def afficher_classement(eleves):
    """Affiche le classement par moyenne décroissante."""
    tries = sorted(eleves, key=lambda e: e['moyenne'], reverse=True)
    print(f"\n{'Rang':<5} {'Nom':<15} {'Moyenne':>8}")
    print("-" * 32)
    for rang, eleve in enumerate(tries, 1):
        print(f"{rang:<5} {eleve['nom']:<15} {eleve['moyenne']:>8.2f}")

def afficher_stats_generales(eleves):
    """Affiche les statistiques de la classe."""
    moyennes = [e['moyenne'] for e in eleves]
    print(f"\n{'Statistiques de la classe':}")
    print(f"  Nombre d'élèves : {len(eleves)}")
    print(f"  Moyenne classe  : {mean(moyennes):.2f}")
    print(f"  Meilleure moy.  : {max(moyennes):.2f}")
    print(f"  Plus basse moy. : {min(moyennes):.2f}")
    if len(moyennes) > 1:
        print(f"  Écart-type      : {stdev(moyennes):.2f}")

    # Répartition par tranches
    print(f"\n  Répartition :")
    tranches = [
        ("< 10 (insuffisant)", lambda m: m < 10),
        ("10–13 (passable)",   lambda m: 10 <= m < 14),
        ("14–16 (bien)",       lambda m: 14 <= m < 17),
        (">= 17 (très bien)",  lambda m: m >= 17),
    ]
    for label, condition in tranches:
        nb = sum(1 for m in moyennes if condition(m))
        barre = "█" * nb
        print(f"    {label:<25} {barre} ({nb})")

def generer_rapport(eleves, chemin_sortie):
    """Génère un rapport texte."""
    tries = sorted(eleves, key=lambda e: e['moyenne'], reverse=True)
    with open(chemin_sortie, 'w', encoding='utf-8') as f:
        f.write("RAPPORT DE NOTES — NSI\n")
        f.write("=" * 40 + "\n\n")
        for rang, eleve in enumerate(tries, 1):
            mention = ""
            if eleve['moyenne'] >= 17:
                mention = " ★ Très bien"
            elif eleve['moyenne'] >= 14:
                mention = " ✓ Bien"
            elif eleve['moyenne'] < 10:
                mention = " ✗ Insuffisant"
            f.write(f"{rang}. {eleve['nom']:<15} {eleve['moyenne']:.2f}/20{mention}\n")
    print(f"Rapport généré : {chemin_sortie}")

# ── Point d'entrée ──────────────────────────────────────────
if __name__ == "__main__":
    if len(sys.argv) < 2:
        print(f"Usage : {sys.argv[0]} <fichier.csv> [--rapport]", file=sys.stderr)
        sys.exit(1)

    chemin = sys.argv[1]
    mode_rapport = "--rapport" in sys.argv

    try:
        eleves = lire_notes(chemin)
    except FileNotFoundError:
        print(f"Fichier introuvable : {chemin}", file=sys.stderr)
        sys.exit(1)

    afficher_classement(eleves)
    afficher_stats_generales(eleves)

    if mode_rapport:
        generer_rapport(eleves, "rapport_nsi.txt")

    sys.exit(0)
```

### Script Bash d'orchestration (`gerer_notes.sh`)

```bash
#!/bin/bash
# gerer_notes.sh — Interface Bash pour le gestionnaire de notes NSI
set -euo pipefail

FICHIER_CSV="${NOTES_CSV:-notes_nsi.csv}"
SCRIPT_PYTHON="stats_nsi.py"

# ── Fonctions ──────────────────────────────────────────────

erreur() { echo "ERREUR : $*" >&2; exit 1; }

verifier_dependances() {
    command -v python3 > /dev/null || erreur "python3 n'est pas installé."
    [ -f "$SCRIPT_PYTHON" ] || erreur "Script Python introuvable : $SCRIPT_PYTHON"
}

initialiser() {
    if [ ! -f "$FICHIER_CSV" ]; then
        echo "nom,tp1,tp2,tp3,projet,exam" > "$FICHIER_CSV"
        echo "Fichier '$FICHIER_CSV' créé."
    fi
}

ajouter_eleve() {
    echo -n "Nom de l'élève : "
    read -r nom
    [ -z "$nom" ] && erreur "Le nom ne peut pas être vide."

    # Vérifier que l'élève n'existe pas déjà
    if grep -q "^$nom," "$FICHIER_CSV"; then
        erreur "L'élève '$nom' existe déjà."
    fi

    notes=()
    for matiere in tp1 tp2 tp3 projet exam; do
        while true; do
            echo -n "Note $matiere (0–20) : "
            read -r note
            if [[ "$note" =~ ^[0-9]+(\.[0-9]+)?$ ]] \
               && (( $(echo "$note <= 20" | bc -l) )); then
                notes+=("$note")
                break
            fi
            echo "Note invalide. Entrez un nombre entre 0 et 20."
        done
    done

    # Construire la ligne CSV
    ligne="$nom"
    for note in "${notes[@]}"; do
        ligne="$ligne,$note"
    done

    echo "$ligne" >> "$FICHIER_CSV"
    echo "Élève '$nom' ajouté avec succès."
}

afficher_statistiques() {
    echo ""
    python3 "$SCRIPT_PYTHON" "$FICHIER_CSV"
}

generer_rapport() {
    python3 "$SCRIPT_PYTHON" "$FICHIER_CSV" --rapport
    echo ""
    echo "Contenu du rapport :"
    echo "--------------------"
    cat rapport_nsi.txt
}

sauvegarder() {
    local date_heure
    date_heure=$(date +"%Y%m%d_%H%M%S")
    local destination="sauvegarde_notes_$date_heure.csv"
    cp "$FICHIER_CSV" "$destination"
    echo "Sauvegarde créée : $destination"
}

afficher_menu() {
    echo ""
    echo "╔══════════════════════════════════╗"
    echo "║    Gestionnaire de notes NSI     ║"
    echo "╠══════════════════════════════════╣"
    echo "║  1. Ajouter un élève             ║"
    echo "║  2. Afficher les statistiques    ║"
    echo "║  3. Générer un rapport           ║"
    echo "║  4. Afficher le fichier CSV      ║"
    echo "║  5. Sauvegarder                  ║"
    echo "║  q. Quitter                      ║"
    echo "╚══════════════════════════════════╝"
    echo -n "Votre choix : "
}

# ── Programme principal ────────────────────────────────────

verifier_dependances
initialiser

# Gestion propre de Ctrl+C
trap 'echo ""; echo "Au revoir !"; exit 0' INT

while true; do
    afficher_menu
    read -r choix
    case "$choix" in
        1) ajouter_eleve ;;
        2) afficher_statistiques ;;
        3) generer_rapport ;;
        4) echo ""; cat "$FICHIER_CSV" ;;
        5) sauvegarder ;;
        q|Q) echo "Au revoir !"; exit 0 ;;
        *) echo "Choix invalide." ;;
    esac
done
```

```bash
# Lancement
$ chmod +x gerer_notes.sh
$ ./gerer_notes.sh

# Ou avec un fichier CSV différent
$ NOTES_CSV=ma_classe.csv ./gerer_notes.sh
```

> **Question pour la classe :** Dans `gerer_notes.sh`, à quoi sert la ligne `trap 'echo ""; echo "Au revoir !"; exit 0' INT` ? Que se passerait-il sans elle si l'utilisateur appuie sur Ctrl+C pendant la saisie d'une note ?

---

## 26. Ce qu'il faut retenir pour le bac

### Ce qui est explicitement au programme NSI

Le programme officiel de **Première NSI** mentionne :

- L'arborescence d'un système de fichiers
- Les droits d'accès (lecture, écriture, exécution)
- Les commandes de base : navigation, création, suppression, déplacement de fichiers
- La notion de chemin absolu et relatif
- Les redirections (`>`, `>>`, `|`)
- L'exécution de scripts

En **Terminale NSI**, ces notions sont présupposées et peuvent apparaître en contexte dans les problèmes de processus, de réseau ou de sécurité.

### Questions de bac typiques

**Question 1 :** Donnez la commande permettant d'afficher les 10 dernières lignes du fichier `/var/log/auth.log`.

> `tail -10 /var/log/auth.log`

**Question 2 :** Que fait la commande `ls -l | grep "^d"` ?

> Elle affiche uniquement les répertoires dans le répertoire courant (les lignes de `ls -l` qui commencent par `d`).

**Question 3 :** Quelle est la différence entre `>` et `>>` ?

> `>` écrase le fichier s'il existe (ou le crée). `>>` ajoute à la fin sans effacer le contenu existant.

**Question 4 :** On exécute `chmod 640 secret.txt`. Quels sont les droits du propriétaire, du groupe, et des autres utilisateurs ?

> Propriétaire : `rw-` (lecture + écriture). Groupe : `r--` (lecture seulement). Autres : `---` (aucun droit). En octal : 6=rw, 4=r, 0=aucun droit.

**Question 5 :** Expliquez ce que fait la commande suivante :
```bash
cat /etc/passwd | cut -d: -f1 | sort | uniq | wc -l
```

> Elle lit `/etc/passwd`, extrait le premier champ (nom d'utilisateur, délimiteur `:`), trie la liste, supprime les doublons, et compte le nombre de lignes résultantes — soit le nombre d'utilisateurs uniques sur le système.

**Question 6 :** Que signifie `.` et `..` dans l'arborescence Unix ?

> `.` désigne le répertoire courant lui-même. `..` désigne le répertoire parent (un niveau au-dessus dans l'arborescence).

**Question 7 :** Un fichier a les permissions `rwsr-xr-x`. Le `s` à la place du `x` du propriétaire s'appelle le *setuid bit*. À votre avis, quel est son effet ?

> (Question ouverte — notion avancée.) Le setuid bit fait que le fichier s'exécute avec les droits de son *propriétaire* plutôt que de l'utilisateur qui le lance. Cela permet par exemple à un utilisateur normal de changer son propre mot de passe via `passwd`, qui est propriété de root.

