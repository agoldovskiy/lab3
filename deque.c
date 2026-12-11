#include "deque.h"
#include <stdio.h>
#include <stdlib.h>
#include <limits.h>

int is_empty(deque *d){
    return d == NULL || d->size == 0;
}

static void resize(deque *d){
    if (d->capacity > INT_MAX / 2){
        fprintf(stderr, "слишком много элементов\n");
        exit(EXIT_FAILURE);
    }
    int capacity = d->capacity == 0 ? 4 : d->capacity * 2;
    int *data = malloc((size_t)capacity * sizeof(int));
    if (data == NULL){
        fprintf(stderr, "не хватает памяти\n");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < d->size; i++){
        data[i] = d->data[(d->head + i) % d->capacity];
    }
    free(d->data);
    d->data = data;
    d->capacity = capacity;
    d->head = 0;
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

int pop_front(deque *d){
    if (is_empty(d)){
        fprintf(stderr, "дек пуст\n");
        exit(EXIT_FAILURE);
    }
    int value = d->data[d->head];
    d->head = (d->head + 1) % d->capacity;
    d->size--;
    return value;
}

int pop_back(deque *d){
    if (is_empty(d)){
        fprintf(stderr, "дек пуст\n");
        exit(EXIT_FAILURE);
    }
    int tail = (d->head + d->size - 1) % d->capacity;
    int value = d->data[tail];
    d->size--;
    return value;
}

void clear(deque *d){
    free(d->data);
    d->data = NULL;
    d->capacity = 0;
    d->size = 0;
    d->head = 0;
}
