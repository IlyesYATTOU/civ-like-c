#ifndef GAMESTATE_H
#define GAMESTATE_H

typedef enum {
    STATE_MAP,
    STATE_UNIT_MENU,
    STATE_MOVE,
    STATE_ATTACK,
    STATE_TECH,
    STATE_CITY_MENU
} GameState;

extern GameState currentState;
extern int UnitMenuSelection;
extern int selectedUnitX;
extern int selectedUnitY;
extern int selectedCityX;
extern int selectedCityY;

#endif