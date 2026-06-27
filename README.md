# Gestion de trafic aéroportuaire en C

Application console (TUI) de gestion d'un aéroport — compagnies, files de décollage et d'atterrissage — écrite en C avec des listes chaînées.

## Description

Ce programme simule la tour de contrôle d'un aéroport dans le terminal. Il
maintient une liste de compagnies aériennes et deux files d'avions (décollage et
atterrissage), affichées dans une interface en art ASCII pilotée par des
séquences d'échappement ANSI. Chaque avion reçoit un identifiant et un niveau de
carburant générés aléatoirement, ainsi qu'un horaire de passage sur la piste.

Le projet a été réalisé en équipe dans un cadre académique (module d'algorithmique
avancée en C). Il met l'accent sur la manipulation de structures de données
dynamiques et la gestion d'une interface texte interactive sans bibliothèque
externe.

## Fonctionnalités

- Initialisation des compagnies depuis un fichier de données (`companies.txt`).
- Gestion de quatre listes chaînées : compagnies, avions, file de décollage, file d'atterrissage.
- Ajout et suppression d'avions dans les files de décollage et d'atterrissage.
- Ajout de compagnies et mise en liste noire (blacklist) d'une compagnie.
- Repositionnement prioritaire d'un avion en tête de file d'atterrissage.
- Affichage détaillé des caractéristiques d'une compagnie (avions, horaires, statut).
- Génération aléatoire des identifiants d'avion, du carburant et des horaires.
- Animation météo (ensoleillé / nuageux) et écrans d'aide intégrés.
- Journalisation des passages sur la piste dans un fichier `log.txt`.

## Fonctionnement

Chaque entité est modélisée par une structure et chaînée dynamiquement
(voir `avion.h`) :

- `COMPAGNIE` : nom et acronyme de la compagnie.
- `AVION` : identifiant, carburant et compagnie de rattachement.
- `AVION_AD` : avion en attente, son horaire (`TEMP`) et son mode (`TAKEOFF` / `LANDING`).

`main.c` orchestre le menu principal : l'utilisateur saisit un numéro d'action,
et le programme met à jour les listes puis réaffiche l'écran correspondant. Les
écrans de l'interface sont des fichiers texte (art ASCII) chargés à l'exécution,
et le positionnement du curseur se fait via des codes ANSI (`\033[ligne;colonneH`).

## Périmètre

- Le dépôt contient l'intégralité du code source livré, le `makefile` et les
  écrans de l'interface.
- L'application est prévue pour un terminal **Linux / macOS** : elle utilise
  `unistd.h` (`sleep`) et les commandes système `clear` / `cat`. Elle n'est pas
  destinée à Windows en l'état.
- La fonction de gestion de priorité avancée (`gestion_priorite`) est présente à
  titre exploratoire mais laissée en commentaire dans `avion.c` ; elle n'est pas
  active dans la version courante.

## Installation et exécution

Prérequis : `gcc` et `make` sur un système de type Unix.

```bash
# Compilation
make PROJET

# Lancement (depuis le dossier du projet, pour que les fichiers .txt soient trouvés)
./PROJET
```

La cible `make` par défaut compile puis lance directement le programme.

Utilisez un terminal suffisamment large (l'interface est conçue pour un affichage
plein écran d'environ 200 colonnes).

## Configuration

Aucune configuration secrète n'est requise. Les données de démarrage sont
fournies dans `companies.txt`, au format `NOM_ACRONYME` (une compagnie par ligne) :

```
AIR FRANCE_ARF
EMIRATES_UAE
QATAR AIRWAYS_QTR
```

Vous pouvez modifier ce fichier pour changer les compagnies chargées au lancement.

## Pile technique

- Langage : C (C99)
- Compilation : GCC, `makefile`
- Structures : listes chaînées, allocation dynamique (`malloc` / `free`)
- Interface : art ASCII et séquences d'échappement ANSI dans le terminal
- Dépendances système : POSIX (`unistd.h`), commandes `clear` et `cat`

## Licence

Distribué sous licence MIT. Voir le fichier [LICENSE](LICENSE).
