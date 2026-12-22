#include <string.h>
#include <ncurses.h>
#include <menu.h>

#include "../render.h"

MenuChoice RenderMenuDemarrage() {

    const char *title[] = {
        "   ____ _____     _____ _     ___ _____   _  _____ ___ ___  _   _ ",
        "  / ___|_ _\\ \\   / /_ _| |   |_ _|__  /  / \\|_   _|_ _/ _ \\| \\ | |",
        " | |    | | \\ \\ / / | || |    | |  / /  / _ \\ | |  | | | | |  \\| |",
        " | |___ | |  \\ V /  | || |___ | | / /_ / ___ \\| |  | | |_| | |\\  |",
        "  \\____|___|  \\_/  |___|_____|___/____/_/   \\_\\_| |___\\___/|_| \\_|"
    };

    const char *subtitle[] = {
        "  _____ _            _                     _                      _             _                             _                     ",
        " |_   _| |__   ___  | |_ _ __ _   _  ___  | |_ ___ _ __ _ __ ___ (_)_ __   __ _| |   _____  ___ __   ___ _ __(_) ___ _ __   ___ ___ ",
        "   | | | '_ \\ / _ \\ | __| '__| | | |/ _ \\ | __/ _ \\ '__| '_ ` _ \\| | '_ \\ / _` | |  / _ \\ \\/ / '_ \\ / _ \\ '__| |/ _ \\ '_ \\ / __/ _ \\",
        "   | | | | | |  __/ | |_| |  | |_| |  __/ | ||  __/ |  | | | | | | | | | | (_| | | |  __/>  <| |_) |  __/ |  | |  __/ | | | (_|  __/",
        "   |_| |_| |_|\\___|  \\__|_|   \\__,_|\\___|  \\__\\___|_|  |_| |_| |_|_|_| |_|\\__,_|_|  \\___/_/\\_\\ .__/ \\___|_|  |_|\\___|_| |_|\\___\\___|",
        "                                                                                             |_|                                    "
    };

    ITEM *items[5];
    MENU *menu;

    const char *choices[] = {
        "New Game",
        "Load Game",
        "Options",
        "Exit"
    };

    for (int i = 0; i < 4; i++) {
        items[i] = new_item(choices[i], "");
    }

    items[4] = NULL;

    menu = new_menu(items);

    int max_y, max_x;
    getmaxyx(stdscr, max_y, max_x);

    // Dimension de la fenêtre 
    int win_height = max_y < 22 ? max_y : 22;
    int win_width = max_x < 136 ? max_x : 136;
    int start_y = (max_y - win_height) / 2;
    int start_x = (max_x - win_width) / 2;

    WINDOW *menu_win = newwin(win_height, win_width, start_y, start_x);
    keypad(menu_win, TRUE);

    set_menu_win(menu, menu_win);
    set_menu_sub(menu, derwin(menu_win, 6, 20, 15, (win_width - 20) / 2));
    set_menu_mark(menu, " > ");

    box(menu_win, 0, 0);

    for (int i = 0; i < 5; i++) {
        if ((int)strlen(title[i]) > win_width - 2) break; // Terminal trop étroit
        mvwprintw(menu_win, i + 2, (win_width - strlen(title[i])) / 2, "%s", title[i]);
    }
    
    for (int i = 0; i < 6; i++) {
        if ((int)strlen(subtitle[i]) > win_width - 2) break;
        mvwprintw(menu_win, i + 8, (win_width - strlen(subtitle[i])) / 2, "%s", subtitle[i]);
    }

    clear();
    refresh();

    post_menu(menu);
    wrefresh(menu_win);

    int c;
    MenuChoice choice = Exit;

    while ((c = wgetch(menu_win)) != ERR) {

        switch (c) {

        case KEY_DOWN:
            menu_driver(menu, REQ_DOWN_ITEM);
            break;

        case KEY_UP:
            menu_driver(menu, REQ_UP_ITEM);
            break;

        case 10: // Touche Entrée
        case KEY_ENTER: {

            ITEM *cur = current_item(menu);
            const char *selected = item_name(cur);

            if (strcmp(selected, "New Game") == 0) {
                choice = NewGame;

            } else if (strcmp(selected, "Load Game") == 0) {
                choice = LoadGame;

            } else if (strcmp(selected, "Options") == 0) {
                choice = Options;

            } else if (strcmp(selected, "Exit") == 0) {
                choice = Exit;
            }

            unpost_menu(menu);
            free_menu(menu);

            for (int i = 0; i < 4; i++) {
                free_item(items[i]);
            }
            
            delwin(menu_win);
            return choice;
        }
        }

        wrefresh(menu_win);
    }

    delwin(menu_win);
    return Exit;
}
