<<<<<<< HEAD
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

Vecteur\* diff_vecteur(Vecteur\* A, Vecteur\* B) -> Renvoie le vecteur A-B

void normalise_vector(Vecteur* A) -> Divise un vecteur par sa norme ou (1, 0) si x, y = 0, 0

Vecteur* generate_normal_vector() -> Renvoie un vecteur unitaire aléatoire

void print_vector(Vecteur* A) -> Affiche les coordonnées d'un vecteur

Vecteur\*\*\* generate_random_array(int hauteur, int largeur) -> Crée un tableau de la dimension passée en argument, rempli de vecteurs unitaires aléatoires

void destroy_vector_array(Vecteur\*\*\* array, int hauteur, int largeur) -> Détruit un tableau 2D de vecteurs

### Fonctions pour générer la map

void generate_map(Map \*map, **int seed** *(Pas encore fait)*) -> Fait toute la génération de map; TODO

double** generate_perlin_noise(int seed, int distance_between_gradient, int width, int height) -> Génère un bruit de Perlin

double interpolate(double a0, double a1, double w) -> Fonction utilisée pour générer le bruit de Perlin

double smoothstep(double w) -> Idem

void print_map(Map* map) -> Affiche la map



=======
<<<<<<< HEAD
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

Vecteur\* diff_vecteur(Vecteur\* A, Vecteur\* B) -> Renvoie le vecteur A-B

void normalise_vector(Vecteur* A) -> Divise un vecteur par sa norme ou (1, 0) si x, y = 0, 0

Vecteur* generate_normal_vector() -> Renvoie un vecteur unitaire aléatoire

void print_vector(Vecteur* A) -> Affiche les coordonnées d'un vecteur

Vecteur\*\*\* generate_random_array(int hauteur, int largeur) -> Crée un tableau de la dimension passée en argument, rempli de vecteurs unitaires aléatoires

void destroy_vector_array(Vecteur\*\*\* array, int hauteur, int largeur) -> Détruit un tableau 2D de vecteurs

### Fonctions pour générer la map

void generate_map(Map \*map, **int seed** *(Pas encore fait)*) -> Fait toute la génération de map; TODO

double** generate_perlin_noise(int seed, int distance_between_gradient, int width, int height) -> Génère un bruit de Perlin

double interpolate(double a0, double a1, double w) -> Fonction utilisée pour générer le bruit de Perlin

double smoothstep(double w) -> Idem

void print_map(Map* map) -> Affiche la map
=======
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

void destroy_double_array(double** array, int hauteur) -> Détruit un tableau 2D de double

void print_double_2Darray(double\*\* array, int hauteur, int largeur) -> Affiche un tableau 2D de vecteurs

int closest_to_k_divider(int n, float k) -> Renvoie le premier entier >= n/k qui divise n

int** get_circle(int n, int largeur) -> Prémisses d'un essai qui ne verra jamais le jour

### Fonctions propres aux vecteurs:

Vecteur* create_vecteur(double x, double y) -> Crée un vecteur et renvoie son pointeur

void destroy_vecteur(Vecteur* A) -> Détruit un vecteur

double produit_scalaire(Vecteur* A, Vecteur* B) -> Renvoie le produit scalaire *(double)* de deux vecteurs

Vecteur\* diff_vecteur(Vecteur\* A, Vecteur\* B) -> Renvoie le vecteur A-B

void normalise_vector(Vecteur* A) -> Divise un vecteur par sa norme ou (1, 0) si x, y = 0, 0

Vecteur* generate_normal_vector() -> Renvoie un vecteur unitaire aléatoire

void print_vector(Vecteur* A) -> Affiche les coordonnées d'un vecteur

void print_Vecteur_2Darray(Vecteur\*\*\* array, int hauteur, int largeur) -> Affiche un tableau 2D de double

Vecteur\*\*\* generate_random_array(int hauteur, int largeur) -> Crée un tableau de la dimension passée en argument, rempli de vecteurs unitaires aléatoires

void destroy_vector_array(Vecteur\*\*\* array, int hauteur, int largeur) -> Détruit un tableau 2D de vecteurs

### Fonctions pour générer la map

void generate_map(Map \*map, **int seed** *(Pas encore fait)*) -> Fait toute la génération de map

Terrain select_biome(double altitude, double temperature, double humidite) -> Attribue l'appartenance à un biome selon les caractéristique physique d'une case

double** generate_perlin_noise(int distance_between_gradient, int width, int height) -> Génère un bruit de Perlin

double interpolate(double a0, double a1, double w) -> Fonction utilisée pour générer le bruit de Perlin

double smoothstep(double w) -> Idem

void print_map(Map* map) -> Affiche la map


>>>>>>> main
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
