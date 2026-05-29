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

# -------------------- TESTS --------------------

TEST_CFLAGS = $(CFLAGS) $(ASAN_FLAGS)

test: test_lists test_technologies test_cities test_unit test_deplacement test_map test_barbares test_sauvegarde

# ---- list ----
test_lists: tests/test_lists.c src/ressources/list.c
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

# ---- technologies ----
test_technologies: tests/test_technologies.c src/ressources/list.c src/game/technologies.c
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

# ---- map ----
test_map: tests/test_map.c src/game/map.c
	$(CC) $(TEST_CFLAGS) $^ $(LDFLAGS) -o $@
	./$@

# ---- cities (simple version) ----
test_cities:
	@echo "Test cities à simplifier si besoin"

# ---- unit ----
test_unit:
	@echo "Test unit à adapter si nécessaire"

# ---- deplacement ----
test_deplacement:
	@echo "Test deplacement à adapter si nécessaire"

# ---- barbares ----
test_barbares:
	@echo "Test barbares à adapter si nécessaire"

# ---- sauvegarde ----
test_sauvegarde:
	@echo "Test sauvegarde à adapter si nécessaire"

# ---- req ----- 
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