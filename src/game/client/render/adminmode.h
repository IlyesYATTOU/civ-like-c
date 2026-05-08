#ifndef ADMINMODE_H
#define ADMINMODE_H

#include "../../map.h"

struct Game;

int AdminModeIsEnabled(void);
void AdminModeToggle(void);
void AdminModeSet(int enabled);
void AdminModeGiveScience(struct Game* game, int amount);
void AdminModeGiveGold(struct Game* game, int amount);
void AdminModeInspectTile(Map* map, struct Game* game, int x, int y);
void AdminModeTeleport(Map* map, struct Game* game, int x, int y);
#endif
