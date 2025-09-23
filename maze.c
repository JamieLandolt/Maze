#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include "array.h" // My array

const bool debug_mode = false;

typedef enum {
    WALL,
    SPACE,
} Tiles;

typedef struct {
    int size;
    int* walls;
} Maze;

typedef struct {
    int row;
    int col;
} Coords;

Coords* index_to_coords(Maze* maze, int ix) {
    Coords* coords = (Coords*) malloc(sizeof(Coords));

    coords->row = (int) (ix / maze->size);
    coords->col = ix % maze->size;

    return coords;
}

int get_tile(Maze* maze, Coords* coords) {
    int index = coords->row * maze->size + coords->col;

    return maze->walls[index];
}

Maze* generate_random_maze(int n) {
    Maze* maze = (Maze*) malloc(sizeof(Maze));
    maze->size = n;
    maze->walls= calloc(n * n, sizeof(int));
    
    // TODO: Start generating path from 0, 0 (top left)
    return maze;

}

bool is_coords(Coords* coords, int row, int col) {
    return coords->row == row && coords->col == col;
}

char handle_sides(Maze* maze, Coords* coords, bool* isSide) {
    int size = maze->size;
    *isSide = true;

    // TL/BR
    if (is_coords(coords, 0, 0) || is_coords(coords, size - 1, size - 1)) {
        return '|';
    }

    // TR/BL
    if (is_coords(coords, 0, size - 1) || is_coords(coords, size - 1, 0)) {
        return '+';
    }

    // Top/Bottom
    if (coords->row == 0 || coords->row == size - 1) {
        return '-';
    }

    // Left/Right
    if (coords->col == 0 || coords->col == size - 1) {
        return '|';
    }

    *isSide = false;
    return 'O'; // This char should get overidden
}

// Return whether the given coords lie in the maze
bool in_bounds(Maze* maze, Coords* coords) {
    int row = coords->row;
    int col = coords->col;
    int size = maze->size;

    return 0 <= row && row < size && 0 <= col && col < size;
}

char get_symbol(Maze* maze, int index) {
    Coords* coords = index_to_coords(maze, index);

    bool isSide;
    char symbol = handle_sides(maze, coords, &isSide);

    if (isSide) {
        free(coords);
        return symbol;
    }

    bool l = false; 
    bool r = false; 
    bool u = false; 
    bool d = false; 

    // Check left
    coords->col -= 1;
    if (in_bounds(maze, coords) && get_tile(maze, coords) == WALL) {
        l = true;
    }

    // Reset col + check right
    coords->col += 2;
    if (in_bounds(maze, coords) && get_tile(maze, coords) == WALL) {
        r = true;
    }

    // Reset col + check up
    coords->col -= 1;
    coords->row -= 1;
    if (in_bounds(maze, coords) && get_tile(maze, coords) == WALL) {
        u = true;
    }

    // Reset row + check down
    coords->row += 2;
    if (in_bounds(maze, coords) && get_tile(maze, coords) == WALL) {
        d = true;
    }

    //Reset row
    coords->row -= 1;

    // Check directions for symbol
    if (l && r && u && d) {
        symbol = '+';
    } else if (l && r) {
        symbol = '-';
    } else if (u && d) {
        symbol = '|';
    } else {
        symbol = '+';
    }

    free(coords);
    return symbol;
}

void display_maze(Maze* maze) {
    int size = maze->size;
    char* row = calloc(3 * size + 1, sizeof(char));

    for (int i = 0; i < size * size; i++) {
        Coords* coords = index_to_coords(maze, i);

        if (debug_mode) {
            printf("i: %d, Row: %d, Col: %d\n", i, coords->row, coords->col);
        }

        // Store symbol
        row[3 * coords->col] = ' ';
        row[3 * coords->col + 1] = get_symbol(maze, i);
        row[3 * coords->col + 2] = ' ';

        // Print and reallocate row
        if (coords->col == size - 1) {
            printf("%s\n", row);

            free(row);
            row = calloc(3 * size + 1, sizeof(char));
        }

        free(coords);
    }

    free(row);
}

int main(int argc, char* argv[]) {
    if (argc != 2) {
        printf("Wrong Number Of Arguments!\n");
        printf("Usage: ./maze [size]\n");
        return 1;
    }
    char* endptr;
    int size = (int) strtol(argv[1], &endptr, 10);

    if (debug_mode) {
        printf("Generating Maze of Size: %d\n\n", size);
    }

    Maze* maze = generate_random_maze(size);
    display_maze(maze);

    free(maze->walls);
    free(maze);
    return 0;
}
