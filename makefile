CC = cc

CFLAGS = -Wall -Wextra -Werror -std=c99 -I./src
LDFLAGS = -lmenuw -lncursesw -ltinfo -lm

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
test: $(GAME_OBJ) tests/test_barbares.c
	$(CC) $(CFLAGS) $(GAME_OBJ) tests/test_map.c $(LDFLAGS) -o $(TEST_NAME)

list.o: src/ressources/list.c
	$(CC) $(CFLAGS) -c src/ressources/list.c -o list.o

test_lists.o: tests/test_lists.c
	$(CC) $(CFLAGS) -DSNOW_ENABLED -c tests/test_lists.c -o test_lists.o

test_lists: test_lists.o list.o
	$(CC) $(CFLAGS) test_lists.o list.o $(LDFLAGS) -o test_lists
	./test_lists

test_technologies.o: tests/test_technologies.c
	$(CC) $(CFLAGS) -DSNOW_ENABLED -c tests/test_technologies.c -o test_technologies.o

test_technologies: test_technologies.o list.o technologies.o
	$(CC) $(CFLAGS) test_technologies.o list.o technologies.o $(LDFLAGS) -o test_technologies
	./test_technologies

test_cities.o: tests/test_cities.c
	$(CC) $(CFLAGS) -DSNOW_ENABLED -c tests/test_cities.c -o test_cities.o


test_cities: test_cities.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o
	$(CC) $(CFLAGS) test_cities.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o $(LDFLAGS) -o test_cities
	./test_cities

test_unit.o: tests/test_unit.c
	$(CC) $(CFLAGS) -DSNOW_ENABLED -c tests/test_unit.c -o test_unit.o

test_unit: test_unit.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o
	$(CC) $(CFLAGS) test_unit.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o $(LDFLAGS) -o test_unit
	./test_unit

test_deplacement.o: tests/test_deplacement.c
	$(CC) $(CFLAGS) -DSNOW_ENABLED -c tests/test_deplacement.c -o test_deplacement.o

test_deplacement: test_deplacement.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o
	$(CC) $(CFLAGS) test_deplacement.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o $(LDFLAGS) -o test_deplacement
	./test_deplacement

test_sauvegarde.o: tests/test_sauvegarde.c
	$(CC) $(CFLAGS) -DSNOW_ENABLED -c tests/test_sauvegarde.c -o test_sauvegarde.o

test_sauvegarde: test_sauvegarde.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/sauvegarde.o
	$(CC) $(CFLAGS) test_sauvegarde.o list.o game.o technologies.o cities.o map.o src/game/deplacement.o unit.o src/game/sauvegarde.o $(LDFLAGS) -o test_sauvegarde
	./test_sauvegarde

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

INSTALL_DIR = /usr/local/include/snow
LINK_DIR = /usr/local/include
URL_SNOW = https://raw.githubusercontent.com/mortie/snow/master/snow/snow.h

req:
	@echo "Installation de Snow dans $(INSTALL_DIR)..."
	sudo mkdir -p $(INSTALL_DIR)
	sudo wget $(URL_SNOW) -O $(INSTALL_DIR)/snow.h
	sudo ln -sf $(INSTALL_DIR)/snow.h $(LINK_DIR)/snow.h
	@echo "Snow a été installé avec succès !"

# --- Cible de désinstallation ---
uninstall:
	@echo "Suppression de Snow..."
	sudo rm -rf $(INSTALL_DIR)
	sudo rm -f $(LINK_DIR)/snow.h
	@echo "Snow a été supprimé."


# Compilation des objets
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(GAME_OBJ) *.o test_*

fclean: clean
	rm -f $(NAME) $(TEST_NAME)

re: fclean all

.PHONY: all clean fclean re test