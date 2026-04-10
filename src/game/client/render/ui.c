#include <ncurses.h>
#include "../render.h"
#include <string.h>


WINDOW *top_ui = NULL;
WINDOW *right_ui = NULL;
WINDOW *bottom_ui = NULL;
WINDOW *map_win = NULL;
WINDOW *unit_win = NULL;

void InitUI() {
    if (top_ui) delwin(top_ui);
    if (right_ui) delwin(right_ui);
    if (bottom_ui) delwin(bottom_ui);
    if (map_win) delwin(map_win);
    if (unit_win) delwin(unit_win);

    top_ui = newwin(UI_HEIGHT, COLS, 0, 0);

    right_ui = newwin(
        LINES - UI_HEIGHT - UI_BOTTOM_HEIGHT,
        COLS - MAP_WIDTH,
        UI_HEIGHT,
        MAP_WIDTH
    );

    bottom_ui = newwin(UI_BOTTOM_HEIGHT, COLS, LINES - UI_BOTTOM_HEIGHT, 0);

    map_win = newwin(MAP_HEIGHT, MAP_WIDTH, UI_HEIGHT, 0);

    unit_win = newwin(10, 15, 0, 0);
}

void DrawBackground() {
    werase(map_win);
    wrefresh(map_win);
}

void DrawTopUi() {
    werase(top_ui);
    wattron(top_ui, A_DIM);

    box(top_ui, 0, 0);

    wattroff(top_ui, A_DIM);
    wrefresh(top_ui);
}

void DrawRightUi() {
    werase(right_ui);
    wattron(right_ui, A_DIM);

    box(right_ui, 0, 0);

    wattroff(right_ui, A_DIM);
    wrefresh(right_ui);
}

void DrawBottomUi() {
    werase(bottom_ui);
    wattron(bottom_ui, A_DIM);

    box(bottom_ui, 0, 0);

    wattron(bottom_ui, A_BOLD);

    const char *text = "Entrer : Selectionner | Flèches : Déplacer le curseur | +/- : Zoom | Q : Quitter";
    int x = (getmaxx(bottom_ui) - strlen(text)) / 2;

    mvwprintw(bottom_ui, 1, x, "%s", text);

    wattroff(bottom_ui, A_BOLD);
    wattroff(bottom_ui, A_DIM);

    wrefresh(bottom_ui);
}

void DrawUnitUI(int x, int y) {
    if (!DetailUnit) {
        werase(unit_win);
        wrefresh(unit_win);
        return;
    }

    int screen_x = HexaEcranX(x, y);
    int screen_y = HexaEcranY(y);

    int box_w = 15;
    int box_h = 10;

    int render_x = (screen_x + box_w > MAP_WIDTH) ? screen_x - box_w : screen_x + 1;
    int render_y = (screen_y - box_h < UI_HEIGHT) ? screen_y + 1 : screen_y - box_h;

    mvwin(unit_win, render_y, render_x);

    werase(unit_win);
    box(unit_win, 0, 0);

    mvwprintw(unit_win, 1, 1, "Unit");
    mvwprintw(unit_win, 2, 1, "X:%d Y:%d", x, y);

    wrefresh(unit_win);
}