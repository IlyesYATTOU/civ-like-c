# Documentation pour la carte (Eric NEGRO)

## Fichiers:
- tests/test_map.c
- src/game/map.c
- src/game/map.h

## Struct:
- Terrain
- Ressources
- Map
- Vecteur *(Changer son emplacement peut être judicieux)*

*Map contient:*
- *Un tableau de Terrain*
- *Un tableau de Ressources*
- *Un tableau d'entiers référant à l'id des unités*
- *Un tableau d'entiers référant à l'id des villes*

*Vecteur contient deux double x et y*

## Fonctions:

### Fonctions propres aux vecteurs:

Vecteur* create_vecteur(double x, double y) -> Crée un vecteur et renvoie son pointeur

void destroy_vecteur(Vecteur* A) -> Détruit un vecteur

double produit_scalaire(Vecteur* A, Vecteur* B) -> Renvoie le produit scalaire *(double)* de deux vecteurs

void normalise_vector(Vecteur* A) -> Divise un vecteur par sa norme ou (1, 0) si x, y = 0, 0

Vecteur* generate_normal_vector() -> Renvoie un vecteur unitaire aléatoire

void print_vector(Vecteur* A) -> Affiche les coordonnées d'un vecteur

### Fonctions pour générer la map
Vecteur\*\*\* generate_random_array(int hauteur, int largeur) -> Génère un tableau de pointeurs vers des vecteurs; Utile pour générer un bruit de Perlin

void generate_map(Map \*map, **int seed** *(Pas encore fait)*) -> Fait toute la génération de map; TODO

void print_map(Map* map) -> Affiche la map



