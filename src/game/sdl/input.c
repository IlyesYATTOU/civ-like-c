#include "input.h"

void handle_input(SDL_Event* event,
                  InputState* input,
                  Game* game,
                  Map* map,
                  Camera* camera,
                  int* selectedx,
                  int* selectedy,
                  int largeur,
                  int hauteur,
                  int taille_case) {
                    
    if (event->type == SDL_QUIT) {
        (void)game;
        return;
    }

    (void)input;
    (void)map;
    if (event->type == SDL_KEYDOWN) {

        switch (event->key.keysym.sym) {

            case SDLK_UP:
                camera_move(camera, 0, -20);
                break;

            case SDLK_DOWN:
                camera_move(camera, 0, 20);
                break;

            case SDLK_LEFT:
                camera_move(camera, -20, 0);
                break;

            case SDLK_RIGHT:
                camera_move(camera, 20, 0);
                break;

            case SDLK_KP_PLUS:
                camera_zoom(camera, 1.1f);
                break;

            case SDLK_KP_MINUS:
                camera_zoom(camera, 0.9f);
                break;
        }
    }

    if (event->type == SDL_MOUSEBUTTONDOWN) {

        int mindist = -1;

        *selectedx = (event->button.x + camera->x) / taille_case;
        *selectedy = (event->button.y + camera->y) / (taille_case * 3 / 2);

        for (int i = 0; i < hauteur; i++) {
            for (int j = 0; j < largeur; j++) {

                int hexw = taille_case;
                int hexh = taille_case * 3 / 2;

                int cx = j * hexw + (i % 2) * (hexw / 2) + hexw / 2;
                int cy = i * (hexh / 1.92) + (hexh / 1.5);

                int dx = event->button.x + camera->x - cx;
                int dy = event->button.y + camera->y - cy;

                int dist = dx * dx + dy * dy;

                if (mindist == -1 || dist < mindist) {
                    mindist = dist;
                    *selectedx = j;
                    *selectedy = i;
                }
            }
        }
    }
}