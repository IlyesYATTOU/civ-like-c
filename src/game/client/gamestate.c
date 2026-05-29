#include "gamestate.h"

GameState currentState = STATE_MAP;


int UnitMenuSelection = 1; //ca commence par le menu de déplacement au cas ou que ce soit pas un colon
int CityMenuSelection = 0; // permet de savoir quel action choisir pour la ville
int UnitCreationMenuSelection = 0; //permet de faire un choix parmis les unités à créer dans le menu de création d'unité
int CreateUnitConfirmSelection = 0;
int BuildingMenuSelection = 0;
int BuildingConfirmSelection = 0;
int LoosingorWiningScreen = 0; // 0 pour rien, 1 pour écran de victoire, 2 pour écran de défaite


int selectedUnitX = -1;
int selectedUnitY = -1;
int selectedCityX = -1;
int selectedCityY = -1;

