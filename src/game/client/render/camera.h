#ifndef CAMERA_H
#define CAMERA_H

extern int camera_x;
extern int camera_y;
extern int camera_view_w;
extern int camera_view_h;

void CameraInit(int view_w, int view_h);
void CameraMouvement(int dx, int dy);
void CameraCenter(int x, int y);
void CameraSuivi(int cursor_x, int cursor_y);

#endif