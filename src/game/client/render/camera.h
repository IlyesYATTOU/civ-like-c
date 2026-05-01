#ifndef CAMERA_H
#define CAMERA_H

extern int camera_x;
extern int camera_y;
extern int camera_view_w;
extern int camera_view_h;
<<<<<<< HEAD
=======
extern int cameraxTech;
extern int camerayTech;
extern int cameraViewwTech;
extern int cameraViewhTech;
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

void CameraInit(int view_w, int view_h);
void CameraMouvement(int dx, int dy);
void CameraCenter(int x, int y);
void CameraSuivi(int cursor_x, int cursor_y);
<<<<<<< HEAD
=======
void CameraInitTech(int view_w, int view_h);
void CameraMouvementTech(int dx, int dy);
void CameraCenterTech(int x, int y);
void CameraSuiviTech(int cursor_x, int cursor_y);
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

#endif