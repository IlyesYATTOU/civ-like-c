CC = gcc
CFLAGS = -Wall -Wextra -Werror -fsanitize=address -I./src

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

# Règle par défaut : compiler le programme principal
all: $(NAME)

# Compilation du programme principal
$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME)

# Compilation des tests
test: $(GAME_OBJ) tests/test_deplacement.c
	$(CC) $(CFLAGS) $(GAME_OBJ) tests/test_deplacement.c -o $(TEST_NAME)

# Compilation des .o
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage des .o
clean:
	rm -f $(OBJ)

# Nettoyage complet
fclean: clean
	rm -f $(NAME) $(TEST_NAME)

# Rebuild complet
re: fclean all

.PHONY: all clean fclean re test