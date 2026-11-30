#ifndef DEQUE_H
#define DEQUE_H

typedef struct {
    int *data;
    int capacity;
    int size;
    int head;
} deque;

int is_empty(deque *d);
void push_back(deque *d, int value);
void push_front(deque *d, int value);
void resize(deque *d);

#endif