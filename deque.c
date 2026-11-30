#include "deque.h"
#include <stdio.h>

int is_empty(deque *d){
    if (d->size == 0){
        return 1;
    }
    if (d == NULL){
        return 1;
    }
    return 0;
}

void push_back(deque *d, int value){
    if (d->size == d->capacity){
        resize(d);
    }
    int tail = (d->head + d->size) % d->capacity;
    d->data[tail] = value;
    d->size++;
}

void push_front(deque *d, int value){
    if (d->size == d->capacity){
        resize(d);
    }
    d->head = (d->head - 1 + d->capacity) % d->capacity;
    d->data[d->head] = value;
    d->size++;
}

void resize(deque *d) {
    int new_capacity = (d->capacity == 0) ? 4 : d->capacity * 2;
    int *new_data = malloc(new_capacity * sizeof(int));

    for (int i = 0; i < d->size; i++) {
        new_data[i] = d->data[(d->head + i) % d->capacity];
    }

    free(d->data);
    d->data = new_data;
    d->capacity = new_capacity;
    d->head = 0;
}
