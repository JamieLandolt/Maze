#include <stdbool.h>

typedef struct {
    int* data;
    int size;
    int capacity;
} Array;

Array* init(void);

bool is_full(Array* arr);

void expand(Array* arr);

void append(Array* arr, int val);

bool insert(Array* arr, int index, int val);

int get(Array* arr, int index);

bool rm(Array* arr, int val);

bool set(Array* arr, int index, int val);

int pop(Array* arr, int index);

void destroy(Array* arr);
