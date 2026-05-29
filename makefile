CC = cc

NAME = program
TEST_NAME = tests/test_runner

# -------------------- FLAGS --------------------

CFLAGS = -Wall -Wextra -Werror -std=c99 -I./src
ASAN_FLAGS = -fsanitize=address -g

LDFLAGS = -lmenuw -lncursesw -ltinfo -lm
SDL_FLAGS = -lSDL2 -lSDL2_image -lSDL2_ttf -lSDL2_mixer

TEST_CFLAGS = -Wall -Wextra -Werror -std=c99 \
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

test: test_lists test_technologies test_map test_cities test_unit test_deplacement test_barbares test_sauvegarde

# ---- LIST ----
test_lists:
	$(CC) $(TEST_CFLAGS) tests/test_lists.c src/ressources/list.c $(LDFLAGS) -o test_lists
	./test_lists

# ---- TECHNOLOGIES ----
test_technologies:
	$(CC) $(TEST_CFLAGS) tests/test_technologies.c src/ressources/list.c src/game/technologies.c $(LDFLAGS) -o test_technologies
	./test_technologies

# ---- MAP ----
test_map:
	$(CC) $(TEST_CFLAGS) tests/test_map.c src/game/map.c $(LDFLAGS) -o test_map
	./test_map

# ---- CITIES ----
test_cities:
	$(CC) $(TEST_CFLAGS) tests/test_cities.c \
src/ressources/list.c \
src/game/game.c \
src/game/technologies.c \
src/game/cities.c \
src/game/map.c \
src/game/deplacement.c \
src/game/unit.c \
src/game/barbares.c \
src/game/sauvegarde.c \
$(LDFLAGS) -o test_cities
	./test_cities

# ---- UNIT ----
test_unit:
	$(CC) $(TEST_CFLAGS) tests/test_unit.c \
src/ressources/list.c \
src/game/game.c \
src/game/technologies.c \
src/game/cities.c \
src/game/map.c \
src/game/deplacement.c \
src/game/unit.c \
src/game/barbares.c \
$(LDFLAGS) -o test_unit
	./test_unit

# ---- DEPLACEMENT ----
test_deplacement:
	$(CC) $(TEST_CFLAGS) tests/test_deplacement.c \
src/ressources/list.c \
src/game/game.c \
src/game/technologies.c \
src/game/cities.c \
src/game/map.c \
src/game/deplacement.c \
src/game/unit.c \
src/game/barbares.c \
$(LDFLAGS) -o test_deplacement
	./test_deplacement

# ---- BARBARES ----
test_barbares:
	$(CC) $(TEST_CFLAGS) tests/test_barbares.c \
src/ressources/list.c \
src/game/game.c \
src/game/technologies.c \
src/game/cities.c \
src/game/map.c \
src/game/deplacement.c \
src/game/unit.c \
src/game/barbares.c \
$(LDFLAGS) -o test_barbares
	./test_barbares

# ---- SAUVEGARDE ----
test_sauvegarde:
	$(CC) $(TEST_CFLAGS) tests/test_sauvegarde.c \
src/ressources/list.c \
src/game/game.c \
src/game/technologies.c \
src/game/cities.c \
src/game/map.c \
src/game/deplacement.c \
src/game/unit.c \
src/game/barbares.c \
src/game/sauvegarde.c \
$(LDFLAGS) -o test_sauvegarde
	./test_sauvegarde

# -------------------- REQ --------------------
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