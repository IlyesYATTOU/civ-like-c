#include "camera.h"
#include "game/map.h"
<<<<<<< HEAD
=======
#include "../gamestate.h"
#include "../../technologies.h"
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081

//intialisation de la caméra
int camera_x = 0;
int camera_y = 0;
int camera_view_w = 0;
int camera_view_h = 0;

<<<<<<< HEAD
=======
int cameraxTech = 0;
int camerayTech = 0;
int cameraViewwTech = 0;
int cameraViewhTech = 0;


>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
static void CameraBornee() { // Empêche la caméra de sortir des limites de la carte
	int max_x = (Largeur > camera_view_w) ? (Largeur - camera_view_w) : 0;
	int max_y = (Hauteur > camera_view_h) ? (Hauteur - camera_view_h) : 0;

	if (camera_x < 0) camera_x = 0;
	if (camera_y < 0) camera_y = 0;
	if (camera_x > max_x) camera_x = max_x;
	if (camera_y > max_y) camera_y = max_y;
}

<<<<<<< HEAD
=======
static void CameraBorneeTech() { // Empêche la caméra de sortir des limites de l'arbre des technologies
	int TechTreeWidth = 0;
	int TechTreeHeight = 0;

	for (int i = 0; i < NodeCount; i++) {
		TechNode *node = &nodes[i];
		int node_right = node->depth + 1;
		int node_bottom = node->posY + 1;

		if (node_right > TechTreeWidth) TechTreeWidth = node_right;
		if (node_bottom > TechTreeHeight) TechTreeHeight = node_bottom;
	}
	
	int max_x = (TechTreeWidth > cameraViewwTech) ? (TechTreeWidth - cameraViewwTech) : 0;
	int max_y = (TechTreeHeight > cameraViewhTech) ? (TechTreeHeight - cameraViewhTech) : 0;

	if (cameraxTech < 0) cameraxTech = 0;
	if (camerayTech < 0) camerayTech = 0;
	if (cameraxTech > max_x) cameraxTech = max_x;
	if (camerayTech > max_y) camerayTech = max_y;
}


>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
void CameraInit(int view_w, int view_h) { //Initialisation de la taille de la vue de la caméra
	camera_view_w = view_w;
	camera_view_h = view_h;
	CameraBornee();
}

<<<<<<< HEAD
=======
void CameraInitTech(int view_w, int view_h) { //Initialisation de la taille de la vue de la caméra pour l'arbre des technologies
	cameraViewwTech = view_w;
	cameraViewhTech = view_h;
	CameraBorneeTech();
}

>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
void CameraMouvement(int dx, int dy) { //Déplace la caméra de dx et dy, puis vérifie les limites
	camera_x += dx;
	camera_y += dy;
	CameraBornee();
}

<<<<<<< HEAD
=======
void CameraMouvementTech(int dx, int dy) { //Déplace la caméra de dx et dy pour l'arbre des technologies, puis vérifie les limites
	cameraxTech += dx;
	camerayTech += dy;
	CameraBorneeTech();
}

>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
void CameraCenter(int x, int y) { //Centre la caméra sur les coordonnées (x, y) puis vérifie les limites
	camera_x = x - camera_view_w / 2;
	camera_y = y - camera_view_h / 2;
	CameraBornee();
}

<<<<<<< HEAD
=======
void CameraCenterTech(int x, int y) { //Centre la caméra sur les coordonnées (x, y) pour l'arbre des technologies, puis vérifie les limites
	cameraxTech = x - cameraViewwTech / 2;
	camerayTech = y - cameraViewhTech / 2;
	CameraBorneeTech();
}

>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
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
<<<<<<< HEAD
=======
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
>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
}