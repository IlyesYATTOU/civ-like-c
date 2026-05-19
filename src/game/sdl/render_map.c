#include "render_map.h"

#include <SDL2/SDL.h>

static void render_texture_preserve_aspect(SDL_Renderer* renderer, SDL_Texture* tex, SDL_Rect dest) {
    if (!renderer || !tex) return;

    // Render the tile to the full destination area.
    // The art is expected to be cropped to the logical tile footprint.
    SDL_RenderCopy(renderer, tex, NULL, &dest);
}

void render_map(App* app, Map* map, Camera* cam, int selectedx, int selectedy) {
    
    SDL_Renderer* renderer = app->renderer;

    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

    int base_case = (w + map->largeur - 1) / map->largeur;

    int taille_case = (int)(base_case * cam->zoom);

    for (int i = 0; i < map->hauteur; i++) {
        for (int j = 0; j < map->largeur; j++) {

            int hexw = taille_case;
            int hexh = taille_case;


            int px = (int)(j * (hexw * 0.75f)) - cam->x;

            int py = (int)(i * (hexh * 0.75f) + (j % 2) * (hexh / 2)) - cam->y;
            
            SDL_Rect dest = { px, py, hexw, hexh };



            switch (map->cases[i][j].TypeDeTerrain) {

                case Plaine:
                    render_texture_preserve_aspect(renderer, app->textures[0], dest);
                    break;

                case Foret:
                    render_texture_preserve_aspect(renderer, app->textures[1], dest);
                    break;

                case Montagne:
                    render_texture_preserve_aspect(renderer, app->textures[2], dest);
                    break;

                case Eau:
                    render_texture_preserve_aspect(renderer, app->textures[3], dest);
                    break;

                case Desert:
                    render_texture_preserve_aspect(renderer, app->textures[4], dest);
                    break;

                case Toundra:
                    render_texture_preserve_aspect(renderer, app->textures[5], dest);
                    break;
            }

            if (map->cases[i][j].ville != NULL) {
                int house_idx = (i + j) % 4;
                if (house_idx < 0) house_idx += 4;
                render_texture_preserve_aspect(renderer, app->house_textures[house_idx], dest);
            }

            if (i == selectedy && j == selectedx) {
                render_texture_preserve_aspect(renderer, app->textures[6], dest);
            }
        }
    }

}