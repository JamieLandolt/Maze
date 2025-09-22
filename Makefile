OUT = maze
TARGET = maze.c
CC = gcc
CFLAGS = -g -Wall -Wextra -pedantic -std=gnu99 -o $(OUT)

all: $(OUT)

$(OUT): $(TARGET)

clean: 
	rm $(OUT)
