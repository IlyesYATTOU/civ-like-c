CC = gcc
CFLAGS = -Wall -Wextra -Werror -I./src

SRC = src/main.c \
      src/game/game.c \
      src/game/map.c

OBJ = $(SRC:.c=.o)

NAME = program

all: $(NAME)

$(NAME): $(OBJ)
	$(CC) $(OBJ) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJ)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re