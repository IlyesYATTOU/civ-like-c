
typedef struct Noeux {
    int x;
    int y;

    int g; // cout depuis le start
    int h;// distance exa
    int f; // g + h

    struct Noeux* parent;
} Noeux;


int distanceHexa(int x1, int y1, int x2, int y2);
int DeplacementValide(Map* map, int x, int y);
void get_voisin(int x, int y, int voisin[6][2]);
int CoutTerrain(Terrain terrain);
void AjouterOpenList(Noeux* Noeux);
void ExploVoisins(Map* map, Noeux* noeux, int Xvoulue, int Yvoulue);
Noeux* MinOpenList();
Noeux* AStar(Map* map, int xStart, int yStart, int xVoulue, int yVoulue);
void AfficherChemin(Noeux* noeux);
void MarquerChemin(Noeux* noeux);
void PrintMapChemin(Map* map);
