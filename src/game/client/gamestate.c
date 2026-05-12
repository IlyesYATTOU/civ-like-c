#include "gamestate.h"

GameState currentState = STATE_MAP;


int UnitMenuSelection = 0;
int CityMenuSelection = 0; // permet de savoir quel action choisir pour la ville
int UnitCreationMenuSelection = 0; //permet de faire un choix parmis les unités à créer dans le menu de création d'unité
int CreateUnitConfirmSelection = 0;
int BuildingMenuSelection = 0;
int BuildingConfirmSelection = 0;


int selectedUnitX = -1;
int selectedUnitY = -1;
int selectedCityX = -1;
int selectedCityY = -1;

