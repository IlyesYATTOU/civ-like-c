CC = gcc


CFLAGS = -Wall -Wextra -Werror -std=c99 -D_POSIX_C_SOURCE=200809L -I./src
LDFLAGS = -lmenuw -lncursesw -ltinfo -lm 
SDL_FLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer
TEST_CFLAGS = $(CFLAGS)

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

MAIN_SRC = src/main.c
LAUNCH_SRC = src/launch.c

GAME_OBJ = $(GAME_SRC:.c=.o)
OBJ = $(GAME_OBJ) \
      $(CLI_SRC:.c=.o) \
      $(SDL_SRC:.c=.o) \
      $(MAIN_SRC:.c=.o) \
      $(LAUNCH_SRC:.c=.o)

NAME = civ

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) $(SDL_FLAGS) -o $(NAME)

# -------------------- RUN MODES --------------------

cli: $(NAME)
	./$(NAME) --mode cli --width 50 --height 30 --barbarians 2 --turns 100

sdl: $(NAME)
	./$(NAME) --mode sdl --width 50 --height 30 --barbarians 2 --turns 100

# -------------------- TESTS --------------------

test: req test_lists test_technologies test_cities test_unit test_deplacement test_map test_barbares test_sauvegarde

tests/test_lists.o: tests/test_lists.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_lists.c -o tests/test_lists.o

test_lists: tests/test_lists.o src/ressources/list.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

tests/test_technologies.o: tests/test_technologies.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_technologies.c -o tests/test_technologies.o

test_technologies: tests/test_technologies.o src/ressources/list.o src/game/technologies.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

tests/test_cities.o: tests/test_cities.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_cities.c -o tests/test_cities.o

test_cities: tests/test_cities.o src/ressources/list.o src/game/game.o src/game/technologies.o src/game/cities.o src/game/map.o src/game/deplacement.o src/game/unit.o src/game/barbares.o src/game/sauvegarde.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

tests/test_unit.o: tests/test_unit.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_unit.c -o tests/test_unit.o

test_unit: tests/test_unit.o src/ressources/list.o src/game/game.o src/game/technologies.o src/game/cities.o src/game/map.o src/game/deplacement.o src/game/unit.o src/game/barbares.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

tests/test_deplacement.o: tests/test_deplacement.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_deplacement.c -o tests/test_deplacement.o

test_deplacement: tests/test_deplacement.o src/ressources/list.o src/game/game.o src/game/technologies.o src/game/cities.o src/game/map.o src/game/deplacement.o src/game/unit.o src/game/barbares.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

tests/test_sauvegarde.o: tests/test_sauvegarde.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_sauvegarde.c -o tests/test_sauvegarde.o

test_sauvegarde: tests/test_sauvegarde.o src/ressources/list.o src/game/game.o src/game/technologies.o src/game/cities.o src/game/map.o src/game/deplacement.o src/game/unit.o src/game/barbares.o src/game/sauvegarde.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

tests/test_map.o: tests/test_map.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_map.c -o tests/test_map.o

test_map: tests/test_map.o src/game/map.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

tests/test_barbares.o: tests/test_barbares.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_barbares.c -o tests/test_barbares.o

test_barbares: tests/test_barbares.o src/ressources/list.o src/game/game.o src/game/technologies.o src/game/cities.o src/game/map.o src/game/deplacement.o src/game/unit.o src/game/barbares.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

# -------------------- UTILITAIRES --------------------

SNOW_HEADER = src/ressources/snow.h

req:
	@echo "Verification de Snow local..."
	@test -f $(SNOW_HEADER) || (echo "Erreur: $(SNOW_HEADER) introuvable"; exit 1)
	@echo "Snow local detecte: $(SNOW_HEADER)"

# Compilation générique des objets
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) src/game/sdl/*.o tests/*.o *.o test_*

fclean: clean
	rm -f $(NAME) test_lists test_technologies test_cities test_unit test_deplacement test_sauvegarde test_map test_barbares

re: fclean all

reset:
	rm -f save.csv

.PHONY: all clean fclean re test req run_cli run_sdl