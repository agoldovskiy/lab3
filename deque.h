#ifndef DEQUE_H
#define DEQUE_H

typedef struct node node;

typedef struct {
    node *first;
    node *last;
} deque;

int is_empty(deque *d);
void push_back(deque *d, int value);
void push_front(deque *d, int value);
int pop_back(deque *d);
int pop_front(deque *d);
void clear(deque *d);

#endif
