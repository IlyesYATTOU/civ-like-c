<<<<<<< HEAD
CC = clang

CFLAGS = -Wall -Wextra -Werror -std=c99 -fsanitize=address -I./src
LDFLAGS = -fsanitize=address -lncursesw

SRC = src/main.c \
      src/game/game.c \
      src/game/map.c \
      src/game/deplacement.c \
      src/game/client/render/layout.c \
	src/game/client/render/terrain.c \
	src/game/client/render/hex.c \
	src/game/client/render/map.c \
	src/game/client/render/ui.c \
      src/game/client/input.c \
      src/game/client/ncurses_init.c \
      src/game/client/render/camera.c


GAME_SRC = src/game/game.c \
           src/game/map.c \
           src/game/deplacement.c

OBJ = $(SRC:.c=.o)
GAME_OBJ = $(GAME_SRC:.c=.o)

NAME = program
TEST_NAME = tests/test_runner

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

test: $(GAME_OBJ) tests/test_deplacement.c
	$(CC) $(CFLAGS) $(GAME_OBJ) tests/test_deplacement.c $(LDFLAGS) -o $(TEST_NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(GAME_OBJ)

fclean: clean
	rm -f $(NAME) $(TEST_NAME)

re: fclean all
      
=======
CC = clang

CFLAGS = -Wall -Wextra -Werror -std=c99 -fsanitize=address -I./src
LDFLAGS = -fsanitize=address -lncursesw

SRC = src/main.c \
      src/game/game.c \
      src/game/map.c \
      src/game/deplacement.c \
      src/game/technologies.c \
      src/game/client/render/layout.c \
	src/game/client/render/terrain.c \
	src/game/client/render/hex.c \
	src/game/client/render/map.c \
	src/game/client/render/ui.c \
      src/game/client/input.c \
      src/game/client/ncurses_init.c \
      src/game/client/render/camera.c\
      src/game/client/gamestate.c\
      src/game/client/render/deplacement.c

GAME_SRC = src/game/game.c \
           src/game/map.c \
           src/game/deplacement.c

OBJ = $(SRC:.c=.o)
GAME_OBJ = $(GAME_SRC:.c=.o)

NAME = program
TEST_NAME = tests/test_runner

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

test: $(GAME_OBJ) tests/test_deplacement.c
	$(CC) $(CFLAGS) $(GAME_OBJ) tests/test_deplacement.c $(LDFLAGS) -o $(TEST_NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ) $(GAME_OBJ)

fclean: clean
	rm -f $(NAME) $(TEST_NAME)

re: fclean all

>>>>>>> 0d960d184c38b0ffa31a4ff2ab54269464751081
.PHONY: all clean fclean re test