CC = cc

NAME = civ

REQ_PACKAGES = build-essential pkg-config libncursesw5-dev libsdl2-dev libsdl2-image-dev libsdl2-ttf-dev libsdl2-mixer-dev

CFLAGS = -Wall -Wextra -Werror -std=c99 -I./src
ASAN_FLAGS = -fsanitize=address -g

TEST_CFLAGS = $(CFLAGS) \
			  -I./src/ressources \
			  -D_DEFAULT_SOURCE \
			  -D_POSIX_C_SOURCE=200809L \
			  $(ASAN_FLAGS)

LDFLAGS = -lmenuw -lncursesw -ltinfo -lm
SDL_FLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

# =========================
# SOURCES COMMUNES
# =========================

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

# =========================
# SOURCES CLIENT NCURSES
# =========================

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

# =========================
# SOURCES SDL
# =========================

SDL_SRC = \
src/game/sdl/render_map.c \
src/game/sdl/initSDL.c \
src/game/sdl/camera.c \
src/game/sdl/input.c \
src/game/sdl/ui.c \
src/game/sdl/main_menu.c \
src/game/sdl/interface_map.c \
src/game/sdl/arbre_tech.c \
src/game/sdl/main.c

# =========================
# MAIN UNIQUE
# =========================

MAIN_SRC = src/main.c
LAUNCH_SRC = src/launch.c

# =========================
# OBJETS
# =========================

OBJ = $(GAME_SRC:.c=.o) \
	  $(CLI_SRC:.c=.o) \
	  $(SDL_SRC:.c=.o) \
	  $(MAIN_SRC:.c=.o) \
	  $(LAUNCH_SRC:.c=.o)

# =========================
# BUILD PRINCIPAL
# =========================

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) $(SDL_FLAGS) -o $(NAME)

cli: $(NAME)
	./$(NAME) --mode cli --width 30 --height 50 --barbarians 2 --turns 100

sdl: $(NAME)
	./$(NAME) --mode sdl --width 30 --height 50 --barbarians 2 --turns 100

# =========================
# REGLE GENERIQUE
# =========================

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# =========================
# TESTS
# =========================

SNOW_HEADER = src/ressources/snow.h

req:
	@echo "Verification de Snow local..."
	@test -f $(SNOW_HEADER) || (echo "Erreur: $(SNOW_HEADER) introuvable"; exit 1)
	@echo "Snow local detecte: $(SNOW_HEADER)"

test: \
	req \
	test_lists \
	test_technologies \
	test_cities \
	test_unit \
	test_deplacement \
	test_map \
	test_barbares \
	test_sauvegarde

# =========================
# OBJETS TESTS
# =========================

list.o: src/ressources/list.c
	$(CC) $(CFLAGS) -c src/ressources/list.c -o list.o

game.o: src/game/game.c
	$(CC) $(CFLAGS) -c src/game/game.c -o game.o

cities.o: src/game/cities.c
	$(CC) $(CFLAGS) -c src/game/cities.c -o cities.o

unit.o: src/game/unit.c
	$(CC) $(CFLAGS) -c src/game/unit.c -o unit.o

map.o: src/game/map.c
	$(CC) $(CFLAGS) -c src/game/map.c -o map.o

technologies.o: src/game/technologies.c
	$(CC) $(CFLAGS) -c src/game/technologies.c -o technologies.o

# =========================
# TEST LISTS
# =========================

test_lists.o: tests/test_lists.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_lists.c -o test_lists.o

test_lists: test_lists.o list.o
	$(CC) $(TEST_CFLAGS) test_lists.o list.o $(LDFLAGS) -o test_lists
	./test_lists

# =========================
# TEST TECHNOLOGIES
# =========================

test_technologies.o: tests/test_technologies.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_technologies.c -o test_technologies.o

test_technologies: test_technologies.o list.o technologies.o
	$(CC) $(TEST_CFLAGS) test_technologies.o list.o technologies.o $(LDFLAGS) -o test_technologies
	./test_technologies

# =========================
# TEST CITIES
# =========================

test_cities.o: tests/test_cities.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_cities.c -o test_cities.o

test_cities: \
	test_cities.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o \
	src/game/sauvegarde.o

	$(CC) $(TEST_CFLAGS) \
	test_cities.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o \
	src/game/sauvegarde.o \
	$(LDFLAGS) \
	-o test_cities

	./test_cities

# =========================
# TEST UNIT
# =========================

test_unit.o: tests/test_unit.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_unit.c -o test_unit.o

test_unit: \
	test_unit.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o

	$(CC) $(TEST_CFLAGS) \
	test_unit.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o \
	$(LDFLAGS) \
	-o test_unit

	./test_unit

# =========================
# TEST DEPLACEMENT
# =========================

test_deplacement.o: tests/test_deplacement.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_deplacement.c -o test_deplacement.o

test_deplacement: \
	test_deplacement.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o

	$(CC) $(TEST_CFLAGS) \
	test_deplacement.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o \
	$(LDFLAGS) \
	-o test_deplacement

	./test_deplacement

# =========================
# TEST MAP
# =========================

test_map.o: tests/test_map.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_map.c -o test_map.o

test_map: test_map.o map.o
	$(CC) $(TEST_CFLAGS) test_map.o map.o $(LDFLAGS) -o test_map
	./test_map

# =========================
# TEST BARBARES
# =========================

test_barbares.o: tests/test_barbares.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_barbares.c -o test_barbares.o

test_barbares: \
	test_barbares.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o

	$(CC) $(TEST_CFLAGS) \
	test_barbares.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o \
	$(LDFLAGS) \
	-o test_barbares

	./test_barbares

# =========================
# TEST SAUVEGARDE
# =========================

test_sauvegarde.o: tests/test_sauvegarde.c
	$(CC) $(TEST_CFLAGS) -DSNOW_ENABLED -c tests/test_sauvegarde.c -o test_sauvegarde.o

test_sauvegarde: \
	test_sauvegarde.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o \
	src/game/sauvegarde.o

	$(CC) $(TEST_CFLAGS) \
	test_sauvegarde.o \
	list.o \
	game.o \
	technologies.o \
	cities.o \
	map.o \
	src/game/deplacement.o \
	unit.o \
	src/game/barbares.o \
	src/game/sauvegarde.o \
	$(LDFLAGS) \
	-o test_sauvegarde

	./test_sauvegarde

# =========================
# CLEAN
# =========================

clean:
	rm -f $(OBJ)
	rm -f src/game/**/*.o
	rm -f *.o
	rm -f test_*
	rm -f $(NAME)

fclean: clean

re: fclean all

reset:
	rm -f save.csv scores.csv score.csv config.ini config.json

.PHONY: \
all \
clean \
fclean \
re \
cli \
sdl \
test \
req \
reset
