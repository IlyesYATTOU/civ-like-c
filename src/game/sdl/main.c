#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_mixer.h>
#include <stdio.h>
#include <stdlib.h>
#include "main.h"
#include "initSDL.h"
#include "camera.h"
#include "input.h"
#include "render_map.h"
#include "ui.h"
#include "../game.h"
#include "../map.h"
#include "../cities.h"
#include "../barbares.h"
#include "../unit.h"
#include "interface_map.h"

void cleanup_game_state(Map* map, Game* game, Tech* tech_root) {
    if (map != NULL && game != NULL) {
        for (List* l = game->units; l != NULL; ) {
            List* next = l->next;
            Unit* unit = *(Unit**)l->data;
            free_unit(unit, map, game);
            l = next;
        }

        for (List* l = game->villes; l != NULL; ) {
            List* next = l->next;
            Ville* city = *(Ville**)l->data;
            city_destroy(game, map, city);
            l = next;
        }
    }

    if (tech_root != NULL) {
        free_from_root(tech_root);
    }

    free_map_contents(map);
}

int main(int argc, char* argv[])
{
    if (argc < 4) {
        printf("Usage: hauteur largeur seed\n");
        return -1;
    }

    int hauteur = atoi(argv[1]);
    int largeur = atoi(argv[2]);
    int seed = atoi(argv[3]);
    srand((unsigned)seed);

    App app;
    if (!create_window("Civilization", &app)) {
        printf("Erreur init SDL\n");
        return -1;
    }

    Game game;
    Map map;
    Interface interface;

    game_init(&game);
    Tech* techroot = init_tech_tree();
    game.current_tech=techroot;

    map.hauteur = 0;
    map.largeur = 0;
    if (!init_map_size(&map, hauteur, largeur)) {
        destroy_sdl(&app);
        printf("Erreur init map\n");
        return -1;
    }

    generate_map(&map, seed);

    Mix_OpenAudio(48000,MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024);
    Mix_VolumeMusic(30);
    Mix_Music *music_jeu = Mix_LoadMUS("static/music/Marketplace.mp3");
    Mix_Music *music_menu = Mix_LoadMUS("static/music/Castle-Road.mp3");

    if (!music_jeu||!music_menu|| Mix_OpenAudio(48000, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024)<0) {
        printf("Erreur init music\n");
        exit(-1);
    }




    int x = largeur / 2;
    int y = hauteur / 2;

    unit_create(COLON, x, y, &map, &game);

    city_create(&game, &map, y, x);
    map.cases[y][x].ville->population = 0;
    game.science_totale = 500;

    unit_create(GUERRIER, x, y+3, &map, &game);

    map.cases[y+3][x].unit->ally = 0; // Unité ennemie

    if (x + 10 < map.largeur) {
        unit_create(GUERRIER, x + 10, y, &map, &game);
    }
    if (x + 1 < map.largeur) {
        unit_create(GUERRIER, x + 1, y, &map, &game);
    }
    if (x - 1 >= 0) {
        unit_create(COLON, x - 1, y, &map, &game);
    }

    initialise_barbares(&map, 5, &game);

    Camera cam;
    camera_init(&cam, 0, 0, 1.0f);

    Input input = {0};
    int selectedx = -1;
    int selectedy = -1;

    Citymenu citymenu = {0};
    Citymenu_Init(&citymenu, &app);
    
    int running = 1;
    MenuDem menuDem;
    MenuPause mp;
    MenuDem_init(&menuDem, &app);
    InitMenuPause(&mp,&app);
    interface_init(&interface,&app);
    int w, h;
    Etat etat = ETAT_MENU;
    Etat etat_ancien = ETAT_MENU;
    Mix_PlayMusic(music_menu,-1);

    while (running && app.running) {
    
        SDL_GetWindowSize(app.window, &w, &h);
        int taille_case = (int)(((float)w / (float)map.largeur) * cam.zoom);
        if (taille_case < 1) {
            taille_case = 1;
        }

        if (etat!=etat_ancien) {
            Mix_HaltMusic();
            if (etat == ETAT_JEU) {
                Mix_PlayMusic(music_jeu,-1);
            }
            if (etat == ETAT_MENU) {
                Mix_PlayMusic(music_menu,-1);
            }
            etat_ancien=etat;
        }

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running = 0;
            }

        
            
            inputs(&event, &input, &app, &cam, taille_case, map.largeur, map.hauteur, &selectedx, &selectedy, &map, &citymenu, &game, &menuDem, &etat, &interface, &mp);
            // Ne pas traiter le même clic qui vient d'ouvrir le menu
        }
        SDL_SetRenderDrawColor(app.renderer,0,0,0,255);
        SDL_RenderClear(app.renderer);
        if (etat == ETAT_MENU) {
            MenuDem_render(&menuDem, &app);
        }
        if (etat == ETAT_JEU|| etat==ETAT_PAUSE) {
            render_map(&app, &map, &cam, selectedx, selectedy);
            Citymenu_Render(&app, &map, &cam, &citymenu, &game);
            interface_render(&interface, &app, &game);
        }
        if (etat == ETAT_PAUSE) {
            RenderMenuPause(&mp,&app);
        }

        SDL_RenderPresent(app.renderer);
        render_map(&app, &map, &cam, selectedx, selectedy);
        Citymenu_Render(&app, &map, &cam, &citymenu, &game);
        
    }

    cleanup_game_state(&map, &game,techroot);
    Citymenu_Destroy(&citymenu);
    Mix_FreeMusic(music_jeu);
    Mix_CloseAudio();
    destroy_sdl(&app);
    free_map_contents(&map);
    return 0;
}
