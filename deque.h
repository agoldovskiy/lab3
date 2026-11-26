#ifndef DEQUE_H
#define DEQUE_H

typedef struct node node;

typedef struct node {
    node *prev;
    node *next;
    int value;
} node;

typedef struct {
    node *first;
    node *last;
} deque;

int is_empty(deque *d);

#endif