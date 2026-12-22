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
#include "../initial_state.h"

static void cleanup_game_state(Map* map, Game* game) {
    game_clear(game, map);

    if (NodeCount>0) {
        free_from_root(nodes[0].tech);
        NodeCount=0;
        to_unlock=0;
    }
}

void new_game(Game *game, Map *map, int h, int l, int seed, Citymenu *citymenu, App *app) {
    cleanup_game_state(map, game);

    game_init(game);
    game->current_tech = init_tech_tree();

    init_map_size(map,h,l);
    generate_map(map,seed);
    setup_initial_state(map, game, max_barbarians, NULL, NULL);

    Citymenu_Destroy(citymenu);
    Citymenu_Init(citymenu,app);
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
    Interface interface = {0};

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

    int audio = Mix_OpenAudio(48000, MIX_DEFAULT_FORMAT, MIX_DEFAULT_CHANNELS, 1024);
    Mix_VolumeMusic(30);
    Mix_Music *music_jeu = Mix_LoadMUS("static/music/Marketplace.mp3");
    Mix_Music *music_menu = Mix_LoadMUS("static/music/Castle-Road.mp3");

    if (audio < 0 || !music_jeu || !music_menu) {
        printf("Erreur init music\n");
        cleanup_game_state(&map, &game);
        destroy_sdl(&app);
        return -1;
    }

    setup_initial_state(&map, &game, config->barbarians, NULL, NULL);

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
    }

    cleanup_game_state(&map, &game);
    Citymenu_Destroy(&citymenu);
    Mix_FreeMusic(music_jeu);
    Mix_FreeMusic(music_menu);
    Mix_CloseAudio();
    TTF_CloseFont(menuDem.font_title);
    TTF_CloseFont(menuDem.font);
    TTF_CloseFont(mp.font);
    TTF_CloseFont(mf.font_title);
    TTF_CloseFont(mf.font);
    TTF_CloseFont(interface.font);
    destroy_sdl(&app);
    return 0;
}
