#ifndef RENDER_DEPLACEMENT_H
#define RENDER_DEPLACEMENT_H

#include <stdbool.h>
#include <ncurses.h>
#include "../../deplacement.h"
#include "../render.h"

void HighlightAccessibleCases(Map* map, int startX, int startY, int PMmax);

#endif
