CC = gcc

# -MMD -MP : recompile un fichier quand un de ses en-têtes change
CFLAGS = -Wall -Wextra -Werror -std=c99 -D_POSIX_C_SOURCE=200809L -I./src -MMD -MP
NCURSES_LIBS = -lmenuw -lncursesw -ltinfo
SDL_LIBS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

GAME_SRC = \
	src/game/game.c \
	src/game/cities.c \
	src/game/unit.c \
	src/game/building.c \
	src/game/map.c \
	src/game/deplacement.c \
	src/game/technologies.c \
	src/game/barbares.c \
	src/game/initial_state.c \
	src/game/sauvegarde.c \
	src/ressources/list.c

CLI_SRC = \
	src/game/client/render/layout.c \
	src/game/client/render/terrain.c \
	src/game/client/render/hex.c \
	src/game/client/render/map.c \
	src/game/client/render/adminmode.c \
	src/game/client/render/ui.c \
	src/game/client/render/camera.c \
	src/game/client/render/deplacement.c \
	src/game/client/render/menudemarrage.c \
	src/game/client/input.c \
	src/game/client/ncurses_init.c \
	src/game/client/gamestate.c

SDL_SRC = \
	src/game/sdl/render_map.c \
	src/game/sdl/initSDL.c \
	src/game/sdl/camera.c \
	src/game/sdl/input.c \
	src/game/sdl/ui.c \
	src/game/sdl/main_menu.c \
	src/game/sdl/interface_map.c \
	src/game/sdl/arbre_tech.c \
	src/game/sdl/main.c \
	src/game/sdl/conditions_fin.c

GAME_OBJ = $(GAME_SRC:.c=.o)
CLI_OBJ = $(CLI_SRC:.c=.o)
SDL_OBJ = $(SDL_SRC:.c=.o)

NAME = civ
NAME_CLI = civ-cli

TESTS = test_lists test_technologies test_cities test_unit test_deplacement test_map test_barbares test_sauvegarde

GAME_ARGS = --width 50 --height 30 --barbarians 2 --turns 100

all: $(NAME)

# Version complète : terminal et SDL
$(NAME): src/main.o src/launch.o $(GAME_OBJ) $(CLI_OBJ) $(SDL_OBJ)
	$(CC) $^ $(NCURSES_LIBS) $(SDL_LIBS) -lm -o $@

# Version terminal seule : ne demande pas SDL
$(NAME_CLI): src/main_cli.o src/launch.o $(GAME_OBJ) $(CLI_OBJ)
	$(CC) $^ $(NCURSES_LIBS) -lm -o $@

src/main_cli.o: src/main.c
	$(CC) $(CFLAGS) -DSANS_SDL -c $< -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# -------------------- LANCEMENT --------------------

cli: $(NAME_CLI)
	./$(NAME_CLI) --mode cli $(GAME_ARGS)

sdl: $(NAME)
	./$(NAME) --mode sdl $(GAME_ARGS)

# -------------------- TESTS --------------------

test: req $(TESTS)

tests/%.o: tests/%.c
	$(CC) $(CFLAGS) -DSNOW_ENABLED -c $< -o $@

# Chaque test est compilé puis exécuté
$(TESTS): %: tests/%.o $(GAME_OBJ)
	$(CC) $^ -lm -o $@
	./$@

# -------------------- UTILITAIRES --------------------

SNOW_HEADER = src/ressources/snow.h

req:
	@test -f $(SNOW_HEADER) || (echo "Erreur: $(SNOW_HEADER) introuvable"; exit 1)
	@echo "Snow local detecte: $(SNOW_HEADER)"

clean:
	find src tests \( -name '*.o' -o -name '*.d' \) -delete
	rm -f $(TESTS) test_save.csv

fclean: clean
	rm -f $(NAME) $(NAME_CLI)

re: fclean all

reset:
	rm -f save.csv savegame.sav

-include $(shell find src tests -name '*.d')

.PHONY: all cli sdl test $(TESTS) req clean fclean re reset
