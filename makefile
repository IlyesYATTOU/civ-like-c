CC = clang
CFLAGS = -Wall -Wextra -I./src/game

SRCS = src/main.c src/game/game.c

TARGET = civ

all: $(TARGET)

$(TARGET): $(SRCS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRCS)


cli: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) *.o
