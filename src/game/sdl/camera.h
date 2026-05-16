#ifndef CAMERA_H
#define CAMERA_H

typedef struct {

    int x;
    int y;

    float zoom;

} Camera;


void camera_init(Camera* camera);
void camera_move(Camera* camera, int dx, int dy);
void camera_set(Camera* camera, int x, int y);
void camera_zoom(Camera* camera, float zoomlevel);
void camera_center(Camera* camera, int x, int y, int screen_w, int screen_h);

#endif