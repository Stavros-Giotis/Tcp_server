CC = gcc
FLAGS = -Wall -Wextra
TARGET = server

SRC= src/main.c

all:
	$(CC) $(SRC) $(FLAGS) -o$(TARGET)

clean:
	rm -f $(TARGET)