CC = gcc
CFLAGS = -Wall -Wextra -std=c11
TARGET = simulador_recarga
SRC = main.c

all:
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

run: all
	./$(TARGET)

clean:
	rm -f $(TARGET)
