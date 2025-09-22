#include <stdbool.h>
#include <stdlib.h>

typedef struct {
    int* data;
    int size;
    int capacity;
    int err;
} Array;

Array* init() {
    // Init with size 1
    Array* arr = (Array*) malloc(sizeof(Array));
    arr->data = (int*) malloc(sizeof(int));
    arr->size = 0;
    arr->capacity = 1;

    return arr;
}

bool is_full(Array* arr) {
    return arr->size == arr->capacity;
}

void expand(Array* arr) {
    arr->capacity = arr->capacity * 2;
    int* new_arr = malloc(arr->capacity * sizeof(int));

    for (int i = 0; i < arr->size; i++) {
        new_arr[i] = arr->data[i];
    }

    int* old = arr->data;
    arr->data = new_arr;
    free(old);
}

void append(Array* arr, int val) {
    if (is_full(arr)) {
        expand(arr);
    }
    
    arr->data[arr->size] = val;
    (arr->size)++;
}

bool insert(Array* arr, int index, int val) {
    if (index < 0 || index > arr->size) {
        return false;
    }

    if (is_full(arr)) {
        expand(arr);
    }

    for (int i = arr->size; i > index; i--) {
        arr->data[i] = arr->data[i - 1];
    }

    arr->data[index] = val;
    (arr->size)++;
    return true;
}

// Returns -1 and sets arr->err to true if out of bounds
int get(Array* arr, int index) {
    if (0 <= index && index < size) {
        return arr->data[index];
    }

    arr->err = true;
    return -1;
}

// Removes the first occurrence of a value somewhere in the array
bool remove(Array* arr, int val) {
    for (int i = 0; i < arr->size; i++) {
        if (arr->data[i] == val) {
            int toRemove = get(arr, i);

            arr->size--; // Important that this is before
            for (int j = i; j < arr->size; j++) {
                arr->data[j] = arr->data[j+1];
            }

            return true;
        }
    }
    return false;
}

// Set index (avoids sparse array)
bool set(Array* arr, int index, int val) {
    if (index == arr->size) {
        append(arr, val);
        return true;
    }

    if (0 <= index && index < arr->size) {
        arr->data[index] = val;
        return true;
    }
    
    // Would make sparse array or negative index
    return false;
}

// Returns -1 and sets arr->err to true if out of bounds
int pop(Array* arr, int index) {
    if !(0 <= index && index < size) {
        arr->err = true;
        return -1;
    }

    int val = arr->data[index];
    arr->data[index] = 0;

    for (int i = index; i < arr->size; i++) {
        arr->data[i] = arr->data[i + 1];
    }

    (arr->size)--;
    return val;
}

void destroy(Array* arr) {
    free(arr->data);
    free(arr);
}
