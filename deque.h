#ifndef DEQUE_H
#define DEQUE_H

typedef struct node node;//no

typedef struct {
    node *first;
    node *last;
} deque;

int is_empty(deque *dq);//
void push_back(deque *dq, int value);
void push_front(deque *dq, int value);
int pop_back(deque *dq);
int pop_front(deque *dq);
void clear(deque *dq);//

#endif
