# Civ Like C

Jeu de stratégie au tour par tour écrit en C99, inspiré de *Civilization* : on explore une carte hexagonale, on fonde des villes, on recherche des technologies et on affronte des barbares. Le jeu se joue dans le terminal (ncurses) ou en version graphique (SDL2), avec la même logique de jeu.

Projet PPII réalisé à TELECOM Nancy (semestre 6, 2025-2026) par l'équipe « Rendez les malloc de la RAM ».

**Technologies** : C99, ncurses, SDL2, Make

## Aperçu

**Version graphique (SDL2)** : la carte et le menu d'une ville.

![Carte hexagonale avec une ville, des forêts, un lac et le menu de la ville](captures/ville.png)

![Arbre des technologies de la version graphique](captures/arbre-technologies.png)

**Version terminal (ncurses)** : une autre carte, avec la même logique de jeu.

![Carte du jeu affichée en caractères dans le terminal](captures/terminal-carte.png)

![Arbre des technologies dans le terminal](captures/terminal-technologies.png)

## Fonctionnalités

- Carte générée aléatoirement (bruit de Perlin), reproductible avec une graine
- Villes qui grandissent, construisent des bâtiments et forment des colons ou des guerriers
- Arbre de huit technologies
- Camps de barbares, qui se dirigent vers l'unité ou la ville la plus proche
- Sauvegarde et chargement de partie

## Installation

Il faut `gcc`, `make` et ncurses ; SDL2 n'est nécessaire que pour la version graphique. Sous Debian, Ubuntu ou Linux Mint :

```bash
# Version terminal
sudo apt install build-essential libncurses-dev

# En plus, pour la version graphique
sudo apt install libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
```

## Lancement

```bash
make cli    # compile et lance la version terminal (civ-cli, sans SDL)
make sdl    # compile et lance la version graphique (civ)
```

`make` seul compile `civ`, qui contient les deux interfaces. Pour choisir ses paramètres, lancer l'exécutable directement, depuis la racine du projet :

```bash
make civ-cli
./civ-cli --width 50 --height 30 --barbarians 2 --seed 12345

make
./civ --mode sdl --width 40 --height 25
```

| Option | Rôle | Défaut |
|---|---|---|
| `-m`, `--mode` | Interface : `cli` ou `sdl` | `cli` |
| `-W`, `--width` | Largeur de la carte (100 au plus) | 30 |
| `-H`, `--height` | Hauteur de la carte (100 au plus) | 50 |
| `-s`, `--seed` | Graine de génération | aléatoire |
| `-t`, `--turns` | Nombre maximal de tours (version graphique) | 200 |
| `-b`, `--barbarians` | Camps de barbares au départ | 3 |
| `-h`, `--help` | Afficher l'aide | |

## Utilisation

### Version terminal

Le terminal doit gérer les couleurs et l'UTF-8. Le jeu fonctionne à partir de 80 colonnes sur 24 lignes, mais l'arbre des technologies demande une grande fenêtre.

| Touche | Action |
|---|---|
| Flèches | Déplacer le curseur, changer de choix dans un menu |
| Entrée | Ouvrir le menu d'une unité alliée, valider |
| `V` | Ouvrir le menu de la ville sous le curseur |
| `T` | Arbre des technologies |
| Espace ou `N` | Tour suivant |
| `+` / `-` | Changer le niveau de zoom |
| `O` | Sauvegarder dans `save.csv` |
| Échap | Revenir en arrière |
| `Q` | Quitter, depuis la carte |
| `A` | Mode administrateur, pour tester (or, science, téléportation) |

Exemple de début de partie : choisir « New Game », appuyer sur `V` puis sur flèche bas et Entrée pour ouvrir la liste des bâtiments, puis sur Entrée pour lancer la construction d'une caserne. Échap deux fois ramène à la carte. Avec `T` puis Entrée et `O`, on lance la recherche d'une technologie. `N` fait ensuite avancer les tours.

### Version graphique

| Commande | Action |
|---|---|
| Clic sur une case | Ouvrir le menu de la case (ville, unité) |
| Flèches | Déplacer la caméra |
| `P` / `M` ou `+` / `-` du pavé numérique | Zoomer / dézoomer |
| `N` ou bouton « Fin tour » | Tour suivant |
| Bouton « Arbre » | Arbre des technologies |
| Échap | Pause, avec la sauvegarde (`savegame.sav`) |

`make reset` supprime les sauvegardes des deux versions.

## Tests

```bash
make test              # tous les tests
make test_sauvegarde   # un seul fichier de tests
tests/ExecTest.sh      # tous les tests, avec un résumé (utilisé par la CI)
```

Les tests couvrent les listes, les technologies, les villes, les unités, les déplacements, la carte, les barbares et les sauvegardes. Ils utilisent [Snow](https://github.com/mortie/snow), une bibliothèque de Martin Dørum incluse dans `src/ressources/snow.h`.

## Structure

```text
src/main.c, launch.c  Point d'entrée et options de la ligne de commande
src/game/             Logique du jeu, commune aux deux interfaces
src/game/client/      Interface terminal (ncurses)
src/game/sdl/         Interface graphique (SDL2)
src/ressources/       Listes chaînées et bibliothèque de test
static/               Images, polices et musiques
tests/                Tests unitaires
documentation/        Choix techniques et règles du jeu
Gestion_de_projet/    Comptes rendus et diagramme de Gantt
sujets/               Sujets fournis par l'équipe pédagogique
captures/             Images de ce README
```

Le format des sauvegardes est décrit dans [Sauvegardes.md](documentation/Sauvegardes.md).

## Limites connues

- La version terminal n'affiche pas la fin de partie et ne tient pas compte de `--turns` ; l'entrée « Options » de son menu lance simplement une partie.
- L'entretien des villes et des unités est calculé mais n'est pas déduit de l'or.
- Une attaque n'est pas limitée aux cases voisines de l'unité.
- Une case disputée entre deux villes peut changer de propriétaire après le chargement d'une sauvegarde.
- Dans la version graphique, charger une partie ne reverrouille pas les technologies déjà débloquées depuis le lancement.
- La version graphique redessine l'écran en continu et sollicite beaucoup le processeur.
- Les interfaces ne sont pas couvertes par les tests.

Le bilan de la gestion de projet est dans [Résumé_GdP.md](Gestion_de_projet/Résumé_GdP.md).

## Équipe

Eric Negro, Ilyes Yattou, Louis Bernamont et Wissem Zidane.
