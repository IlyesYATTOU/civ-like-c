#ifndef CAMERA_H
#define CAMERA_H

extern int camera_x;
extern int camera_y;
extern int camera_view_w;
extern int camera_view_h;
extern int cameraxTech;
extern int camerayTech;
extern int cameraViewwTech;
extern int cameraViewhTech;

void CameraInit(int view_w, int view_h);
void CameraMouvement(int dx, int dy);
void CameraCenter(int x, int y);
void CameraCenterCity(int x, int y);
void CameraSuivi(int cursor_x, int cursor_y);
void CameraInitTech(int view_w, int view_h);
void CameraMouvementTech(int dx, int dy);
void CameraCenterTech(int x, int y);
void CameraSuiviTech(int cursor_x, int cursor_y);

#endif