#include "deque.h"
#include <stdio.h>
#include <stdlib.h>

struct node {
    int value;
    node *prev;
    node *next;
};

int is_empty(deque *d){
    return d == NULL || d->first == NULL;
}

void push_back(deque *d, int value){
    node *last = malloc(sizeof(node));
    /*if (last == NULL){
        fprintf(stderr, "не хватает памяти\n");
        exit(EXIT_FAILURE);
    }*/
    last->value = value;
    last->next = NULL;
    last->prev = d->last;
    if (is_empty(d)){
        d->first = last;
    }
    else{
        d->last->next = last;
    }
    d->last = last;
}

void push_front(deque *d, int value){
    node *first = malloc(sizeof(node));
    /*if (first == NULL){
        fprintf(stderr, "не хватает памяти\n");
        exit(EXIT_FAILURE);
    }*/
    first->value = value;
    first->prev = NULL;
    first->next = d->first;
    if (is_empty(d)){
        d->last = first;
    }
    else{
        d->first->prev = first;
    }
    d->first = first;
}

int pop_front(deque *d){
    if (is_empty(d)){
        fprintf(stderr, "дек пуст\n");
        // exit(EXIT_FAILURE);
    }
    node *first = d->first;
    int value = first->value;
    d->first = first->next;
    if (is_empty(d)){
        d->last = NULL;
    }
    else{
        d->first->prev = NULL;
    }
    free(first);
    return value;
}

int pop_back(deque *d){
    if (is_empty(d)){
        // fprintf(stderr, "дек пуст\n");
        // exit(EXIT_FAILURE);
    }
    node *last = d->last;
    int value = last->value;
    d->last = last->prev;
    if (d->last == NULL){
        d->first = NULL;
    }
    else{
        d->last->next = NULL;
    }
    free(last);
    return value;
}

void clear(deque *d){
    while (!is_empty(d)){
        pop_front(d);
    }
}
