#ifndef Camera_H
#define Camera_H


typedef struct Camera{
    int x;
    int y;
    float zoom;
} Camera;

void camera_init(Camera* cam, int x, int y, float zoom);
void camera_move(Camera* cam, int dx, int dy);
void camera_center_on(Camera* cam, int x, int y);
void camera_zoom(Camera* cam, float zoom_factor, int center_x, int center_y);
void camera_place(Camera* cam, int x, int y, float zoom);

#endif