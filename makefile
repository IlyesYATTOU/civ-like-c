CC = cc

NAME = program
TEST_NAME = tests/test_runner

# -------------------- FLAGS --------------------

CFLAGS = -Wall -Wextra -Werror -std=c99 -I./src
ASAN_FLAGS = -fsanitize=address -g

LDFLAGS = -lmenuw -lncursesw -ltinfo -lm
SDL_FLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

TEST_CFLAGS = $(CFLAGS) \
-I./src -I./src/ressources \
-D_DEFAULT_SOURCE -D_POSIX_C_SOURCE=200809L \
-fsanitize=address -g

# -------------------- SOURCES --------------------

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
      src/game/client/render/camera.c \
      src/game/client/gamestate.c \
      src/game/client/render/deplacement.c \
      src/game/client/render/menudemarrage.c \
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

# -------------------- BUILD --------------------

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# -------------------- RUN --------------------

cli: $(NAME)
	./$(NAME) --mode cli --width 50 --height 30 --barbarians 2 --turns 100

sdl: $(NAME)
	./$(NAME) --mode sdl --width 50 --height 30 --barbarians 2 --turns 100

# -------------------- TESTS --------------------

test: test_lists test_technologies test_cities test_unit test_deplacement test_map test_barbares test_sauvegarde

# -------------------- LIST --------------------

list.o:
	$(CC) $(TEST_CFLAGS) -c src/ressources/list.c -o list.o

test_lists.o:
	$(CC) $(TEST_CFLAGS) -c tests/test_lists.c -o test_lists.o

test_lists: test_lists.o list.o
	$(CC) $(TEST_CFLAGS) test_lists.o list.o $(LDFLAGS) -o test_lists
	./test_lists

# -------------------- TECHNOLOGIES --------------------

technologies.o:
	$(CC) $(TEST_CFLAGS) -c src/game/technologies.c -o technologies.o

test_technologies.o:
	$(CC) $(TEST_CFLAGS) -c tests/test_technologies.c -o test_technologies.o

test_technologies: test_technologies.o list.o technologies.o
	$(CC) $(TEST_CFLAGS) test_technologies.o list.o technologies.o $(LDFLAGS) -o test_technologies
	./test_technologies

# -------------------- MAP --------------------

map.o:
	$(CC) $(TEST_CFLAGS) -c src/game/map.c -o map.o

test_map.o:
	$(CC) $(TEST_CFLAGS) -c tests/test_map.c -o test_map.o

test_map: test_map.o map.o
	$(CC) $(TEST_CFLAGS) test_map.o map.o $(LDFLAGS) -o test_map
	./test_map

# -------------------- CITIES --------------------

game.o:
	$(CC) $(TEST_CFLAGS) -c src/game/game.c -o game.o

cities.o:
	$(CC) $(TEST_CFLAGS) -c src/game/cities.c -o cities.o

unit.o:
	$(CC) $(TEST_CFLAGS) -c src/game/unit.c -o unit.o

barbares.o:
	$(CC) $(TEST_CFLAGS) -c src/game/barbares.c -o barbares.o

deplacement.o:
	$(CC) $(TEST_CFLAGS) -c src/game/deplacement.c -o deplacement.o

sauvegarde.o:
	$(CC) $(TEST_CFLAGS) -c src/game/sauvegarde.c -o sauvegarde.o

test_cities.o:
	$(CC) $(TEST_CFLAGS) -c tests/test_cities.c -o test_cities.o

test_cities: test_cities.o list.o game.o technologies.o cities.o map.o deplacement.o unit.o barbares.o sauvegarde.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o test_cities
	./test_cities

# -------------------- UNIT --------------------

test_unit.o:
	$(CC) $(TEST_CFLAGS) -c tests/test_unit.c -o test_unit.o

test_unit: test_unit.o list.o game.o technologies.o cities.o map.o deplacement.o unit.o barbares.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o test_unit
	./test_unit

# -------------------- DEPLACEMENT --------------------

test_deplacement.o:
	$(CC) $(TEST_CFLAGS) -c tests/test_deplacement.c -o test_deplacement.o

test_deplacement: test_deplacement.o list.o game.o technologies.o cities.o map.o deplacement.o unit.o barbares.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o test_deplacement
	./test_deplacement

# -------------------- BARBARES --------------------

test_barbares.o:
	$(CC) $(TEST_CFLAGS) -c tests/test_barbares.c -o test_barbares.o

test_barbares: test_barbares.o list.o game.o technologies.o cities.o map.o deplacement.o unit.o barbares.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o test_barbares
	./test_barbares

# -------------------- SAUVEGARDE --------------------

test_sauvegarde.o:
	$(CC) $(TEST_CFLAGS) -c tests/test_sauvegarde.c -o test_sauvegarde.o

test_sauvegarde: test_sauvegarde.o list.o game.o technologies.o cities.o map.o deplacement.o unit.o barbares.o sauvegarde.o
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o test_sauvegarde
	./test_sauvegarde

req:
	@echo "Verification de Snow local..."
	@test -f $(SNOW_HEADER) || (echo "Erreur: $(SNOW_HEADER) introuvable"; exit 1)
	@echo "Snow local detecte: $(SNOW_HEADER)"

# -------------------- SDL --------------------

sdl: $(GAME_OBJ)
	$(CC) $(CFLAGS) src/game/sdl/*.c $(GAME_OBJ) $(LDFLAGS) $(SDL_FLAGS) -o $(TEST_NAME)

# -------------------- CLEAN --------------------

clean:
	rm -f $(OBJ) $(GAME_OBJ)
	rm -f src/game/sdl/*.o *.o test_*

fclean: clean
	rm -f $(NAME) $(TEST_NAME)

re: fclean all

reset:
	rm -f save.csv

# -------------------- PHONY --------------------

.PHONY: all clean fclean re test cli sdl reset