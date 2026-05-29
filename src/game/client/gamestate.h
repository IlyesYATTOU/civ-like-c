#ifndef GAMESTATE_H
#define GAMESTATE_H

typedef enum {
    STATE_MAP,
    STATE_UNIT_MENU,
    STATE_MOVE,
    STATE_ATTACK,
    STATE_TECH,
    STATE_CITY_MENU,
    STATE_CREATEUNIT_MENU,
    STATE_BUILDING_MENU
} GameState;

extern GameState currentState;
extern int UnitMenuSelection;
extern int CityMenuSelection; // permet de savoir quel action choisir pour la ville
extern int UnitCreationMenuSelection; //permet de faire un choix parmis les unités à créer dans le menu de création d'unité
extern int CreateUnitConfirmSelection;
extern int BuildingMenuSelection;
extern int BuildingConfirmSelection;
extern int LoosingorWiningScreen;

extern int selectedUnitX;
extern int selectedUnitY;
extern int selectedCityX;
extern int selectedCityY;

#endif