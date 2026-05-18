#ifndef UI_H
#define UI_H
#include "initSDL.h"
#include "camera.h"
#include "../map.h"
#include "../game.h"


typedef enum {
    STATE_NONE,
    STATE_MOVE,
    STATE_TECH,
    STATE_CITY_MENU

} UIState;

typedef struct {
    int visible;         // 0 = caché, 1 = visible
    Ville* selected_city; // pointeur vers la ville sélectionnée
    Unit* selected_unit;  // pointeur vers l'unité sélectionnée
    int selection;        // index de l'option sélectionnée dans le menu (droite)
    int list_selection;   // index sélectionné dans la liste de structures (gauche)
    int focus;            // 0 = gauche (structures), 1 = droite (actions)
} Citymenu;

// Initialise le menu de ville (charge la police si nécessaire)
int Citymenu_Init(Citymenu* cm, App* app);
// Libère les ressources liées au menu de ville
void Citymenu_Destroy(Citymenu* cm);
// Rendu du menu de ville (doit être appelé après le rendu de la carte)
void Citymenu_Render(App* app, Map* map, Camera* cam, Citymenu* cm, Game* game);
// Gestion des événements pour le menu (retourne 1 si l'évènement a été consommé)
int Citymenu_HandleEvent(SDL_Event* event, Citymenu* cm, Map* map, Game* game);

#endif
