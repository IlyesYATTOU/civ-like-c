# Early Civilization — Jeu de stratégie en C

Jeu de stratégie au tour par tour écrit en C, inspiré de *Civilization* : explorez une carte hexagonale, fondez des villes, recherchez des technologies et affrontez les barbares. Le jeu se joue dans le terminal (ncurses) ou en version graphique (SDL2).

Projet PPII réalisé à TELECOM Nancy (semestre 6, 2025-2026) par l'équipe « Rendez les malloc de la RAM ».

## Fonctionnalités

- Carte générée aléatoirement, reproductible avec une graine
- Villes, bâtiments, unités et camps de barbares
- Arbre de technologies
- Sauvegarde et chargement de partie depuis le menu principal
- Deux interfaces pour la même logique de jeu

## Installation

Il faut `gcc`, `make`, ncurses et SDL2. Sous Debian, Ubuntu ou Linux Mint :

```bash
sudo apt install build-essential libncurses-dev libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev
make
```

## Lancement

```bash
make sdl    # version graphique
make cli    # version terminal, à lancer en plein écran
```

Pour choisir ses paramètres :

```bash
./civ --mode sdl --width 40 --height 25 --seed 12345
```

| Option | Rôle | Défaut |
|---|---|---|
| `-m`, `--mode` | Interface : `cli` ou `sdl` | `cli` |
| `-W`, `--width` | Largeur de la carte | 30 |
| `-H`, `--height` | Hauteur de la carte | 50 |
| `-s`, `--seed` | Graine de génération | aléatoire |
| `-t`, `--turns` | Nombre maximal de tours | 200 |
| `-b`, `--barbarians` | Camps de barbares au départ | 3 |

### Commandes de la version graphique

| Touche | Action |
|---|---|
| Flèches | Déplacer la caméra |
| `P` / `M` ou `+` / `-` du pavé numérique | Zoomer / dézoomer |
| `N` | Tour suivant |
| Échap | Pause |

## Tests

```bash
make test
```

Les tests utilisent [Snow](https://github.com/mortie/snow), une bibliothèque de Martin Dørum incluse dans `src/ressources/snow.h`.

## Structure

```text
src/game/           Logique du jeu
src/game/client/    Interface terminal (ncurses)
src/game/sdl/       Interface graphique (SDL2)
src/ressources/     Listes chaînées et bibliothèque de test
static/             Images, polices et musiques
tests/              Tests unitaires
documentation/      Choix techniques et règles du jeu
Gestion_de_projet/  Comptes rendus et diagramme de Gantt
sujets/             Sujets fournis par l'équipe pédagogique
```

## Limites connues

- Une sauvegarde corrompue peut faire planter le jeu.
- Une case disputée entre deux villes peut changer de propriétaire après le chargement d'une sauvegarde.
- La version SDL consomme beaucoup de ressources.
- L'interface graphique n'est pas couverte par les tests.

Le bilan de la gestion de projet est dans [Résumé_GdP.md](Gestion_de_projet/Résumé_GdP.md).

## Équipe

Eric Negro, Ilyes Yattou, Louis Bernamont et Wissem Zidane.
