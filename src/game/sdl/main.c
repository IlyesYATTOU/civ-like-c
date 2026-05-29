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

static void cleanup_game_state(Map* map, Game* game, Tech* tech_root) {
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
        cleanup_game_state(&map, &game, techroot);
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
    MenuDem_init(&menuDem, &app);
    interface_init(&interface, &app);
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
                running = 0;
            }

            inputs(&event, &input, &app, &cam, taille_case, map.largeur, map.hauteur, &selectedx, &selectedy, &map, &citymenu, &game, &menuDem, &etat, &interface);
        }

        SDL_SetRenderDrawColor(app.renderer, 0, 0, 0, 255);
        SDL_RenderClear(app.renderer);
        if (etat == ETAT_MENU) {
            MenuDem_render(&menuDem, &app);
        }
        if (etat == ETAT_JEU) {
            render_map(&app, &map, &cam, selectedx, selectedy);
            Citymenu_Render(&app, &map, &cam, &citymenu, &game);
            interface_render(&interface, &app, &game);
        }

        SDL_RenderPresent(app.renderer);
        render_map(&app, &map, &cam, selectedx, selectedy);
        Citymenu_Render(&app, &map, &cam, &citymenu, &game);
    }

    cleanup_game_state(&map, &game, techroot);
    Citymenu_Destroy(&citymenu);
    Mix_FreeMusic(music_jeu);
    Mix_FreeMusic(music_menu);
    Mix_CloseAudio();
    destroy_sdl(&app);
    return 0;
}
