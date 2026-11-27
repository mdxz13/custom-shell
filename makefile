CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g -Iinclude
ASAN = -fsanitize=address,undefined

SRC = src/main.c src/arena.c src/parser.c src/builtins.c  src/run_external.c
TARGET = customshell

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

debug:
	$(CC) $(CFLAGS) $(ASAN) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)