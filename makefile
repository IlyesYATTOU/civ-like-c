CC = cc

CFLAGS = -Wall -Wextra -Werror -std=c99 -I./src
TEST_CFLAGS = $(CFLAGS) -I./src/ressources -D_DEFAULT_SOURCE -D_POSIX_C_SOURCE=200809L $(ASAN_FLAGS)
LDFLAGS = -lmenuw -lncursesw -ltinfo -lm
ASAN_FLAGS = -fsanitize=address -g


SRC = src/main.c \
      src/game/game.c \
	src/game/cities.c \
	src/game/unit.c \
	src/game/building.c \
      src/game/map.c \
      src/game/deplacement.c \
      src/game/technologies.c \
      src/game/barbares.c \
	src/ressources/list.c \
      src/game/client/render/layout.c \
	src/game/client/render/terrain.c \
	src/game/client/render/hex.c \
	src/game/client/render/map.c \
	src/game/client/render/adminmode.c \
	src/game/client/render/ui.c \
      src/game/client/input.c \
      src/game/client/ncurses_init.c \
      src/game/client/render/camera.c\
      src/game/client/gamestate.c\
      src/game/client/render/deplacement.c\
	  src/game/client/render/menudemarrage.c\
	  src/game/sauvegarde.c

GAME_SRC = src/game/game.c \
           src/game/cities.c \
           src/game/unit.c \
           src/game/technologies.c \
           src/game/building.c \
           src/game/barbares.c \
           src/ressources/list.c \
           src/game/map.c \
           src/game/deplacement.c

OBJ = $(SRC:.c=.o)
GAME_OBJ = $(GAME_SRC:.c=.o)

NAME = program
TEST_NAME = tests/test_runner

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

# Compilation des tests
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

sdl : src/game/sdl/main.o src/game/sdl/render_map.o src/game/sdl/initSDL.o src/game/sdl/camera.o src/game/sdl/input.o src/game/sdl/ui.o src/game/sdl/main_menu.o src/game/sdl/interface_map.o src/game/sdl/arbre_tech.o src/game/sauvegarde.o src/game/sdl/conditions_fin.o $(GAME_OBJ)
	$(CC) $(CFLAGS) src/game/sdl/main.o src/game/sdl/camera.o src/game/sdl/input.o src/game/sdl/render_map.o src/game/sdl/initSDL.o src/game/sdl/ui.o src/game/sdl/main_menu.o src/game/sdl/interface_map.o src/game/sdl/arbre_tech.o src/game/sauvegarde.o src/game/sdl/conditions_fin.o $(GAME_OBJ) $(LDFLAGS) -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer -o $(TEST_NAME)

unit.o: src/game/unit.c
	$(CC) $(CFLAGS) -c src/game/unit.c -o unit.o

game.o: src/game/game.c
	$(CC) $(CFLAGS) -c src/game/game.c -o game.o

cities.o: src/game/cities.c
	$(CC) $(CFLAGS) -c src/game/cities.c -o cities.o

map.o: src/game/map.c
	$(CC) $(CFLAGS) -c src/game/map.c -o map.o

technologies.o: src/game/technologies.c
	$(CC) $(CFLAGS) -c src/game/technologies.c -o technologies.o

SNOW_HEADER = src/ressources/snow.h

req:
	@echo "Verification de Snow local..."
	@test -f $(SNOW_HEADER) || (echo "Erreur: $(SNOW_HEADER) introuvable"; exit 1)
	@echo "Snow local detecte: $(SNOW_HEADER)"

# Compilation des objets
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(GAME_OBJ) src/game/sdl/*.o *.o test_*

fclean: clean
	rm -f $(NAME) $(TEST_NAME)

re: fclean all

reset:
	rm -f save.csv

.PHONY: all clean fclean re test req