#include "render_map.h"

#include <SDL2/SDL.h>

void render_map(App* app, Map* map, Camera* cam, int selectedx, int selectedy) {
    
    SDL_Renderer* renderer = app->renderer;

    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

    int base_case = (w + map->largeur - 1) / map->largeur;

    int taille_case = (int)(base_case * cam->zoom);

    for (int i = 0; i < map->hauteur; i++) {
        for (int j = 0; j < map->largeur; j++) {

            int hexw = taille_case;
            int hexh = taille_case * 3 / 2;

            int px = (int)(j * hexw) + (i % 2) * (hexw / 2) - cam->x;

            int py =
                (int)(i * (hexh / 1.92))
                - cam->y;

            SDL_Rect dest = { px, py, hexw, hexh};

            switch (map->cases[i][j].TypeDeTerrain) {

                case Plaine:
                    SDL_RenderCopy(renderer, app->textures[0], NULL, &dest);
                    break;

                case Foret:
                    SDL_RenderCopy(renderer, app->textures[1], NULL, &dest);
                    break;

                case Montagne:
                    SDL_RenderCopy(renderer, app->textures[2], NULL, &dest);
                    break;

                case Eau:
                    SDL_RenderCopy(renderer, app->textures[3], NULL, &dest);
                    break;

                case Desert:
                    SDL_RenderCopy(renderer, app->textures[4], NULL, &dest);
                    break;

                case Toundra:
                    SDL_RenderCopy(renderer, app->textures[5], NULL, &dest);
                    break;
            }

            if (map->cases[i][j].ville != NULL) {
                SDL_RenderCopy(renderer, app->textures[7], NULL, &dest);
            }

            if (i == selectedy && j == selectedx) {
                SDL_RenderCopy(renderer, app->textures[6], NULL, &dest);
            }
        }
    }

}