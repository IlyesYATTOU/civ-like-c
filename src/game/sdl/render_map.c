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
    SDL_SetRenderDrawBlendMode(renderer, SDL_BLENDMODE_BLEND);

    int w, h;
    SDL_GetWindowSize(app->window, &w, &h);

    int taille_case = (int)(((float)w / (float)map->largeur) * cam->zoom);

    for (int row = 0; row < map->hauteur; row++) {
        for (int col = 0; col < map->largeur; col++) {

            int hexw = taille_case;
            int hexh = taille_case;

            int py = (int)(row * hexw) + (col % 2) * (hexw / 2) - cam->y;

            int px = (int)(col * (hexh / 1.3)) - cam->x;

            SDL_Rect tile_dest = {px, py, hexw, hexh};
            SDL_Rect dest = tile_dest;

            switch (map->cases[row][col].TypeDeTerrain) {

                case Plaine:
                    render_texture_preserve_aspect(renderer, app->textures[0], tile_dest);
                    break;

                case Foret:
                    render_texture_preserve_aspect(renderer, app->textures[1], tile_dest);
                    break;

                case Montagne:
                    render_texture_preserve_aspect(renderer, app->textures[2], tile_dest);
                    break;

                case Eau:
                    render_texture_preserve_aspect(renderer, app->textures[3], tile_dest);
                    break;

                case Desert:
                    render_texture_preserve_aspect(renderer, app->textures[4], tile_dest);
                    break;

                case Toundra:
                    render_texture_preserve_aspect(renderer, app->textures[5], tile_dest);
                    break;

            }

            if (map->cases[row][col].ville != NULL) {
                int house_idx = (row + col) % 4;
                if (house_idx < 0) house_idx += 4;
                render_texture_preserve_aspect(renderer, app->house_textures[house_idx], tile_dest);
            }

            if (map->cases[row][col].unit != NULL) {

                Unit* u = map->cases[row][col].unit;

                dest = (SDL_Rect){px, py + hexh/4, hexw, hexh};

                if (u->ally == 1) {
                    render_texture_preserve_aspect(renderer, app->unit_textures[0], dest); // allié
                } else {
                    render_texture_preserve_aspect(renderer, app->unit_textures[1], dest); // ennemi (barbare)
                }
            }

            if (map->cases[row][col].camp != NULL) {
                SDL_Rect camp_rect = {
                    px + hexw / 10,
                    py + hexh / 80,
                    hexw*0.8,
                    hexh*0.8
                };
                SDL_RenderCopy(renderer,app->camp[0],NULL,&camp_rect);
            }

            if (row == selectedy && col == selectedx) {
                SDL_RenderCopy(renderer, app->textures[6], NULL, &tile_dest);
            }
        }
    }

}