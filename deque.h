#ifndef DEQUE_H
#define DEQUE_H

typedef struct {
    int *prev;
    int *next;
    int *value;
} node;

typedef struct {
    node *first;
    node *last;
} deque;

#endif