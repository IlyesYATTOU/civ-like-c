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
#include "main_menu.h"
#include "interface_map.h"
#include "../game.h"
#include "../map.h"
#include "../cities.h"
#include "../unit.h"
#include "../initial_state.h"
#include "../barbares.h"


void new_game(Game *game, Map *map, int h, int l, int seed, Citymenu *citymenu, App *app) {
    for (List *list = game->units; list !=NULL;) {
        List *next = list->next;
        Unit *unit = *(Unit**)list->data;
        free_unit(unit, map, game);
        list =next;
    }
    for (List *list = game->villes; list !=NULL;) {
        List *next = list->next;
        Ville *ville = *(Ville**)list->data;
        city_destroy(game, map, ville);
        list =next;
    }
    free_map_contents(map);
    if (NodeCount>0) {
        free_from_root(nodes[0].tech);
        NodeCount=0;
        to_unlock=0;
    }
    game_init(game);
    Tech *root = init_tech_tree();
    game->current_tech=root;

    map->hauteur=0;
    map->largeur=0;
    init_map_size(map,h,l);
    generate_map(map,seed);

    int x = l/2;
    int y = h/2;

    unit_create(COLON, x,y,map,game);
    city_create(game,map,y,x);
    map->cases[y][x].ville->population=0;
    game->science_totale=500;
    unit_create(GUERRIER,x,y+3,map,game);
    map->cases[y+3][x].unit->ally=0;

    if (x+10<map->largeur) {
        unit_create(GUERRIER, x+10,y,map,game);
    }
    if (x+1<map->largeur) {
        unit_create(GUERRIER, x+1,y,map,game);
    }
    if (x-1>=0) {
        unit_create(COLON, x-1,y,map,game);
    }
    initialise_barbares(map,5,game);
    Citymenu_Init(citymenu,app);

}


static void cleanup_game_state(Map* map, Game* game) {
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

    if (NodeCount>0) {
        free_from_root(nodes[0].tech);
        NodeCount=0;
        to_unlock=0;
    }

    free_map_contents(map);
}

int run_sdl_game(const LaunchConfig* config) {
    if (config == NULL) {
        return -1;
    }

    srand(config->seed);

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
    game.current_tech = techroot;
    max_turn = config->turns;
    max_barbarians = config->barbarians;

    map.hauteur = 0;
    map.largeur = 0;
    if (!init_map_size(&map, config->height, config->width)) {
        destroy_sdl(&app);
        printf("Erreur init map\n");
        return -1;
    }

    generate_map(&map, (int)config->seed);

    Mix_OpenAudio(48000, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024);
    Mix_VolumeMusic(30);
    Mix_Music *music_jeu = Mix_LoadMUS("static/music/Marketplace.mp3");
    Mix_Music *music_menu = Mix_LoadMUS("static/music/Castle-Road.mp3");

    if (!music_jeu || !music_menu || Mix_OpenAudio(48000, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024) < 0) {
        printf("Erreur init music\n");
        cleanup_game_state(&map, &game);
        destroy_sdl(&app);
        return -1;
    }

    int x = config->width / 2;
    int y = config->height / 2;
    setup_initial_state(&map, &game, config->barbarians, &x, &y);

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
    MenuFin mf;
    MenuFin_init(&mf, &app);
    MenuDem_init(&menuDem, &app);
    InitMenuPause(&mp,&app);
    interface_init(&interface,&app);
    int w, h;
    Etat etat = ETAT_MENU;
    Etat etat_ancien = ETAT_MENU;
    Mix_PlayMusic(music_menu, -1);

    while (running && app.running) {
        SDL_GetWindowSize(app.window, &w, &h);
        int taille_case = (int)(((float)w / (float)map.largeur) * cam.zoom);
        if (taille_case < 1) {
            taille_case = 1;
        }

        if (etat != etat_ancien) {
            Mix_HaltMusic();
            if (etat == ETAT_JEU) {
                Mix_PlayMusic(music_jeu, -1);
            }
            if (etat == ETAT_MENU) {
                Mix_PlayMusic(music_menu, -1);
            }
            etat_ancien = etat;
        }

        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                app.running = 0;
            }
            inputs(&event, &input, &app, &cam, taille_case, map.largeur, map.hauteur, &selectedx, &selectedy, &map, &citymenu, &game, &menuDem, &etat, &interface, &mp, config->seed ,&mf);
            // Ne pas traiter le même clic qui vient d'ouvrir le menu
        }

        SDL_SetRenderDrawColor(app.renderer, 0, 0, 0, 255);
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
        if ((etat==ETAT_JEU||etat==ETAT_PAUSE)&&game.status !=0) {
            mf.condition=game.status;
            mf.score= score(&game);
            etat = ETAT_FIN;
        }
        if (etat ==ETAT_FIN) {
            render_map(&app,&map,&cam,selectedx,selectedy);
            MenuFin_render(&mf,&app);
        }

        SDL_RenderPresent(app.renderer);
        render_map(&app, &map, &cam, selectedx, selectedy);
        Citymenu_Render(&app, &map, &cam, &citymenu, &game);
    }

    cleanup_game_state(&map, &game);
    Citymenu_Destroy(&citymenu);
    Mix_FreeMusic(music_jeu);
    Mix_FreeMusic(music_menu);
    Mix_CloseAudio();
    TTF_CloseFont(menuDem.font_title);
    TTF_CloseFont(menuDem.font);
    destroy_sdl(&app);
    return 0;
}
