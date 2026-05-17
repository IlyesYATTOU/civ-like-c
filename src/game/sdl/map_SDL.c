#include "../map.h"
#include <SDL2/SDL.h>
#include <SDL2/SDL_image.h>
#include <SDL2/SDL_ttf.h>
#include <stdio.h>
#include <math.h>
#include "../map.h"
#include "../game.h"
#include "../cities.h"
#include "../unit.h"


int pgcd(int a, int b) {
    while (b!=0) {
        int c=b;
        b=a%b;
        a=c;
    }
    return a;
}

int main(int argc, char* argv[]) {
    if (argc<4) {
        printf("Il manque une donnée : hauteur, largeur, seed\n");
        exit(-1);
    }

    if (argc>4) {
        printf("Il y a trop de données : hauteur, largeur, seed\n");
        exit(-1);
    }

    int seed = atoi(argv[3]);
    int hauteur = atoi(argv[1]);
    int largeur = atoi(argv[2]);


    Game game;
    Map map;
    map.hauteur = 0;
    map.largeur = 0;

    game_init(&game);
    if (!init_map_size(&map, hauteur, largeur)) {
        fprintf(stderr, "Failed to initialize map of size %d x %d\n", hauteur, largeur);
        exit(-1);
    }
    generate_map(&map, seed);
    int x = largeur / 2;
    int y = hauteur / 2;

    unit_create(COLON, x, y, &map, &game);

    // --- SHOWCASE DE LA VILLE AVANCEE ---
    city_create(&game, &map, y, x);
    map.cases[y][x].ville->population = 0; // Augmente la population pour faire grossir la ville
    game.science_totale = 500;
    if (x + 10 < map.largeur) {
        unit_create(GUERRIER, x + 10, y, &map, &game); // Ajoute une unité pour montrer les unités à côté de la ville
    }

    // On pose quelques unités autour pour l'exemple
    if (x + 1 < map.largeur) unit_create(GUERRIER, x + 1, y, &map, &game);
    if (x - 1 >= 0) unit_create(COLON, x - 1, y, &map, &game);
    // -------------------------------------


    if (SDL_Init(SDL_INIT_EVERYTHING)!=0) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in init: %s", SDL_GetError());
        exit(-1);
    }
    atexit(SDL_Quit);

    if (IMG_Init(IMG_INIT_PNG) != IMG_INIT_PNG) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in image init: %s", IMG_GetError());
        exit(-1);
    }
    atexit(IMG_Quit);

    if (TTF_Init() ==-1) {
        fprintf(stderr, "Error in ttf : %s", TTF_GetError());
        exit(-1);
    }
    atexit(TTF_Quit);

    SDL_Window *window;
    window = SDL_CreateWindow("Civilization", SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, 800, 600, SDL_WINDOW_SHOWN | SDL_WINDOW_RESIZABLE);
    if (!window) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in window init: %s", SDL_GetError());
        exit(-1);
    }

    SDL_Renderer *renderer;
    renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        SDL_LogError(SDL_LOG_CATEGORY_APPLICATION, "Error in renderer init: %s", SDL_GetError());
        exit(-1);
    }

    SDL_Texture *textures[8];
    textures[0] = IMG_LoadTexture(renderer, "static/tiles/plaine.png");
    textures[1] = IMG_LoadTexture(renderer, "static/tiles/foret.png");
    textures[2] = IMG_LoadTexture(renderer, "static/tiles/montagne.png");
    textures[3] = IMG_LoadTexture(renderer, "static/tiles/eau.png");
    textures[4] = IMG_LoadTexture(renderer, "static/tiles/desert.png");
    textures[5] = IMG_LoadTexture(renderer, "static/tiles/toundra.png");
    textures[6] = IMG_LoadTexture(renderer, "static/tiles/hexrouge.png");
    textures[7] = IMG_LoadTexture(renderer, "static/cities/single_house_yellow.png");

    int offsetx=0;
    int offsety=0;
    float zoom = 1.0;
    int selectedx =-1;
    int selectedy = -1;
    
    int running = 1;
    while (running) {
        int w;
        int h;
        SDL_GetWindowSize(window, &w,&h);
        int taille_case =(int)(w+largeur-1)/largeur*zoom;
//        SDL_Rect bouton_tech = {10,10,100,40};
        SDL_Event event;
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                running =0;
            }
            if (event.type == SDL_KEYDOWN) {
                switch (event.key.keysym.sym) {
                case SDLK_UP: offsety-=20;
                break;
                case SDLK_DOWN: offsety+=20;
                break;
                case SDLK_LEFT: offsetx-=20;
                break;
                case SDLK_RIGHT: offsetx+=20;
                break;
                case (SDLK_KP_PLUS): {
                int mousex;
                int mousey;
                SDL_GetMouseState(&mousex,&mousey);
                float old_zoom = zoom;
                zoom+=0.1;
                if (zoom>10.0) {
                    zoom=10.0;
                }

                offsetx = ((offsetx+mousex)*zoom/old_zoom-mousex);
                offsety = ((offsety+mousey)*zoom/old_zoom-mousey);
                break;
            }
                case (SDLK_KP_MINUS): {
                int mousex;
                int mousey;
                SDL_GetMouseState(&mousex,&mousey);
                float old_zoom = zoom;
                zoom-=0.1;
                if (zoom<0.7) {
                    zoom=0.7;
                }

                offsetx = ((offsetx+mousex)*zoom/old_zoom-mousex);
                offsety = ((offsety+mousey)*zoom/old_zoom-mousey);
                break;
            }
                

                }
            }
            if (event.type == SDL_MOUSEBUTTONDOWN) {
                int mindist=-1;
                selectedx = (event.button.x+offsetx)/taille_case;
                selectedy = (event.button.y +offsety)/(taille_case*3/2);
                for (int i=0;i<hauteur;i++) {
                    for (int j =0;j<largeur;j++) {
                        int hexw = taille_case;
                        int hexh= taille_case*3/2;
                        int cx =j*hexw+(i%2)*(hexw/2)+hexw/2;
                        int cy=i*(hexh/1.92)+(hexh/1.5);
                        int dx = event.button.x+offsetx-cx;
                        int dy = event.button.y +offsety-cy;
                        int dist = dx*dx+dy*dy;
                        if (mindist==-1||dist<mindist) {
                            mindist=dist;
                            selectedx=j;
                            selectedy=i;
                        }
                    }
                }
            }
        }

        SDL_RenderClear(renderer);

        for (int i=0; i<hauteur; i++) {
            for (int j=0;j<largeur;j++) {
                int hexw = taille_case;
                int hexh= taille_case*3/2;
                int px = j*(hexw)+(i%2)*(hexw/2)-offsetx;
                int py = i*(hexh/1.92)-offsety;
                SDL_Rect dest = {px, py, taille_case, hexh};\

                if (map.cases[i][j].TypeDeTerrain == Plaine) {
                    SDL_RenderCopy(renderer, textures[0], NULL, &dest);
                } else if (map.cases[i][j].TypeDeTerrain == Foret) {
                    SDL_RenderCopy(renderer, textures[1], NULL, &dest);
                } else if (map.cases[i][j].TypeDeTerrain == Montagne) {
                    SDL_RenderCopy(renderer, textures[2], NULL, &dest);
                } else if (map.cases[i][j].TypeDeTerrain == Eau) {
                    SDL_RenderCopy(renderer, textures[3], NULL, &dest);
                } else if (map.cases[i][j].TypeDeTerrain == Desert) {
                    SDL_RenderCopy(renderer, textures[4], NULL, &dest);
                } else if (map.cases[i][j].TypeDeTerrain == Toundra) {
                    SDL_RenderCopy(renderer, textures[5], NULL, &dest);
                }
                if (map.cases[i][j].ville) {
                    SDL_RenderCopy(renderer, textures[7], NULL, &dest);
                }
                if (i==selectedy&&j==selectedx) {
                    SDL_RenderCopy(renderer, textures[6], NULL, &dest);
                }
            }
        }
        SDL_RenderPresent(renderer);
    }


    for (int i=0;i<8;i++) {
        SDL_DestroyTexture(textures[i]);
    }
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    free_map_contents(&map);
    return 0;
}

