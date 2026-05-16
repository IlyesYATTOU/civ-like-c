#include "camera.h"

void camera_init(Camera* camera) 
{
    camera->x = 0;
    camera->y = 0;
    camera->zoom = 1.0f;
}

void camera_move(Camera* camera, int dx, int dy) { //permet de déplacer la caméra en fonction des deltas dx et dy
    camera->x += dx;
    camera->y += dy;
}

void camera_set(Camera* camera, int x, int y) { //permet de positionner la caméra à des coordonnées spécifiques
    camera->x = x;
    camera->y = y;
}

void camera_zoom(Camera* camera, float zoomlevel) { //permet de zoomer ou dézoomer en fonction du zoomlevel
    camera->zoom *= zoomlevel;

    if (camera->zoom < 0.5f) {
        camera->zoom = 0.5f;
    }

    if (camera->zoom > 5.0f) {
        camera->zoom = 5.0f;
    }
}

void camera_center(Camera* camera, int x, int y, int screen_w, int screen_h) {
    camera->x = x - screen_w / 2;
    camera->y = y - screen_h / 2;
}