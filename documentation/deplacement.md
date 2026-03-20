# PP2I - Rapport Deplacement (Ilyes YATTOU)

## Gestion des deplacements et pathfinding (A*)

**Fichiers :** `deplacement.c`, `deplacement.h`, `test_deplacement.c`

### Structures et donnees utilisees

**Fichier :** `deplacement.h`

```c
typedef struct Noeux {
	int x;
	int y;

	int g; // cout depuis la case de depart
	int h; // heuristique (distance hexagonale)
	int f; // score total : g + h

	struct Noeux* parent;
} Noeux;

extern Noeux* OpenList[MaxNoeux];
extern int OpenListCompteur;
extern int ClosedList[Hauteur][Largeur];
```

- `Noeux` represente une case candidate dans l'algorithme A*.
- `parent` permet de reconstruire le chemin final une fois la destination atteinte.
- `OpenList` contient les noeuds a explorer, tries par score `f` croissant.
- `ClosedList` indique les cases deja fermees (deja explorees de maniere definitive).

### Principe general de l'algorithme

**Fichier :** `deplacement.c`

Le module utilise A* sur une grille hexagonale pour trouver un chemin qui **minimise les points de mouvement**.

- `g` = cout reel cumule depuis le depart, base sur `CoutTerrain`.
- `h` = estimation du cout restant via `distanceHexa`.
- `f = g + h` pour prioriser les noeuds les plus prometteurs.

#### Fonctions principales

- `distanceHexa(x1, y1, x2, y2)` : calcule la distance entre deux hexagones (conversion en coordonnees cube puis distance hexagonale).
- `DeplacementValide(map, x, y)` : verifie que la case est dans la carte et non aquatique (`Eau` est bloquante (voir les technologies future)).
- `GetVoisins(x, y, voisin)` : retourne les 6 voisins d'une case selon la parite de ligne (offsets compatibles avec `distanceHexa`).
- `CoutTerrain(terrain)` : renvoie le cout de deplacement d'une case (`Plaine=1`, `Foret=2`, `Montagne=3`, etc.).
- `AjouterOpenList(noeud)` : insertion ordonnee dans la liste ouverte selon `f`.
- `ExploVoisins(map, noeux, xBut, yBut)` : teste les voisins, met a jour `GScore`, et ajoute les candidats ameliores dans `OpenList`.
- `MinOpenList()` : retire le meilleur noeud (plus petit `f`) de la liste ouverte.
- `AStar(map, xStart, yStart, xBut, yBut)` : boucle principale de recherche.

### Choix d'implementation importants

1. **Optimisation par cout de mouvement**
   Le chemin choisi minimise la somme des couts de terrain (pas seulement le nombre de cases traversees).
2. **Cohérence hexagonale**
   Les offsets voisins sont alignes avec la formule de distance hexagonale. Cela garantit une heuristique cohérente.
3. **Gestion robuste de la priorite**
   Lorsqu'un meilleur cout est trouve pour une case, un nouveau noeud est ajoute dans `OpenList` et les anciennes versions (obsoletes) sont ignorees plus tard via `GScore`. Cela preserve l'ordre de priorite sans re-tri complexe.
4. **Validation des entrees**
   `AStar` retourne `NULL` si la case de depart ou d'arrivee est invalide.

### Exemple d'utilisation

```c
Map *map = malloc(sizeof(Map));
generate_map(map);

Noeux* goal = AStar(map, 1, 1, 0, 9);

AfficherChemin(goal);
MarquerChemin(goal);
PrintMapChemin(map);
```

1. On genere (ou initialise) une carte.
2. On demande un chemin entre une case source et une case destination.
3. Si un chemin existe, on peut l'afficher en texte et le dessiner sur la carte.

### Fonctions d'affichage

- `AfficherChemin(goal)` : affiche le chemin en remontant la chaine des parents.
- `MarquerChemin(goal)` : marque les cases du chemin dans un tableau global `Chemin`.
- `PrintMapChemin(map)` : imprime la carte avec le chemin (`X`) superpose aux terrains.

## Tests associes

**Fichier :** `test_deplacement.c`

Les tests couvrent notamment :

- validite des deplacements,
- coherence des voisins hexagonaux,
- tri de la `OpenList`,
- recherche de chemin A*,
- choix de chemin selon le cout terrain,
- verification de l'optimalite sur des trajets simples,
- scenario de stress aleatoire.

## A faire

- Liberer systematiquement la memoire allouee pour les noeuds A* en fin d'utilisation.
- Integrer le systeme de points de mouvement d'unites (cout max par tour).
- Gerer les cas de deplacement maritime apres debloquage technologique.
- Ajouter des tests sur cartes plus grandes et terrains mixtes.
