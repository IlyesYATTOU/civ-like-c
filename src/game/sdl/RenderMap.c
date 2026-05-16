#include "RenderMap.h"

void render_map(App* app,
                Map* map,
                Camera* camera,
                int selectedx,
                int selectedy,
                int largeur,
                int hauteur,
                int taille_case)
{
    SDL_Renderer* renderer = app->renderer;

    for (int i = 0; i < hauteur; i++) {

        for (int j = 0; j < largeur; j++) {

            int hexw = taille_case;
            int hexh = taille_case * 3 / 2;

            // position monde -> écran
            int px =
                j * hexw
                + (i % 2) * (hexw / 2)
                - camera->x;

            int py =
                i * (hexh / 1.92)
                - camera->y;

            SDL_Rect dest = {
                px,
                py,
                taille_case,
                hexh
            };

    
            int type = map->cases[i][j].TypeDeTerrain;
            if (type >= 0 && type < 7) {

                SDL_RenderCopy(
                    renderer,
                    app->terrain_textures[type],
                    NULL,
                    &dest
                );
            }

            
            if (map->cases[i][j].ville != NULL) {

                int tex_id = (i + j) % 4;

                SDL_RenderCopy(
                    renderer,
                    app->city_textures[tex_id],
                    NULL,
                    &dest
                );
            }

            
            if (i == selectedy && j == selectedx) {

                SDL_RenderCopy(
                    renderer,
                    app->terrain_textures[6],
                    NULL,
                    &dest
                );
            }
        }
    }
}