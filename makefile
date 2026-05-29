CC = cc

NAME = civ

CFLAGS = -Wall -Wextra -Werror -std=c99 -I./src
ASAN_FLAGS = -fsanitize=address -g

LDFLAGS = -lmenuw -lncursesw -ltinfo -lm
SDL_FLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

# -------------------- SOURCES --------------------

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

# -------------------- OBJECTS --------------------

OBJ = $(GAME_SRC:.c=.o) \
      $(CLI_SRC:.c=.o) \
      $(SDL_SRC:.c=.o) \
      $(MAIN_SRC:.c=.o) \
      $(LAUNCH_SRC:.c=.o)

# -------------------- DEFAULT --------------------

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) $(SDL_FLAGS) -o $(NAME)

# -------------------- RUN MODES --------------------

cli: $(NAME)
	./$(NAME) --mode cli --width 50 --height 30 --barbarians 2 --turns 100

sdl: $(NAME)
	./$(NAME) --mode sdl --width 50 --height 30 --barbarians 2 --turns 100

# -------------------- COMPILATION --------------------

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

test: req test_lists test_technologies test_cities test_unit test_deplacement test_map test_barbares

list.o: src/ressources/list.c
	$(CC) $(CFLAGS) -c src/ressources/list.c -o list.o

test_lists.o: tests/test_lists.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_lists.c -o test_lists.o

test_lists: test_lists.o list.o
	$(CC) $(TEST_CFLAGS) test_lists.o list.o $(LDFLAGS) -o test_lists
	./test_lists

test_technologies.o: tests/test_technologies.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_technologies.c -o test_technologies.o

test_technologies: test_technologies.o list.o technologies.o
	$(CC) $(TEST_CFLAGS) test_technologies.o list.o technologies.o $(LDFLAGS) -o test_technologies
	./test_technologies

test_cities.o: tests/test_cities.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_cities.c -o test_cities.o


test_cities: test_cities.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o  src/game/sauvegarde.o
	$(CC) $(TEST_CFLAGS) test_cities.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o  src/game/sauvegarde.o $(LDFLAGS) -o test_cities
	./test_cities

test_unit.o: tests/test_unit.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_unit.c -o test_unit.o

test_unit: test_unit.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o  
	$(CC) $(TEST_CFLAGS) test_unit.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o   $(LDFLAGS) -o test_unit
	./test_unit

test_deplacement.o: tests/test_deplacement.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_deplacement.c -o test_deplacement.o

test_deplacement: test_deplacement.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o  
	$(CC) $(TEST_CFLAGS) test_deplacement.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o   $(LDFLAGS) -o test_deplacement
	./test_deplacement

test_sauvegarde.o: tests/test_sauvegarde.c
	$(CC) $(CFLAGS) -DSNOW_ENABLED -c tests/test_sauvegarde.c -o test_sauvegarde.o


test_sauvegarde: test_sauvegarde.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o src/game/sauvegarde.o 
	$(CC) $(CFLAGS) test_sauvegarde.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o src/game/sauvegarde.o  $(LDFLAGS) -o test_sauvegarde
	./test_sauvegarde
test_map.o: tests/test_map.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_map.c -o test_map.o

test_map: test_map.o map.o
	$(CC) $(TEST_CFLAGS) test_map.o map.o $(LDFLAGS) -o test_map
	./test_map

test_barbares.o: tests/test_barbares.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_barbares.c -o test_barbares.o

test_barbares: test_barbares.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o  
	$(CC) $(TEST_CFLAGS) test_barbares.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/barbares.o   $(LDFLAGS) -o test_barbares
	./test_barbares

req:
	@echo "Verification de Snow local..."
	@test -f $(SNOW_HEADER) || (echo "Erreur: $(SNOW_HEADER) introuvable"; exit 1)
	@echo "Snow local detecte: $(SNOW_HEADER)"


# -------------------- CLEAN --------------------

clean:
	rm -f $(OBJ)
	find src -name "*.o" -delete

fclean: clean
	rm -f $(NAME)
	rm -f test_*

re: fclean all

reset:
	rm -f save.csv scores.csv score.csv config.ini config.json

# -------------------- PHONY --------------------

.PHONY: all clean fclean re cli sdl test reset
re: fclean all

reset:
	rm -f save.csv

# -------------------- PHONY --------------------

.PHONY: all clean fclean re test cli sdl reset