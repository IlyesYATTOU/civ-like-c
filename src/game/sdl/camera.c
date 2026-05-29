#include "camera.h"
#include <SDL2/SDL.h>

void camera_init(Camera* cam, int x, int y, float zoom) {
    cam->x = x;
    cam->y = y;
    cam->zoom = zoom;
}

void camera_move(Camera* cam, int dx, int dy) {
    cam->x += dx;
    cam->y += dy;
}


void camera_center_on(Camera* cam, int x, int y, int screen_w, int screen_h) {
    cam->x = x - screen_w / 2;
    cam->y = y - screen_h / 2;
}

void camera_zoom(Camera* cam, float zoom_factor, int x, int y) {
    float old_zoom = cam->zoom;
    cam->zoom *= zoom_factor;
    if (cam->zoom > 10.0) {
        cam->zoom = 10.0;
    }
    if (cam->zoom < 0.7) {
        cam->zoom = 0.7;
    }

    cam->x = (int) ( (cam->x+x)* cam->zoom/old_zoom-x);
    cam->y = (int) ( (cam->y+y)* cam->zoom/old_zoom-y);
}

void camera_place(Camera* cam, int x, int y) {
    cam->x = x;
    cam->y = y;
}