#ifndef CAMERA_H
#define CAMERA_H

extern int camera_x;
extern int camera_y;
extern int camera_view_w;
extern int camera_view_h;

void camera_set_viewport(int view_w, int view_h);
void camera_move(int dx, int dy);
void camera_center_on(int x, int y);
void camera_follow_cursor(int cursor_x, int cursor_y);

#endif