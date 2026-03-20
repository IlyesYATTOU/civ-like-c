# PP2I - Rapport Deplacement (Ilyes YATTOU)

## Gestion des deplacements et pathfinding (A*)

**Fichiers :** `deplacement.c`, `deplacement.h`, `test_deplacement.c`

### Structures et donnees utilisees

**Fichier :** `deplacement.h`

```c
typedef struct Noeux {
    int x, y;
    int g, h, f;           // g: coût du départ, h: heuristique, f: g+h
    struct Noeux* parent;
} Noeux;

extern Noeux Nodes[Hauteur][Largeur];      // Matrice statique de tous les noeuds
extern Noeux* OpenList[Hauteur * Largeur]; // Liste des noeuds à explorer
extern int OpenListCompteur;               // Nombre de noeuds dans OpenList
extern int ClosedList[Hauteur][Largeur];   // Noeuds déjà explorés
```

- `Noeux` représente une case candidate dans l'algorithme A*.
- `Nodes` est une matrice statique contenant tous les noeuds (pas d'allocations dynamiques).
- `parent` permet de reconstruire le chemin final une fois la destination atteinte.
- `OpenList` contient les pointeurs vers les noeuds à explorer, triés par score `f` croissant.
- `ClosedList` indique les cases déjà fermées (déjà explorées de manière définitive).

### Principe général de l'algorithme

**Fichier :** `deplacement.c`

Le module utilise A* sur une grille hexagonale pour trouver un chemin qui **minimise les points de mouvement**.

- `g` = coût réel cumulé depuis le départ, basé sur `CoutTerrain`.
- `h` = estimation du coût restant via `distanceHexa` (heuristique).
- `f = g + h` pour prioriser les noeuds les plus prometteurs.

#### Fonctions principales

- `distanceHexa(x1, y1, x2, y2)` : calcule la distance entre deux hexagones (conversion en coordonnées cube puis distance hexagonale).
- `DeplacementValide(map, x, y)` : vérifie que la case est dans la carte et non aquatique (`Eau` est bloquante, sauf après déblocage technologique).
- `GetVoisins(x, y, voisin)` : retourne les 6 voisins d'une case selon la parité de ligne (offsets compatibles avec `distanceHexa`).
- `CoutTerrain(terrain)` : renvoie le coût de déplacement d'une case (`Plaine=1`, `Forêt=2`, `Montagne=3`, etc.).
- `AjouterOpenList(noeud)` : insertion ordonnée dans la liste ouverte selon `f`.
- `ExploVoisins(map, noeux, xBut, yBut)` : teste les voisins du noeud courant, met à jour g/h/f, et ajoute les candidats améliorés dans `OpenList`.
- `MinOpenList()` : retire et retourne le meilleur noeud (plus petit `f`) de la liste ouverte.
- `AStar(map, xStart, yStart, xBut, yBut)` : boucle principale de recherche.

### Choix d'implémentation importants

1. **Matrice statique vs allocations dynamiques**
   Tous les noeuds sont pré-alloués dans `Nodes[Hauteur][Largeur]`. Cela évite les fuites mémoire et améliore les performances en cache.

2. **Optimisation par coût de mouvement**
   Le chemin choisi minimise la somme des coûts de terrain (pas seulement le nombre de cases traversées).

3. **Cohérence hexagonale**
   Les offsets voisins sont alignés avec la formule de distance hexagonale (système odd-r). Cela garantit une heuristique cohérente et admissible.

4. **Gestion simple de la priorité**
   La `OpenList` est maintenue triée lors de chaque insertion grâce à `AjouterOpenList`. Chaque noeud n'apparaît qu'une fois (référence unique depuis `Nodes`).

5. **Validation des entrées**
   `AStar` retourne `NULL` si la case de départ ou d'arrivée est invalide (hors limites ou aquatique).

6. **Réinitialisation à chaque appel**
   `AStar` réinitialise complètement `Nodes`, `ClosedList`, et `Chemin` pour garantir un état propre entre deux appels.

### Exemple d'utilisation

```c
Map *map = malloc(sizeof(Map));
generate_map(map);

// Trouver un chemin de (1,1) à (9,0)
Noeux* goal = AStar(map, 1, 1, 9, 0);

if (goal != NULL) {
    AfficherChemin(goal);      // Affiche le chemin en texte
    MarquerChemin(goal);        // Marque les cases du chemin
    PrintMapChemin(map);        // Affiche la carte avec le chemin
}

free(map);
```

1. On génère (ou initialise) une carte.
2. On demande un chemin entre une case source et une case destination.
3. Si un chemin existe (`goal != NULL`), on peut l'afficher et le visualiser.

### Fonctions d'affichage

- `AfficherChemin(goal)` : affiche le chemin en remontant la chaîne des parents.
- `MarquerChemin(goal)` : marque les cases du chemin dans le tableau global `Chemin`.
- `PrintMapChemin(map)` : imprime la carte avec le chemin (`X`) superposé aux terrains.

## Tests associés

**Fichier :** `test_deplacement.c`

Les tests couvrent :

- **Validité des déplacements** : vérification des limites de carte et du terrain.
- **Cohérence des voisins hexagonaux** : les offsets match la distance hexagonale.
- **Tri de la OpenList** : validations que les noeuds sont insertés dans l'ordre correct.
- **Recherche de chemin A*** : trouvaille d'un chemin cible.
- **Choix de chemin selon le coût terrain** : évite les terrains chers quand possible.
- **Coût minimal de mouvement** : vérifie que A* choisit le chemin à coût minimum.
- **Optimalité sur trajets simples** : en terrain uniforme, longueur du chemin = distance hexagonale.
- **Stress test** : tests aléatoires avec obstacles.

## Améliorations futures

- Intégrer le système de points de mouvement des unités (coût max par tour).
- Gérer les cas de déplacement maritime après déblocage technologique.
- Optimiser pour les cartes très grandes (A* avec heap binaire).
- Ajouter des tests de performance sur cartes mixtes.
