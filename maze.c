#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

const bool debug_mode = 1;

typedef enum {
    WALL,
    SPACE,
} Tiles;

typedef struct {
    int size;
    int** walls;
} Maze;

typedef struct {
    int row;
    int col;
} Coords;

Coords* index_to_coords(int ix, int n) {
    Coords* coords = (Coords*) malloc(sizeof(Coords));

    coords->row = (int) (ix / n);
    coords->col = ix % n;

    return coords;
}

Maze* generate_random_maze(int n) {
    Maze* maze = (Maze*) malloc(sizeof(Maze));
    maze->size = n;
    int* walls = calloc(n * n, sizeof(int));
    maze->walls = &walls;
    
    // Start generating path from 0, 0 (top left)
    return maze;

}

void display_maze(Maze* maze) {
    int size = maze->size;
    int pos = 0;
    for (int i = 0; i < size * size; i++) {
        Coords* coords = index_to_coords(i, size);

        if (debug_mode) {
            printf("i: %d, Row: %d, Col: %d\n", i, coords->row, coords->col);
        }

        for
    }
}


int main(int argc, char* argv[]) {
    char* endptr;
    int size = (int) strtol(argv[1], &endptr, 10);

    if (debug_mode) {
        printf("Generating Maze of Size: %d\n\n", size);
    }

    Maze* maze = generate_random_maze(size);
    display_maze(maze);

    free(*(maze->walls));
    free(maze);
    return 0;
}
