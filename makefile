CC = clang

CFLAGS = -Wall -Wextra  -std=c99 -fsanitize=address -I./src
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

technologies.o: src/game/technologies.c
	$(CC) $(CFLAGS) -c src/game/technologies.c -o technologies.o
# Compilation des objets
%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

# Nettoyage objets
clean:
	rm -f $(OBJ) $(GAME_OBJ) *.o test_*

# Nettoyage complet
fclean: clean
	rm -f $(NAME) $(TEST_NAME)

# Rebuild
re: fclean all

.PHONY: all clean fclean re test