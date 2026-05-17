#include "camera.h"
#include "../render.h"
#include "game/map.h"
#include "../gamestate.h"
#include "../../technologies.h"

//intialisation de la caméra
int camera_x = 0;
int camera_y = 0;
int camera_view_w = 0;
int camera_view_h = 0;

int cameraxTech = 0;
int camerayTech = 0;
int cameraViewwTech = 0;
int cameraViewhTech = 0;


static void CameraBornee() { // Empêche la caméra de sortir des limites de la carte
	int max_x = (MapRuntimeLargeur > camera_view_w) ? (MapRuntimeLargeur - camera_view_w) : 0;
	int max_y = (MapRuntimeHauteur > camera_view_h) ? (MapRuntimeHauteur - camera_view_h) : 0;

	if (camera_x < 0) camera_x = 0;
	if (camera_y < 0) camera_y = 0;
	if (camera_x > max_x) camera_x = max_x;
	if (camera_y > max_y) camera_y = max_y;
}

static void CameraBorneeTech() { // Empêche la caméra de sortir des limites de l'arbre des technologies
	(void)NodeCount;
}


void CameraInit(int view_w, int view_h) { //Initialisation de la taille de la vue de la caméra
	camera_view_w = view_w;
	camera_view_h = view_h;
	CameraBornee();
}

void CameraInitTech(int view_w, int view_h) { //Initialisation de la taille de la vue de la caméra pour l'arbre des technologies
	cameraViewwTech = view_w;
	cameraViewhTech = view_h;
	CameraBorneeTech();
}

void CameraMouvement(int dx, int dy) { //Déplace la caméra de dx et dy, puis vérifie les limites
	camera_x += dx;
	camera_y += dy;
	CameraBornee();
}

void CameraMouvementTech(int dx, int dy) { //Déplace la caméra de dx et dy pour l'arbre des technologies, puis vérifie les limites
	cameraxTech += dx;
	camerayTech += dy;
	CameraBorneeTech();
}

void CameraCenter(int x, int y) { //Centre la caméra sur les coordonnées (x, y) puis vérifie les limites
	camera_x = x - camera_view_w / 2;
	camera_y = y - camera_view_h / 2;
	CameraBornee();
}

void CameraCenterCity(int x, int y) { //Centre la caméra sur les coordonnées (x, y) pour une ville, puis vérifie les limites
	camera_x = x - camera_view_w / 4;
	camera_y = y - camera_view_h / 2;
	CameraBornee();
}

void CameraCenterTech(int x, int y) { //Centre la caméra sur les coordonnées (x, y) pour l'arbre des technologies, puis vérifie les limites
	cameraxTech = x - cameraViewwTech / 2;
	camerayTech = y - cameraViewhTech / 2;
	CameraBorneeTech();
}

void CameraSuivi(int cursor_x, int cursor_y) { //Fait suivre la caméra au curseur, en s'assurant que le curseur reste visible à l'écran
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

	CameraBornee();
}

void CameraSuiviTech(int cursor_x, int cursor_y) { //Fait suivre la caméra au curseur pour l'arbre des technologies, en s'assurant que le curseur reste visible à l'écran
	if (cursor_x < cameraxTech) {
		cameraxTech = cursor_x;
	} else if (cursor_x > cameraxTech + cameraViewwTech - 1) {
		cameraxTech = cursor_x - (cameraViewwTech - 1);
	}

	if (cursor_y < camerayTech) {
		camerayTech = cursor_y;
	} else if (cursor_y > camerayTech + cameraViewhTech - 1) {
		camerayTech = cursor_y - (cameraViewhTech - 1);
	}

	CameraBorneeTech();
}