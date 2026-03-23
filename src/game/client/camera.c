#include "camera.h"
#include "../map.h"

int camera_x = 0;
int camera_y = 0;
int camera_view_w = 0;
int camera_view_h = 0;

static void camera_clamp() {
	int max_x = (Largeur > camera_view_w) ? (Largeur - camera_view_w) : 0;
	int max_y = (Hauteur > camera_view_h) ? (Hauteur - camera_view_h) : 0;

	if (camera_x < 0) camera_x = 0;
	if (camera_y < 0) camera_y = 0;
	if (camera_x > max_x) camera_x = max_x;
	if (camera_y > max_y) camera_y = max_y;
}

void camera_set_viewport(int view_w, int view_h) {
	camera_view_w = view_w;
	camera_view_h = view_h;
	camera_clamp();
}

void camera_move(int dx, int dy) {
	camera_x += dx;
	camera_y += dy;
	camera_clamp();
}

void camera_center_on(int x, int y) {
	camera_x = x - camera_view_w / 2;
	camera_y = y - camera_view_h / 2;
	camera_clamp();
}

void camera_follow_cursor(int cursor_x, int cursor_y) {
	if (cursor_x < camera_x) {
		camera_x = cursor_x;
	} else if (cursor_x > camera_x + camera_view_w - 1) {
		camera_x = cursor_x - (camera_view_w - 1);
	}

	if (cursor_y < camera_y) {
		camera_y = cursor_y;
	} else if (cursor_y > camera_y + camera_view_h - 1) {
		camera_y = cursor_y - (camera_view_h - 1);
	}

	camera_clamp();
}