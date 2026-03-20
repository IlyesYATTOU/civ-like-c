CC = clang

CFLAGS = -Wall -Wextra -Werror -std=c99 -fsanitize=address -I./src
LDFLAGS = -fsanitize=address

SRC = src/main.c \
      src/game/game.c \
      src/game/map.c \
      src/game/deplacement.c

GAME_SRC = src/game/game.c \
           src/game/map.c \
           src/game/deplacement.c

OBJ = $(SRC:.c=.o)
GAME_OBJ = $(GAME_SRC:.c=.o)

NAME = program
TEST_NAME = tests/test_runner

# Règle principale
all: $(NAME)

# Compilation du programme
$(NAME): $(OBJ)
	$(CC) $(OBJ) $(LDFLAGS) -o $(NAME)

# Compilation des tests
test: $(GAME_OBJ) tests/test_deplacement.c
	$(CC) $(CFLAGS) $(GAME_OBJ) tests/test_deplacement.c $(LDFLAGS) -o $(TEST_NAME)

# Compilation des objets
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage objets
clean:
	rm -f $(OBJ) $(GAME_OBJ)

# Nettoyage complet
fclean: clean
	rm -f $(NAME) $(TEST_NAME)

# Rebuild
re: fclean all

.PHONY: all clean fclean re test